#include "DrGraphDefs.h"
#include "THelper.h"
#include "TTypeConvert.h"
#include "CbwXml.h"
#include "DrLog.h"

#pragma region CbwXmlNode {
#pragma region 类静态函数 {
int FXmlReadRepeatTimesX = -1;
int FXmlReadRepeatTimesY = -1;		// 重复次数
// 由content中解析TagName，并取得attributeNameValues
QString CbwXmlNode::GetTagName(QString content, QString &attributeNameValues) {
    content = content.trimmed();        // eg: <GalleryGroup name="运算符结构" itemHeight="150" itemWidth="100">
    if (!content.startsWith("<"))
        return "";
    int pos = THelper::String::PositionOfStringOutOfChar(content, ">", "\""); // Pos_NotFound 处理
    if (pos == TOption::StringPos_NotFound)
        return "";
    QString result = content.mid(TOption::StringPos_First + 1, pos - 1).trimmed();
    if (result.endsWith("/"))
        result = result.removeLast(); // removeAt(result.size() - 1);
    pos = result.indexOf(" ");  // Pos_NotFound 处理
    if (pos != TOption::StringPos_NotFound) {
        attributeNameValues = result.mid(pos + 1);
        result.truncate(pos); // chop(result.length() - pos);
    }
    return result;
}
// 由xmlSentence中解析出value
QString CbwXmlNode::GetTagValue(QString TagName, QString xmlSentence) {
    xmlSentence = xmlSentence.trimmed();
    QString endTag = "</" + TagName + ">";
    if (xmlSentence == ("<" + TagName + "/>"))
        return "";
    
    if (!xmlSentence.endsWith(endTag)) {
        drError("Error when getTagValue of " << TagName);
        return "";
    }
    xmlSentence.truncate(xmlSentence.length() - endTag.length());   // 去掉结尾的endTag
    int pos = xmlSentence.indexOf(">");
    if (pos == TOption::StringPos_NotFound) // !pos)
        return "";
    xmlSentence.remove(TOption::StringPos_First, pos + 1); // 连同 > 一并去掉，现在只留下value内容
    THelper::String::EncodeText(xmlSentence, TOption::Encode_ReadXml);
    return xmlSentence;
}
// 构造出结束字符串 "</" + tagName + ">"
QString CbwXmlNode::GetEndTagString(QString tagName) {
    return "</" + tagName + ">";
}
// 由字符串str内容构造出CbwXmlNode节点
CbwXmlNode *CbwXmlNode::BuildFromString(QString str, QString name) {
    CbwXmlNode * node = new CbwXmlNode(name);
    node->ReadFromString(str);
    return node;
}
// 根据节点名过滤节点集合
CbwXmlNodes CbwXmlNode::FilterNodesByName(CbwXmlNodes &nodes, QString pattern, TOptions option) {
    CHECK_OPTION_RANGE(TOption::Match_CaseInsensitive | TOption::Match_Regex | TOption::Match_Whole);
    CbwXmlNodes result;
    ITER(nodes) {
        QString nodeName = (*it)->mName;
        if(THelper::String::IsSatisfied(nodeName, pattern, option))
            result.push_back(*it);
    }
    return result;
}

CbwXmlNodes CbwXmlNode::FilterNodesByAttribute(CbwXmlNodes &nodes, QString attributeName, QString pattern, TOptions option) {
    CHECK_OPTION_RANGE(TOption::Match_CaseInsensitive | TOption::Match_Regex | TOption::Match_Whole);
    CbwXmlNodes result;
    ITER(nodes) {
        QString value = (*it)->AttributeValueByName(attributeName);
        if(THelper::String::IsSatisfied(value, pattern, option))
            result.push_back(*it);
    }
    return result;
}
#pragma endregion 类静态函数 }

#pragma region 构造析构函数 {
// 构造函数
CbwXmlNode::CbwXmlNode(QString nodeName, QString value) : QObject() {
    mName = nodeName;
    mLevel = 0;
    mTag = 0;
    mValue = value;
    mParentNode = NULL;
    mPromptWhenDelete = false;
}
// 析构函数
CbwXmlNode::~CbwXmlNode() {
    if(mPromptWhenDelete)
        drError("本XML对象并不希望被删除，请检查...\n" << getText());
    setParentNode(NULL);
    Clear();
}

void localSetNodeXmlFile(CbwXmlNode * node, CbwXML * xmlFile) {
    node->setXmlFile(xmlFile);
    for (int i = node->getElementCount() - 1; i >= 0; --i)
        localSetNodeXmlFile(node->GetNodeAt(i), xmlFile);
}
// Clone处理
CbwXmlNode *CbwXmlNode::Clone(CbwXML *xmlFile) {
    if (!xmlFile)
        xmlFile = mXmlFile;
    CbwXmlNode * dest = new CbwXmlNode(mName, mValue);
    dest->Assign(this);
    localSetNodeXmlFile(dest, xmlFile);
    return dest;
}
// Assign赋值操作
void CbwXmlNode::Assign(CbwXmlNode *srcNode, TOptions option) {
    CHECK_OPTION_RANGE(TOption::DoInSub);
    if(srcNode == this)
        return;	// 自己就不用再赋值处理了
    Clear(true);
    if(!srcNode)
        return;
    mName = srcNode->mName;
    mValue = srcNode->mValue;
    mTag = srcNode->mTag;
    ITER(srcNode->mAttributes)
        AddAttribute(it->first, it->second);
    if(option & TOption::DoInSub)
        for(int i = 0; i < srcNode->getElementCount(); ++i) {
            CbwXmlNode * node = AddNode("item");
            node->Assign(srcNode->GetNodeAt(i));
        }
}
#pragma endregion 构造析构函数 }

