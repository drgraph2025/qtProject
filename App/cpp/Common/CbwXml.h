#ifndef CBWXML_H
#define CBWXML_H

#include "App/Cpp/Common/THelper.h"
#include <QRect>

class CbwXmlNode;
class CbwXML;
typedef std::vector<CbwXmlNode *> CbwXmlNodes;
class CbwXmlNode : public QObject {
    Q_OBJECT;
    friend class CbwXML;

public: // 类静态函数
    /** @brief 由content中解析TagName，并取得attributeNameValues
     * @param content - 待解析的文本内容
     * @param attributeNameValues - 保存属性内容
     * @return 解析得到的TagName
     */
    static QString GetTagName(QString content, QString& attributeNameValues);
    /** @brief 由xmlSentence中解析出value
     * @param TagName - 已解析得到的TagName
     * @param xmlSentence - 待解析的文本内容
     * @return 解析得到的Value
     */
    static QString GetTagValue(QString TagName, QString xmlSentence);
    /** @brief 构造出结束字符串 "</" + tagName + ">"
     * @param tagName - 目标tagName
     * @return 结束字符串
     */
    static QString GetEndTagString(QString tagName);
    /** @brief 由字符串str内容构造出CbwXmlNode节点
     * @param str - 待解析的文本内容
     * @param name - 结果节点的缺省名
     * @return 构造出的CbwXmlNode节点
     */
    static CbwXmlNode * BuildFromString(QString str, QString name = "DrGraphXml");
    /** @brief 根据节点名过滤节点集合
     * @param nodes - 待过滤匠节点集合
     * @param name - 节点名条件
     * @param option - 选项范围[TOption::Match_CaseInsensitive | TOption::Match_Regex | TOption::Match_Whole]
     * - TOption::Match_CaseInsensitive: 大小写不敏感
     * - TOption::Match_Whole: 全词匹配
     * - TOption::Match_Regex: 正则表达式匹配
     * @return 满足条件的节点集合
     */
    static CbwXmlNodes FilterNodesByName(CbwXmlNodes& nodes, QString name, TOptions option = TOption::Match_Whole);
    /** @brief 根据属性名与值过滤节点集合
     * @param nodes - 待过滤匠节点集合
     * @param attributeName - 属性名条件
     * @param attributeValue - 属性值条件
     * @param option - 选项范围[TOption::Match_CaseInsensitive | TOption::Match_Regex | TOption::Match_Whole]
     * - TOption::Match_CaseInsensitive: 大小写不敏感
     * - TOption::Match_Whole: 全词匹配
     * - TOption::Match_Regex: 正则表达式匹配
     * @return 满足条件的节点集合
     */
    static CbwXmlNodes FilterNodesByAttribute(CbwXmlNodes& nodes, QString attributeName, QString attributeValue, TOptions option = TOption::Match_Whole);

public: // 构造析构函数
    /** @brief 构造函数 － 指定节点名称与节点值
     * @param nodeName - 目标节点名
     * @param value - 目标节点值
     */
    CbwXmlNode(QString nodeName, QString value = "");
    /** @brief 析构函数
     */
    ~CbwXmlNode();