#pragma region 级别 {
// 设置父节点 - 会自动从原父节点脱离
void CbwXmlNode::setParentNode(CbwXmlNode * parentNode) {
    if(mParentNode) {
        int index = mParentNode->IndexOf(this);
        if(index != -1)
            mParentNode->mSubNodes.erase(mParentNode->mSubNodes.begin() + index);
    }
    mParentNode = parentNode;
    if(mParentNode) {
        mXmlFile = mParentNode->mXmlFile;
        AdjustLevel(mParentNode->mLevel + 1);
    } else {
        mXmlFile = NULL;
        AdjustLevel(0);
    }
}
// 调整级别 － 本节点级别为currentLevel, 子节点级别+1 ...
void CbwXmlNode::AdjustLevel(int currentLevel) {
    mLevel = currentLevel++;
    for(int i = 0; i < getElementCount(); ++i)
        GetNodeAt(i)->AdjustLevel(currentLevel);
}
#pragma endregion 级别 }

#pragma region 子节点 {
// 返回指定下标处的子节点
CbwXmlNode *CbwXmlNode::GetNodeAt(int index) {
    int count = mSubNodes.size();
    if (index < 0 || index >= count) {
        drError(QString("下标[%1]越界(0 ~ %2),本次将返回NULL对象,相应属性可能有错误，请向开发人员反馈!").arg(index).arg(count - 1));
        return NULL;
    }
    return mSubNodes[index];
}
// 添加一个子节点 ==> Xml节点对象
CbwXmlNode *CbwXmlNode::AddNode(CbwXmlNode *node) {
    node->setParentNode(this);
    mSubNodes.push_back(node);
    return node;
}
// 添加一个子节点 ==> 用节点名称与节点值构造一个Xml节点对象,再添加之
CbwXmlNode *CbwXmlNode::AddNode(QString nodeName, QString value) {
    CbwXmlNode * node = new CbwXmlNode(nodeName, value);
    return AddNode(node);
}// 在目标位置插入子节点
CbwXmlNode * CbwXmlNode::InsertNode(int index, CbwXmlNode *subNode) {
    mSubNodes.insert(mSubNodes.begin() + index, subNode);
    subNode->setParentNode(this);
    subNode->AdjustLevel(mLevel + 1);
    subNode->mXmlFile = mXmlFile;
    return this;
}
// 在目标位置插入子节点
CbwXmlNode * CbwXmlNode::InsertNode(int index, QString nodeName, QString value) {
    CbwXmlNode * subNode = new CbwXmlNode(nodeName, value);
    return InsertNode(index, subNode);
}
// 删除指定下标处的节点
CbwXmlNode * CbwXmlNode::DeleteNodeAt(int index) {
    int length = mSubNodes.size();
    if (index >= 0 && index < length)
        delete mSubNodes[index]; // 会自动从本mSubNodes中移除
    return this;
}
// 删除目标节点
CbwXmlNode * CbwXmlNode::DeleteNode(CbwXmlNode *&subNode) {
    int index = IndexOf(subNode);
    if(index != -1) {
        subNode->setParentNode(NULL);
        DeleteNodeAt(index);
        subNode = NULL;
    } else
        drError("非本节点子节点(index = -1)，不删除...");
    return this;
}
// 返回指定节点所处下标索引值
int CbwXmlNode::IndexOf(CbwXmlNode *node) {
    ITER(mSubNodes) {
        if(node == *it)
            return it - mSubNodes.begin();
    }
    return -1;
}
// 交换两个节点
void CbwXmlNode::Swap(int index1, int index2) {
    int size = mSubNodes.size();
    index1 = THelper::Util::Mod(index1, size);
    index2 = THelper::Util::Mod(index2, size);
    if (index1 == index2)
        return;
    int minIndex = (index1 < index2 ? index1 : index2);
    int maxIndex = (index1 > index2 ? index1 : index2);
    CbwXmlNode * maxPosNode = mSubNodes[maxIndex];
    CbwXmlNode * minPosNode = mSubNodes[minIndex];
    mSubNodes.erase(mSubNodes.begin() + maxIndex);
    mSubNodes.erase(mSubNodes.begin() + minIndex);
    mSubNodes.insert(mSubNodes.begin() + minIndex, maxPosNode);
    mSubNodes.insert(mSubNodes.begin() + maxIndex, minPosNode);
}
// 改变相应下标位置
void CbwXmlNode::RePosition(int currentIndex, int expectIndex) {
    int size = mSubNodes.size();
    currentIndex = THelper::Util::Mod(currentIndex, size);
    expectIndex = THelper::Util::Mod(expectIndex, size);
    if (currentIndex == expectIndex)
        return;
    if (currentIndex < expectIndex)
        --expectIndex;
    CbwXmlNode * currentNode = mSubNodes[currentIndex];
    mSubNodes.erase(mSubNodes.begin() + currentIndex);
    mSubNodes.insert(mSubNodes.begin() + expectIndex, currentNode);
}
// 根据节点名称获取或创建目标节点（nodeNameOrPath 可为路径）
CbwXmlNode *CbwXmlNode::GetOrCreateNode(QString nodeNameOrPath, TOptions option) {
    CHECK_OPTION_RANGE(TOption::ClearOther);
    if(nodeNameOrPath.indexOf("->") != TOption::StringPos_NotFound) {
        QStringList names = nodeNameOrPath.split("->");
        CbwXmlNode * destNode = this;
        for(int i = 0; destNode && i < names.size(); ++i) {
            destNode = destNode->GetOrCreateNode(names[i].trimmed(), TOption::NoOption);
        }
        if (destNode && (option & TOption::ClearOther))
            destNode->Clear(true);
        return destNode;
    }
    CbwXmlNode * destNode = NodeByName(nodeNameOrPath);
    if (!destNode)
        destNode = AddNode(nodeNameOrPath);
    if (destNode && (option & TOption::ClearOther))
        destNode->Clear(true);
    return destNode;
}
// 根据节点名称查找目标节点
CbwXmlNode *CbwXmlNode::NodeByName(QString nodeName, TOptions option) {
    CHECK_OPTION_RANGE(TOption::DoInSub);
    ITER(mSubNodes) {
        if(nodeName == (*it)->mName)
            return *it;
    }
    if(option & TOption::DoInSub) {
        ITER(mSubNodes) {
            if(CbwXmlNode * result = (*it)->NodeByName(nodeName, option))
                return result;
        }
    }
    return NULL;
}
// 获取本节点路径名称
QString CbwXmlNode::GetPath(QString delimiter) {
    QString result = mName;
    if(mParentNode) {
        QString parentPath = mParentNode->GetPath();
        result = parentPath + delimiter + result;
    }
    return result;
}
// 取得满足路径条件的所有子节点
CbwXmlNodes CbwXmlNode::AllNodesByPath(QString path, QString delimiter) {
    QStringList pathes = path.split(delimiter);
    int count = pathes.size();
    CbwXmlNodes candidateNodes; // 候选节点集合
    candidateNodes.push_back(this);
    for(int index = 0; index < count; ++index) {
        QString name = pathes[index];   // 逐个路径项递进检测 － 取得期望的下一节点名称
        for(int i = candidateNodes.size() - 1; i >= 0; --i) {
            CbwXmlNode * node = candidateNodes[i];
            candidateNodes.erase(candidateNodes.begin() + i);
            for(int j = 0; j < node->getElementCount(); ++j) {
                CbwXmlNode * subNode = node->GetNodeAt(j);
                if(subNode->mName == name)
                    candidateNodes.push_back(subNode);
            }
        }
    }
    return candidateNodes;
}
// 取得所有子节点
CbwXmlNodes CbwXmlNode::AllSubNodes(TOptions option) {
    CHECK_OPTION_RANGE(TOption::ContainMe | TOption::First_Child | TOption::First_Depth);
    CbwXmlNodes result;
    bool childFirst = option & TOption::First_Child;
    if((option & TOption::ContainMe) && !childFirst)
        result.push_back(this);
    bool depthFirst = (option & TOption::First_Depth);
    if(depthFirst) {
        ITER(mSubNodes) {
            CbwXmlNodes temp = (*it)->AllSubNodes(option);
            ITER(temp)
                result.push_back(*it);
        }
    } else {
        ITER(mSubNodes)
            result.push_back(*it);
        ITER(mSubNodes) {
            CbwXmlNodes temp = (*it)->AllSubNodes(option);
            for(auto it1 = temp.begin(); it1 != temp.end(); ++it1) {
                if(*it != *it1)
                    result.push_back(*it1);
            }
        }
    }
    if((option & TOption::ContainMe) && childFirst)
        result.push_back(this);
    return result;
}
// 取得最后一个子节点
CbwXmlNode * CbwXmlNode::getLastNode() const {
    int length = mSubNodes.size();
    if (length == 0)
        return NULL;
    return mSubNodes[length - 1];
}
// 取得子节点数目
int CbwXmlNode::getElementCount() const {
    return mSubNodes.size();
}
#pragma endregion } // 子节点

#pragma region { // 属性
// 添加属性
CbwXmlNode *CbwXmlNode::AddAttribute(QString name, QString value, TOptions option) {
    CHECK_OPTION_RANGE(TOption::ClearOther | TOption::AllowNull);
    if(option & TOption::ClearOther)
        mAttributes.clear();
    if (value == "(null)")
        value = "";
    if (!(option & TOption::AllowNull) && value.length() == 0)
        return this;
    name = name.toLower();
    mAttributes[name] = value;
    return this;
}
// 添加整数属性， 名为name， 值为 value
CbwXmlNode *CbwXmlNode::AddAttribute_Int(QString name, int value, TOptions option) {
    CHECK_OPTION_RANGE(TOption::ClearOther);
    QString valueStr = FORMAT("%d", value);
    return AddAttribute(name, valueStr, option);
}
// 添加浮点数属性， 名为name， 值为 value
CbwXmlNode *CbwXmlNode::AddAttribute_Double(QString name, double value, QString fmt, TOptions option) {
    CHECK_OPTION_RANGE(TOption::ClearOther);
    QString valueStr = FORMAT(fmt, value);
    return AddAttribute(name, valueStr, option);
}
// 添加点属性
CbwXmlNode *CbwXmlNode::AddAttribute_Point(QString name, QPoint p, TOptions option) {
    CHECK_OPTION_RANGE(TOption::ClearOther);
    QString valueStr = FORMAT("(%d, %d)", p.x(), p.y());
    return AddAttribute(name, valueStr, option);
}
// 添加矩形属性
CbwXmlNode *CbwXmlNode::AddAttribute_Rect(QString name, QRect rect, TOptions option) {
    CHECK_OPTION_RANGE(TOption::RECT_RightBottom | TOption::RECT_WidthHeight | TOption::ClearOther);
    QString valueStr = FORMAT("(%d, %d, %d, %d#wh)", rect.left(), rect.top(), rect.width(), rect.height());
    if(option & TOption::RECT_RightBottom)
        valueStr = FORMAT("(%d, %d, %d, %d)", rect.left(), rect.top(), rect.right(), rect.bottom());
    return AddAttribute(name, valueStr, (option & TOption::ClearOther) ? TOption::ClearOther : TOption::NoOption);
}
// 添加布尔属性
CbwXmlNode *CbwXmlNode::AddAttribute_Bool(QString name, bool value, TOptions option) {
    CHECK_OPTION_RANGE(TOption::ClearOther);
    return AddAttribute(name, value ? "true" : "false", option);
}
// 批量添加属性
CbwXmlNode *CbwXmlNode::AddAttributes(QString name, QString value, QString delimiterString, TOptions option)  {
    CHECK_OPTION_RANGE(TOption::ClearOther);
    if(option & TOption::ClearOther)
        Clear(true);
    QStringList names = name.split(delimiterString);
    QStringList values = value.split(delimiterString);
    if(names.size() == values.size())
        for(int i = 0; i < names.size(); ++i)
            AddAttribute(names[i], values[i]);
    return this;
}
// 添加属性，属性值通过格式化字符串方式设置
CbwXmlNode *CbwXmlNode::AddAttribute_Format(QString name, QString format, ...) {
    DRGRAPH_FORMAT_STRING;
    return AddAttribute(name, result);
}
// 获取本节点是否有属性的标志
bool CbwXmlNode::HasAttributes() {
    int size = mAttributes.size();
    bool result = (size != 0);
    return result;
}
// 判断本节点中是否包含属性attributeName
bool CbwXmlNode::ContainAttribute(QString attributeName)
{
    bool result = (mAttributes.find(attributeName.toLower()) != mAttributes.end());
    return result;
}
// 删除名为attributeName的属性
CbwXmlNode *CbwXmlNode::EraseAttribute(QString attributeName) {
    attributeName = attributeName.toLower();
    auto it = mAttributes.find(attributeName);
    if(it != mAttributes.end())
        mAttributes.erase(it);
    return this;
}
// 替换内容 - 替换属性的内容,主要用于粘贴时替换粘贴内容中原有的连接关系因元件名称变化而导致的连接关系变化
CbwXmlNode * CbwXmlNode::ReplaceAttribute(QString oldContent, QString newContent, TOptions option) {
    CHECK_OPTION_RANGE(TOption::Match_CaseInsensitive | TOption::Keep_Name | TOption::DoInSub);
    Qt::CaseSensitivity cs = Qt::CaseSensitive;
    if(option & TOption::Match_CaseInsensitive)
        cs = Qt::CaseInsensitive;
    ITER(mAttributes) {
        if(it->first == "name" && (option & TOption::Keep_Name))
            continue;
        QString attributeValue = it->second;
        attributeValue = attributeValue.replace(oldContent, newContent, cs);
        mAttributes[it->first] = attributeValue;
    }
    if(option & TOption::DoInSub) {
        ITER(mSubNodes)
        (*it)->ReplaceAttribute(oldContent, newContent, option);
    }
    return this;
}
// 根据节点属性查找目标节点
CbwXmlNode *CbwXmlNode::NodeByAttribute(QString attributeName, QString attributeValue, TOptions option, QString delimeter) {
    CHECK_OPTION_RANGE(TOption::DoInSub);
    CbwXmlNode * result = NULL;
    QStringList attributeNames = attributeName.split(delimeter);
    QStringList attributeValues = attributeValue.split(delimeter);
    int countOfNames = attributeNames.count();
    int countOfValues = attributeValues.count();
    for (int i = 0; i < getElementCount() && !result; ++i) {
        result = mSubNodes[i];
        for (int j = 0; result && j < countOfNames &&  j < countOfValues; ++j) {
            QString name = attributeNames[j];
            if(name.length() == 0)
                continue;
            QString value = result->AttributeValueByName(attributeNames[j]);
            if (attributeValues[j] != value)
                result = NULL;
        }
    }
    if (!result && (option & TOption::DoInSub))
        for (int i = 0; i < getElementCount() && !result; ++i)
            result = mSubNodes[i]->NodeByAttribute(attributeName, attributeValue, true);
    return result;
}