    /** @brief 克隆操作，即将自身Clone出一个新的节点，与自身内容完全一样（地址不同）
     * @param xmlFile
     * @return 克隆出的新节点
     */
    CbwXmlNode * Clone(CbwXML * xmlFile = NULL);
    /** @brief Assign操作，将srcNode中的内容以深拷贝方式拷贝到本节点中
     * @param srcNode - 源节点
     * @param option - 选项范围[TOption::DoInSub]
     * - TOption::DoInSub: 拷贝内容包括子节点
     */
    void Assign(CbwXmlNode * srcNode, TOptions option = TOption::DoInSub);
public: // 本身属性
    PROPERTY_M_rw(QString, Name);     // 名称
    PROPERTY_M_rw(QString, Value);    // 值
    PROPERTY_M_rw(long, Tag);                    // Tag值，可用于绑定其它对象
    PROPERTY_M_rw(CbwXML *, XmlFile);           // XML文档对象
    PROPERTY_M_rW(CbwXmlNode *, ParentNode);    // 父节点对象
public: // 级别
    PROPERTY_M_rw(int, Level);                  // 节点所处级别,主要是为缩进而设计的
    void AdjustLevel(int currentLevel);         // 调整级别 － 本节点级别为currentLevel, 子节点级别相应+1 ...

public: // 子节点
    /** @brief 返回指定下标处的子节点
     * @param index - 目标下标值
     * @return index下标处的子节点
     */
    CbwXmlNode * GetNodeAt(int index);
    /** @brief 添加一个子节点 ==> Xml节点对象
     * @param node - 待添加节点
     * @return 本节点，以便级联操作
     */
    CbwXmlNode * AddNode(CbwXmlNode * node);
    /** @brief 添加一个子节点 ==> 用节点名称与节点值构造一个Xml节点对象,再添加之
     * @param nodeName - 待添加节点名
     * @param value - 待添加节点值
     * @return 本节点，以便级联操作
     */
    CbwXmlNode * AddNode(QString nodeName, QString value = "");
    /** @brief 在目标位置插入子节点
     * @param index - 目标位置
     * @param subNode - 目标节点
     * @return 本节点，以便级联操作
     */
    CbwXmlNode * InsertNode(int index, CbwXmlNode * subNode);
    /** @brief 在目标位置插入子节点
     * @param index - 目标位置
     * @param nodeName - 目标节点名
     * @param value - 目标节点值
     * @return 本节点，以便级联操作
     */
    CbwXmlNode * InsertNode(int index, QString nodeName, QString value = "");
    /** @brief 删除指定下标处的节点
     * @param index - 待删除节点的下标值
     * @return 本节点，以便级联操作
     */
    CbwXmlNode * DeleteNodeAt(int index);
    /** @brief 删除目标节点
     * @param subNode - 待删除的节点
     * @return 本节点，以便级联操作
     */
    CbwXmlNode * DeleteNode(CbwXmlNode *& subNode);
    /** @brief 返回指定节点所处下标索引值
     * @param node - 目标节点
     * @return 指定节点所处下标索引值
     */
    int  IndexOf(CbwXmlNode * node);
    /** @brief 交换两个节点
     * @param index1 - 节点1的下标
     * @param index2 - 节点2的下标
     */
    void Swap(int index1, int index2);
    /** @brief 改变相应下标位置
     * @param currentIndex - 原下标值
     * @param expectIndex - 目标下标值
     */
    void RePosition(int currentIndex, int expectIndex);
    /** @brief 根据节点名称获取或创建目标节点（nodeName可为路径）
     * @param nodeNameOrPath - 节点名或路径名
     * @param option - 选项范围[TOption::ClearOther]
     * - TOption::ClearOther: 最终节点清空所有属性与子节点
     * @return 获取或创建的目标节点
     */
    CbwXmlNode * GetOrCreateNode(QString nodeNameOrPath, TOptions option = TOption::NoOption);
    /** @brief 根据节点名称查找目标节点
     * @param nodeName - 目标节点名称
     * @param option - 选项范围[TOption::DoInSub]
     * - TOption::DoInSub: 如果本节点中未找到，则继续在子节点中查找
     * @return 目标节点
     */
    CbwXmlNode * NodeByName(QString nodeName, TOptions option = TOption::NoOption);
    /** @brief 获取本节点路径名称
     * @param delimiter - 路径分隔符
     * @return 本节点路径名称
     */
    QString GetPath(QString delimiter = "->");
    /** @brief 取得满足路径条件的所有子节点(路径全匹配)
     * @param path - 目标路径
     * @param delimiter - 路径分隔符
     * @return 满足路径条件的所有子节点
     */
    CbwXmlNodes AllNodesByPath(QString path, QString delimiter= "->");
    /** @brief 取得所有节点集合
     * @param option - 选项范围[TOption::ContainMe | TOption::First_Child | TOption::First_Depth]
     * - TOption::ContainMe: 结果中包括本节点
     * - TOption::First_Child: 若结果中包括本节点，则本节点在最后
     * - TOption::First_Depth: 深度优先
     * @return
     */
    CbwXmlNodes AllSubNodes(TOptions option = TOption::First_Depth | TOption::ContainMe | TOption::First_Depth);