QString CbwXmlNode::AttributeValueByName(QString name, QString defaultValue, TOptions option) {
    CHECK_OPTION_RANGE(TOption::DeleteAfterRead);
    QString result = defaultValue;
    name = name.toLower();
    if (mAttributes.find(name) != mAttributes.end()) {
        result = mAttributes[name];
        if(option & TOption::DeleteAfterRead)
            EraseAttribute(name);
    }
    return result;
}

long CbwXmlNode::AttributeValueByName_Int(QString name, int defaultValue, TOptions option) {
    QString value = AttributeValueByName(name, FORMAT("%d", defaultValue), option).trimmed();
    long result = TTypeConvert::String2Int(value, SOURCE_POS);
    return result;
}

QColor CbwXmlNode::AttributeValueByName_Color(QString name, QColor defaultValue, TOptions option)
{
    unsigned int value = AttributeValueByName_Int(name, defaultValue.value(), option);
    QColor color(value);
    return color;
}

QObject *CbwXmlNode::AttributeValueByName_Object(QString name, TOptions option) {
    long value = AttributeValueByName_Int(name, 0, option);
    if(value) {
        QObject * object = CAST_vT(QObject, value);
        // CBW_CAST(QObject, object, value);
        return object;
    }
    return NULL;
}

double CbwXmlNode::AttributeValueByName_Double(QString name, double defaultValue, TOptions option) {
    QString value = AttributeValueByName(name, FORMAT("%f", defaultValue), option).trimmed();
    double result = TTypeConvert::String2Double(value, SOURCE_POS);
    return result;
}

bool CbwXmlNode::AttributeValueByName_Bool(QString name, bool defaultValue, TOptions option) {
    QString value = AttributeValueByName(name, defaultValue ? "true" : "false", option).trimmed().toLower();
    if(value == "false" || value == "0")
        return false;
    return true;
}

QPoint CbwXmlNode::AttributeValueByName_Point(QString name, QPoint defaultValue, TOptions option) {
    QString value = AttributeValueByName(name, FORMAT("(%d, %d)", defaultValue.x(), defaultValue.y()), option).trimmed();
    int x = THelper::String::GetRegMatchAt_Int(value, "", 0);
    int y = THelper::String::GetRegMatchAt_Int(value, "", 1);
    return QPoint(x, y);
}

QRect CbwXmlNode::AttributeValueByName_Rect(QString name, QRect defaultValue, TOptions option) {
    QString value = AttributeValueByName(name, FORMAT("(%d, %d, %d, %d)", defaultValue.left(), defaultValue.top(), defaultValue.right(), defaultValue.bottom()), option).trimmed();
    int left = THelper::String::GetRegMatchAt_Int(value, "", 0);
    int top = THelper::String::GetRegMatchAt_Int(value, "", 1);
    int width = THelper::String::GetRegMatchAt_Int(value, "", 2);
    int height = THelper::String::GetRegMatchAt_Int(value, "", 3);
    if(value.indexOf("#wh") != TOption::StringPos_NotFound) // width与height为宽高
        return QRect(left, top, width, height);
    return QRect(left, top, width - left, height - top); // width与height为右下
}
// 属性 － 读取属性个数
int CbwXmlNode::getAttributeNumber() const {
    return mAttributes.size();
}
#pragma endregion 属性 }

#pragma region 整体管理 {
// 删除所有子节点
void CbwXmlNode::Clear(bool clearAttributeFlag)
{
    FlushVector(mSubNodes, true);
    if (clearAttributeFlag)
        mAttributes.clear();
}
#pragma endregion 整体管理 }