    PROPERTY_M_rw(CbwXmlNodes, SubNodes);       // 子节点列表
    PROPERTY_M_R(CbwXmlNode *, LastNode);       // 最后一个子节点
    PROPERTY_M_R(int, ElementCount);

public: // 属性
    /** @brief 添加属性， 名为name， 值为value
     * @param name - 待添加的属性名
     * @param value - 待添加的属性值
     * @param option - 选项范围[TOption::ClearOther | TOption::AllowNull]
     * - TOption::ClearOther: 添加前，清空已有属性
     * - TOption::AllowNull: 允许添加空值
     * @return 本节点，以便级联操作
     */
    CbwXmlNode * AddAttribute(QString name, QString value, TOptions option = TOption::NoOption);
    /** @brief 添加整数属性， 名为name， 值为 value
     * @param name - 待添加的属性名
     * @param value - 待添加的整数属性值
     * @param option 选项范围[TOption::ClearOther]
     * - TOption::ClearOther: 添加前，清空已有属性
     * @return 本节点，以便级联操作
     */
    CbwXmlNode * AddAttribute_Int(QString name, int value, TOptions option = TOption::NoOption);
    /** @brief 添加浮点数属性， 名为name， 值为 value
     * @param name - 待添加的属性名
     * @param value - 待添加的浮点数属性值
     * @param fmt - 浮点数的格式化方式，缺省为%f
     * @param option 选项范围[TOption::ClearOther]
     * - TOption::ClearOther: 添加前，清空已有属性
     * @return 本节点，以便级联操作
     */
    CbwXmlNode * AddAttribute_Double(QString name, double value, QString fmt = "%f", TOptions option = TOption::NoOption);
    /** @brief 添加点属性， 名为name， 值为 p
     * @param name - 待添加的属性名
     * @param p - 待添加的点属性值
     * @param option 选项范围[TOption::ClearOther]
     * - TOption::ClearOther: 添加前，清空已有属性
     * @return 本节点，以便级联操作
     */
    CbwXmlNode * AddAttribute_Point(QString name, QPoint p, TOptions option = TOption::NoOption);
    /** @brief 添加矩形属性， 名为name， 值为 rect
     * @param name - 待添加的属性名
     * @param rect - 待添加的矩形属性值
     * @param option - 选项范围[TOption::RECT_RightBottom | TOption::RECT_WidthHeight]
     * - TOption::RECT_RightBottom: rect属性值中，第3、4个数据为右、下
     * - TOption::RECT_WidthHeight: rect属性值中，第3、4个数据为宽、高
     * @return 本节点，以便级联操作
     */
    CbwXmlNode * AddAttribute_Rect(QString name, QRect rect, TOptions option = TOption::RECT_RightBottom);
    /** @brief 添加布尔属性， 名为name， 值为 value
     * @param name - 待添加的属性名
     * @param value - 待添加的布尔属性值
     * @param option 选项范围[TOption::ClearOther]
     * - TOption::ClearOther: 添加前，清空已有属性
     * @return 本节点，以便级联操作
     */
    CbwXmlNode * AddAttribute_Bool(QString name, bool value, TOptions option = TOption::NoOption);
    /** @brief 批量添加属性
     * @param name - 待添加的属性名
     * @param value - 待添加的属性值
     * @param delimiterString - 分隔符
     * @param option - 选项范围[TOption::ClearOther]
     * - TOption::ClearOther: 添加前，清空已有属性
     * @return 本节点，以便级联操作
     */
    CbwXmlNode * AddAttributes(QString name, QString value, QString delimiterString = ";", TOptions option = TOption::ClearOther);
    /** @brief 添加属性，属性值通过格式化字符串方式设置
     * @param name - 待添加的属性名
     * @param format - 格式
     * @return
     */
    CbwXmlNode * AddAttribute_Format(QString name, QString format, ...);
    /** @brief 获取本节点是否有属性的标志
     * @return 属性数目不为0，则返回true; 否则，返回false
     */
    bool HasAttributes();
    /** @brief 判断本节点中是否包含属性attributeName
     * @param attributeName - 待检测的属性名称
     * @return 本节点包含属性attributeName的状态
     */
    bool ContainAttribute(QString attributeName);
    /** @brief 删除名为attributeName的属性
     * @param attributeName - 待删除属性名
     * @return 本节点，以便级联操作
     */
    CbwXmlNode * EraseAttribute(QString attributeName);
    /** @brief 替换属性的内容 - 主要用于粘贴时替换粘贴内容中原有的连接关系因元件名称变化而导致的连接关系变化
     * @param oldContent - 原属性内容
     * @param newContent - 新属性内容
     * @param option - 选项范围[TOption::Match_CaseInsensitive | TOption::Keep_Name | TOption::DoInSub]
     * - TOption::Match_CaseInsensitive: 大小写不敏感
     * - TOption::Keep_Name: 保持Name不变，即Name属性不修改
     * - TOption::DoInSub: 子项中也替换处理
     * @return 本节点，以便级联操作
     */
    CbwXmlNode * ReplaceAttribute(QString oldContent, QString newContent, TOptions option = TOption::DoInSub | TOption::Keep_Name);
    /** @brief 根据节点属性查找目标节点
     * @param attributeName - 目标属性名称
     * @param attributeValue - 目标属性值
     * @param option - 选项范围[TOption::DoInSub]
     * - TOption::DoInSub: 如果本节点中未找到，则继续在子节点中查找
     * @param delimeter - 分隔符
     * @return 目标节点
     */
    CbwXmlNode * NodeByAttribute(QString attributeName, QString attributeValue, TOptions option = TOption::NoOption, QString delimeter = ".");