#pragma region IO - 读入 {
// 从字符串content中读入本节点内容
void CbwXmlNode::ReadFromString(QString content)
{
    Clear(true);
    content = content.trimmed();
    if(content.length() == 0)
        return;
    if (!content.startsWith("<"))
        content = THelper::FormatN("<Request %1 />", {content});
    content = content.replace("\r\n", "\n");
    QStringList list = content.split("\n");
    int index = 0, count = list.size();
    FXmlReadRepeatTimesX = FXmlReadRepeatTimesY = 0;
    LoadFromList(list, index, count);
    FXmlReadRepeatTimesX = FXmlReadRepeatTimesY = 0;
    if (getElementCount() == 1) {
        CbwXmlNode * subNode = GetNodeAt(0);
        for (int i = 0; i < subNode->getElementCount(); ++i)
            AddNode(subNode->GetNodeAt(i));
        ITER(subNode->mAttributes)
            AddAttribute(it->first, it->second);
        mName = subNode->mName;
        mValue = subNode->mValue;
        subNode->mSubNodes.clear();
        DeleteNodeAt(0);
        AdjustLevel(0);
    }
}
// 本模块使用 － 判断content 中的内容能否解析为xml节点对象
bool localCanBeXmlNode(QString content) {
    if(content.startsWith("<") && content.endsWith(">")) {
        QString attribute = "";
        QString tagName = CbwXmlNode::GetTagName(content, attribute);
        if(tagName.length()) {
            if(content.endsWith("/>") || content.endsWith(FORMATn("</%1>", {tagName})))
                return true;
        }
    }
    return false;
}
// 本模块使用
int localGetDestPos(QString content) {
    int pos = content.lastIndexOf("<");
    if(pos != TOption::StringPos_NotFound) {    // >0
        QString rest = content.mid(pos);
        QString prevStr = content.left(pos);
        bool notExpected = (THelper::String::HasSeq(rest, ")(") && THelper::String::HasSeq(prevStr, "()", TOption::Flag_Reverse));
        if(notExpected)
            return localGetDestPos(prevStr);
        // if(TGlobalVariables::LTinQuot) {
        int numOfQuot2 = prevStr.count("\"");
        int numOfQuot1 = prevStr.count("'");
        if(numOfQuot2 > numOfQuot1 && (numOfQuot2 % 2 == 1)) 	// 假定属性分隔符为多者，"
            return localGetDestPos(prevStr);	// 在""之内，则向前处理
        if(numOfQuot1 > numOfQuot2 && (numOfQuot1 % 2 == 1)) 	// 假定属性分隔符为多者，'
            return localGetDestPos(prevStr);	// 在''之内，则向前处理
        // }
    }
    return pos;
}
// 自字符串列表中读取
void CbwXmlNode::LoadFromList(QStringList &destination, int &index, int &count)
{
    while (index < count) {	// 逐行处理
        QString attribute = "";
        QString content = destination[index++].trimmed();
        int continueBracketPos = content.indexOf("><");	// HTML连续情况，将其分成两段 >>> Pos_NotFound 处理
        if(continueBracketPos != TOption::StringPos_NotFound) {
            QString nextString = content.mid(continueBracketPos + 1);
            destination.insert(index, nextString);
            ++count;
            if(FXmlReadRepeatTimesX >= 0)
                FXmlReadRepeatTimesX++;
            content.truncate(continueBracketPos + 1);// remove(continueBracketPos + 1, content.size());
        }
        // 处理注释
        int pos = content.indexOf("<!--");	// <!-- ... --> 之间为注释 >>> Pos_First 处理
        if (pos == TOption::StringPos_First) {
            pos = content.indexOf("-->");   // >>> Pos_NotFound 处理
            while (pos != TOption::StringPos_NotFound && index < count) {
                content = destination[index++];
                pos = content.indexOf("-->");   // >>> Pos_NotFound 处理
            }
            if(pos != TOption::StringPos_NotFound) {
                content.remove(TOption::StringPos_First, pos + 3);
            } else {
                return;		// 很少见情况：无注释结束
            }
        }
        else if (pos > TOption::StringPos_First) {	// 有注释，但不在开始位置，则将注释移入下行，处理内容
            QString command = content.mid(pos);
            destination.insert(index, command);
            ++count;
            if(FXmlReadRepeatTimesX >= 0)
                FXmlReadRepeatTimesX++;
            content.truncate(pos);
            content = content.trimmed();
        }

        if (content.length() == 0) 	// 空行，不处理
            continue;
        if (content.endsWith(CbwXmlNode::GetEndTagString(mName))) {	// 结束本节点
            QString value = CbwXmlNode::GetTagValue(mName, "<" + mName + ">" + content);
            if(value.trimmed().startsWith("<")) {
                destination[index - 1] = value;
                destination.insert(index, FORMATn("</%1>", {mName}));
                --index;
                ++count;
                if(FXmlReadRepeatTimesX >= 0)
                    FXmlReadRepeatTimesX++;
                continue;
            }
            else if(value.length()) {
                int pos = value.indexOf("<");
                if(pos != TOption::StringPos_NotFound && value.indexOf(">") != TOption::StringPos_NotFound) {	// 处理Value中存在<>的情况，即纯Value + 子节点，子节点另外解析
                    QString originValue = value;
                    mValue = value.left(pos);
                    value.remove(TOption::StringPos_First, pos);
                    if(localCanBeXmlNode(value)) {
                        CbwXmlNode * subNode = CbwXmlNode::BuildFromString(value);
                        AddNode(subNode);
                    } else
                        mValue = originValue;
                } else
                    mValue = value;	// 正常的Value
            }
            return;
        }
        QString tagName = CbwXmlNode::GetTagName(content, attribute);
        bool isSampleFlag = content.endsWith(CbwXmlNode::GetEndTagString(tagName));

        if(!isSampleFlag) {
            pos = localGetDestPos(content.mid(2, content.size() - 1));	//content.LastDelimiter(L"<");
            if(pos > TOption::StringPos_First) { // > 1
                QString rest = content.mid(pos);
                bool isNewLineFlag = true;
                int prevPos = content.left(pos).lastIndexOf(">");
                if(prevPos > TOption::StringPos_First) {   // > 1
                    if(pos > prevPos + 1) {
                        QString str = content.mid(prevPos + 1, pos - prevPos - 1);
                        if(str.trimmed().length() > 0)
                            isNewLineFlag = false;
                    }
                }
                if(isNewLineFlag) {
                    content.truncate(pos);
                    destination.insert(index, rest);
                    ++count;
                    if(FXmlReadRepeatTimesX >= 0)
                        FXmlReadRepeatTimesX++;
                }
            }
            if (tagName.length() == 0) {
                if (index >= destination.size())
                    return;
// //					UnicodeString thisLine = destination->Strings[index - 1];
// //					UnicodeString TAGName = THelper::String::GetEndTagString(mName);
// //					while(index < destination->Count) {
// //						UnicodeString nextLine = destination->Strings[index++];
// //						thisLine = thisLine + "\n" + nextLine;
// //						if (THelper::String::IsEndWith(nextLine, TAGName)) {
// //							mValue = THelper::String::GetTagValue(mName, "<" + mName + ">" + thisLine);
// //							break;
// //						}
// //                    }
                QString thisLine = destination[index - 1];
                QString nextLine = destination[index];
                destination.removeAt(index);
                --index;
                destination.removeAt(index);
                content = thisLine + "\n" + nextLine;
                destination.insert(index, content);
                --count;
                if(FXmlReadRepeatTimesY >= 0)
                    FXmlReadRepeatTimesY++;
                LoadFromList(destination, index, count);
                return;
            }
        }
        CbwXmlNode * newNode = NULL;
        if (isSampleFlag) // 为简单元素
            newNode = AddNode(tagName, CbwXmlNode::GetTagValue(tagName, content));
        else if (content.endsWith(tagName + "/>")) // 为简单元素,且无值
            newNode = AddNode(tagName, "");
        else if (content.startsWith("<" + tagName + " ") && content.endsWith("/>"))  // 为有属性的简单元素
            newNode = AddNode(tagName, "");
        else {
            int len = content.length();
            int len1 = tagName.length();
            bool newNodeFlag = false;
            if (attribute.length()) {
                int pos = attribute.indexOf(">");
                if(pos != TOption::StringPos_NotFound) { // > 0
                    attribute.truncate(pos);
                    newNodeFlag = true;
                }
                len1 += attribute.length() + 1;
            }
            if (len > (len1 + 2)) {
                content.remove(TOption::StringPos_First, len1 + 2);
                bool same = content == ">";
                if (!same || newNodeFlag) {
                    destination.insert(index, content);
                    ++count;
                    if(FXmlReadRepeatTimesX >= 0)
                        FXmlReadRepeatTimesX++;
                }
                if(newNodeFlag || same) {
                    newNode = new CbwXmlNode(tagName, "");
                    AddNode(newNode);
                    if (attribute.length()) {
                        attribute = THelper::String::EncodeText(attribute, TOption::Encode_ReadXml);
                        newNode->LoadAttribute(attribute);
                    }
                    newNode->LoadFromList(destination, index, count);
                    continue;
                }
            }
            CbwXmlNode * node = new CbwXmlNode(tagName, "");
            AddNode(node);
            node->LoadFromList(destination, index, count);
            newNode = node;
        }
        if (newNode && attribute.length()) {
            attribute = THelper::String::EncodeText(attribute, TOption::Encode_ReadXml);
            newNode->LoadAttribute(attribute);
        }
    }
}
// 本模块使用 － 解析attributeContent中的 name / value 对
bool localParseAttributeNameValue(QString& name, QString& value, QString& attributeContent) {
    if (attributeContent.length() == 0)
        return false;
    name = "", value = "";
    attributeContent = attributeContent.trimmed();
    QString specString = "\"";
    int pos = attributeContent.indexOf("=" + specString); // "=\"");
    if (pos == TOption::StringPos_NotFound) {	// !pos
        specString = "'";
        pos = attributeContent.indexOf("=" + specString);
    }
    bool result = (pos != TOption::StringPos_NotFound);
    if (pos != TOption::StringPos_NotFound) {
        name = attributeContent.left(pos).trimmed();
        attributeContent.remove(TOption::StringPos_First, pos + 2); // 连同 " 一并删除，留下 attribute 内容
        pos = attributeContent.indexOf(specString + " ");
        if (pos == TOption::StringPos_NotFound && attributeContent.endsWith(specString)) 	// !pos
        {
            value = attributeContent.left(attributeContent.length() - 1);
            attributeContent = "";
            return true;
        }
        result = pos != TOption::StringPos_NotFound;
        if (pos != TOption::StringPos_NotFound) {
            value = attributeContent.left(pos);  // SubString(1, pos - 1);
            attributeContent.remove(TOption::StringPos_First, pos + 2);  // 连同 " 一并删除，留下 attribute 内容
        }
    }
    return result;
}
// 读取属性
void CbwXmlNode::LoadAttribute(QString attributes) {
    QString n, v;
    while (localParseAttributeNameValue(n, v, attributes)) {
        AddAttribute(n, v);
    }
}
#pragma endregion IO - 读入 }

#pragma region IO - 写出 {
// 保存到字符串列表中
void CbwXmlNode::SaveToList(QStringList &destination, TOptions option) const {
    CHECK_OPTION_RANGE(TOption::OnlyMe | TOption::AutoIdent | TOption::DoInSub);
    QString identation = (option & TOption::AutoIdent) ? THelper::String::Identation(mLevel) : "";
    bool containSubNodeFlag = (option & TOption::DoInSub) && ((option & TOption::OnlyMe) == 0);

    QString myLineContent = mName;
    try {
        ITER(mAttributes) {
            QString attributeValue = THelper::String::EncodeText(it->second, TOption::Encode_CanQuot);
            myLineContent += FORMATn(" %1=\"%2\"", {it->first, attributeValue});
        }
    }catch(QException & ex) {
        myLineContent = ex.what();
    }

    int i, length = mSubNodes.size();
    if (length) {
        destination.append(identation + "<" + myLineContent + ">");
        if (mValue.length())
            destination.append(THelper::String::Identation(mLevel + 1) + mValue);

        for (i = 0; i < length && containSubNodeFlag; ++i) // cElementList->Count; ++i)
            mSubNodes[i]->SaveToList(destination, option);

        destination.append(identation + "</" + mName + ">");
    }
    else if (mValue.length()) {
        QString v = THelper::String::EncodeText(mValue, TOption::Encode_CanQuot);
        v = FORMATn("<%1>%2</%3>", {myLineContent, v, mName});
        destination.append(identation + v);
    }
    else
        destination.append(identation + "<" + myLineContent + "/>");
}

QString CbwXmlNode::GetHint(QString delimiterString, TOptions option) const {
    CHECK_OPTION_RANGE(TOption::OnlyMe | TOption::AutoIdent | TOption::DoInSub);
    if(option & TOption::OnlyMe) {
        QString selfText = "<" + mName;
        ITER(mAttributes) {
            QString attributeValue = THelper::String::EncodeText(it->second, TOption::Encode_CanQuot);
            selfText += FORMATn(" %1=\"%2\"", {it->first, attributeValue});
        }
        selfText += " />";
        return selfText;
    }
    QStringList destination;
    SaveToList(destination, option);
    QString result = destination.join(delimiterString);
    return result;
}

QString CbwXmlNode::getText() const {
    const QString hint = GetHint("\n");
    return hint;
}
#pragma endregion IO - 写出 }
#pragma endregion CbwXmlNode}
// #include <QTextCodec>
// #include <QTextCodec>
#include <iconv.h>
#pragma region CbwXML {
CbwXmlNode * CbwXML::PropertyTransNode = nullptr;
CbwXML::CbwXML(QString fileName, QString rootName) {
    mFileName = fileName;
    mRootNode = new CbwXmlNode(rootName);
    qDebug() << "Xml FileName = " << mFileName;
}