    // 根据属性名称返回属性值
    /** @brief 取得属性名为name的属性值，若无，则置为defaultValue
     * @param name - 目标属性名
     * @param defaultValue - 无name属性名时，返回的缺省值
     * @param option - 选项范围[TOption::DeleteAfterRead] - 读后删除
     * @return 目标属性值
     */
    QString     AttributeValueByName(QString name, QString defaultValue = "", TOptions option = TOption::NoOption);
    /** @brief 取得属性名为name的整型属性值，若无，则置为defaultValue
     * @param name - 目标属性名
     * @param defaultValue - 无name属性名时，返回的缺省值
     * @param option - 选项范围[TOption::DeleteAfterRead] - 读后删除
     * @return 目标属性值
     */
    long        AttributeValueByName_Int(QString name, int defaultValue = 0, TOptions option = TOption::NoOption);
    /** @brief 取得属性名为name的颜色属性值，若无，则置为defaultValue
     * @param name - 目标属性名
     * @param defaultValue - 无name属性名时，返回的缺省值
     * @param option - 选项范围[TOption::DeleteAfterRead] - 读后删除
     * @return 目标属性值
     */
    QColor      AttributeValueByName_Color(QString name, QColor defaultValue = QColor(0, 0, 0, 255), TOptions option = TOption::NoOption);
    /** @brief 取得属性名为name的对象属性值
     * @param name - 目标属性名
     * @param option - 选项范围[TOption::DeleteAfterRead] - 读后删除
     * @return 目标属性值
     */
    QObject *	AttributeValueByName_Object(QString name, TOptions option = TOption::NoOption);
    /** @brief 取得属性名为name的浮点型属性值，若无，则置为defaultValue
     * @param name - 目标属性名
     * @param defaultValue - 无name属性名时，返回的缺省值
     * @param option - 选项范围[TOption::DeleteAfterRead] - 读后删除
     * @return 目标属性值
     */
    double 		AttributeValueByName_Double(QString name, double defaultValue = 0, TOptions option = TOption::NoOption);
    /** @brief 取得属性名为name的布尔型属性值，若无，则置为defaultValue
     * @param name - 目标属性名
     * @param defaultValue - 无name属性名时，返回的缺省值
     * @param option - 选项范围[TOption::DeleteAfterRead] - 读后删除
     * @return 目标属性值
     */
    bool 		AttributeValueByName_Bool(QString name, bool defaultValue = false, TOptions option = TOption::NoOption);
    /** @brief 取得属性名为name的点型属性值，若无，则置为defaultValue
     * @param name - 目标属性名
     * @param defaultValue - 无name属性名时，返回的缺省值
     * @param option - 选项范围[TOption::DeleteAfterRead] - 读后删除
     * @return 目标属性值
     */
    QPoint		AttributeValueByName_Point(QString name, QPoint defaultValue = QPoint(), TOptions option = TOption::NoOption);
    /** @brief 取得属性名为name的矩形属性值，若无，则置为defaultValue
     * @param name - 目标属性名
     * @param defaultValue - 无name属性名时，返回的缺省值
     * @param option - 选项范围[TOption::DeleteAfterRead] - 读后删除
     * @return 目标属性值
     */
    QRect		AttributeValueByName_Rect(QString name, QRect defaultValue = QRect(), TOptions option = TOption::NoOption);