QString convertEncoding(const QByteArray &input, const char *fromEncoding, const char *toEncoding) {
    iconv_t cd = iconv_open(toEncoding, fromEncoding);
    if (cd == (iconv_t)-1) {
        return QString(); // 转换器打开失败
    }

    size_t inBytesLeft = input.size();
    size_t outBytesLeft = inBytesLeft * 4; // 输出缓冲区的大小，通常是输入的四倍
    char *inBuf = const_cast<char*>(input.data());
    char *outBuf = new char[outBytesLeft];
    char *outPtr = outBuf;

    size_t result = iconv(cd, &inBuf, &inBytesLeft, &outPtr, &outBytesLeft);
    iconv_close(cd);

    if (result == (size_t)-1) {
        delete[] outBuf;
        return QString(); // 转换失败
    }

    QString resultStr = QString::fromUtf8(reinterpret_cast<const char*>(outBuf), outPtr - outBuf);
    delete[] outBuf;

    return resultStr;
}
// 读入XML内容
void CbwXML::Read() {
    if(THelper::File::FileExists(mFileName) == false) {
        drWarning(QString("xml文件「%1」不存在，无法读入").arg(mFileName));
        return;
    }
    QFile file(mFileName);
    bool isOK = file.open(QIODevice::ReadOnly | QIODevice::Text);
    if(isOK) {
        QByteArray byteArray = file.readAll();
        QString strAll = QString::fromUtf8(byteArray);
        // QString strAll = file.readAll();
        // QTextStream in(&file);
        // in.setEncoding(QStringConverter::Encoding::System);
        // // QTextCodec codec;
        // // in.setCodec("GB2312");  // .setEncoding(QStringConverter::Encoding::Utf8);
        // QString strAll = in.readAll();
        file.close();
        QStringList destination = strAll.split("\n");
        ReadFromStringList(destination);
     }
}
bool DealBracketInStrings(QStringList& destination, QString& currentLineString, int index, int& count) {
    int continueBracketPos = currentLineString.indexOf("><");
    if(continueBracketPos != TOption::StringPos_NotFound) {
        QString nextString = currentLineString.mid(continueBracketPos + 1);
        destination.insert(index, nextString);
        ++count;
        currentLineString.truncate(continueBracketPos + 1); // 留下 > // remove(continueBracketPos + 1, currentLineString.size());
        return true;
    }
    return false;
}
// 解析目标字符串列表
void CbwXML::ReadFromStringList(QStringList& destination) {
    int index = 0;
    int rows = destination.size();
    if(rows == 1)     {
        destination.insert(0, "<?xml version='1.0' encoding='65001 (UTF-8)'?>");
        rows = 2;
    }
    if(rows > 0) {
        QString xmlSentence = destination[0].trimmed();
        if(xmlSentence.indexOf("<?xml") == TOption::StringPos_NotFound){
            destination.insert(0, "<?xml version='1.0' encoding='65001 (UTF-8)' ?>");
            rows = destination.size();
        }
    }
    if(rows >= 2) {
        QString docType = destination[1];
        if(DealBracketInStrings(destination, docType, 1, rows)) {
            destination.insert(0, docType);
        }

        if(docType.startsWith("<!DOCTYPE")) {
            for(index = 2; index < destination.size(); ++index) {
                QString str = destination[index];
                DealBracketInStrings(destination, str, index, rows);
                QString flagStr = "<!ENTITY ";
                if(str.startsWith(flagStr) == false) {
                    if(str.trimmed().startsWith("<"))
                        --index;
                    break;
                }
                // ReadGDIEntity(str);
            }
        }
        for(; index >= 0; --index) {
            destination.remove(index);
        }
        if (mRootNode) {
            QString attribute = "";
            mRootNode->mName = CbwXmlNode::GetTagName(destination[0], attribute);
            destination.removeAt(0);            // destination->Delete(0);
            int indexForXmlNode = 0, countForXmlNode = destination.size();
            mRootNode->LoadFromList(destination, indexForXmlNode, countForXmlNode);
            if (attribute.length()) {
                attribute = THelper::String::EncodeText(attribute, TOption::Encode_ReadXml); // 因为要使用，所以转化为读出形式
                mRootNode->LoadAttribute(attribute);
            }
        }
    }
}

void CbwXML::Save() {
    QStringList destination;
    SaveToStringList(destination, TOption::AutoIdent | TOption::DoInSub);
    THelper::File::EnsurePath(mFileName);
    if(mFileName.length()) {
        QFile file(mFileName);
        bool isOK = file.open(QIODevice::WriteOnly | QIODevice::Text);
        if(isOK) {
            QTextStream txtOutput(&file);
            for(int i = 0; i < destination.size(); ++i) {
                txtOutput << destination[i] << "\n";
            }
            file.close();
        } else
            drError(QString("不能打开文件 [%1] 进行写入操作...").arg(mFileName));
    }
}

void CbwXML::SaveToStringList(QStringList &destination, TOptions option) {
    CHECK_OPTION_RANGE(TOption::AutoIdent | TOption::DoInSub);
    destination.append("<?xml version='1.0' encoding='65001 (UTF-8)' ?>");
    if (mRootNode)
        mRootNode->SaveToList(destination, option);
}
#pragma endregion CbwXML }