    PROPERTY_M_rw(TNameValues, Attributes);     // 属性列表
    PROPERTY_M_R(int, AttributeNumber);// 属性数目

public: // 整体管理
    /** @brief 删除所有子节点
     * @param clearAttributeFlag - 删除自身属性的标志
     */
    void Clear(bool clearAttributeFlag = false);
    PROPERTY_M_rw(bool, PromptWhenDelete);      // 删除时提示，主要用于调试

public: // IO - 读入
    /** @brief 从字符串content中读入本节点内容
     * @param content - 包括待解析内容的字符串
     */
    void ReadFromString(QString content);       // 从字符串content中读入本节点内容
    /** @brief 自字符串列表中读取
     * @param list - 包括待解析内容的字符串列表
     * @param index - 待解析的起始行数
     * @param count - list的总行数
     */
    void LoadFromList(QStringList&list, int&index, int&count);
    /** @brief 读取属性
     * @param attributes - 待解析的属性内容
     */
    void LoadAttribute(QString attributes);

public: // IO - 写出
    /** @brief 将内容格式化保存到字符串列表中
     * @param list - 目标字符串列表
     * @param option - 选项范围[TOption::DoInSub]
     * - TOption::DoInSub: 包括子项内容
     */
    void SaveToList(QStringList &list, TOptions option = TOption::DoInSub) const;
    /** @brief 获取提示信息
     * @param delimiterString - 分隔字符串
     * @param option - 选项范围[TOption::OnlyMe]
     * - TOption::OnlyMe: 只输出自身信息
     * @return 结果提示信息
     */
    QString GetHint(QString delimiterString = "\n", TOptions option = TOption::AutoIdent | TOption::DoInSub) const;
    PROPERTY_R(QString, Text);
};

class CbwXML : public QObject {
    Q_OBJECT;
    PROPERTY_M_rw(QString, FileName);           // 文件名称
    PROPERTY_M_r(CbwXmlNode *, RootNode);       // Xml根节点
public:
    static CbwXmlNode * PropertyTransNode;
    /** @brief 构造函数，指定文件名称与根节点名称
     * @param fileName - 文件名称
     * @param rootName - 根节点名称
     */
    CbwXML(QString fileName, QString rootName = "DrGraph");
    /** @brief 读入XML内容
     *  @param option 文件不存在时，提示出错信息
     */
    void Read();
    /** @brief 解析目标字符串列表
     * @param destination - 包括待解析信息的目标字符串列表
     */
    void ReadFromStringList(QStringList& destination);
    /** @brief 保存XML内容到文件中
     */
    void Save();
    /** @brief 将XML内容写入字符串列表中
     * @param destination - 目标字符串列表
     */
    void SaveToStringList(QStringList& destination, TOptions option = TOption::AutoIdent | TOption::DoInSub);
};

#endif // CBWXML_H
