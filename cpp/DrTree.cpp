#include <QFile>
#include <QQmlContext>
#include <QGuiApplication>
#include <QFile>
#include <QStringList>
#include <QStack>
#include <qjsonarray.h>
#include <qjsonobject.h>

#include "DrTree.h"
#include "DrLog.h"
#pragma region TreeItem {
TreeItem::TreeItem(QString text, TreeItem *parent)
    : mText(std::move(text)), 
    mParentItem(parent)
{}

TreeItem::~TreeItem()
{
    clear();
}

void TreeItem::clear()
{
    qDeleteAll(mChildItems);
    mChildItems.clear();
}

TreeItem * TreeItem::appendChild(TreeItem * child)
{
    child->mParentItem = this;
    mChildItems.push_back(child);
    return child;
}

TreeItem* TreeItem::appendChild(QString text) {
    auto child = new TreeItem(text, this);
    return appendChild(child);
}

TreeItem *TreeItem::childAt(int row)
{
    return row >= 0 && row < childCount() ? mChildItems.at(row) : nullptr;
}

int TreeItem::childCount() const
{
    return int(mChildItems.size());
}

int TreeItem::indexInParent() const
{
    if (mParentItem == nullptr)
        return 0;
    const auto it = std::find_if(mParentItem->mChildItems.cbegin(), mParentItem->mChildItems.cend(),
                                [this](const TreeItem * treeItem) {
                                    return treeItem == this;
                                });

    if (it != mParentItem->mChildItems.cend())
        return std::distance(mParentItem->mChildItems.cbegin(), it);
    Q_ASSERT(false); // should not happen
    return -1;
}
#pragma endregion TreeItem }

#pragma region TreeModel { 

using namespace Qt::StringLiterals;

TreeModel::TreeModel(QObject *parent)
    : QAbstractItemModel(parent)
    , rootItem(std::make_unique<TreeItem>("Root"))
{
    // auto * child1 = rootItem->appendChild("Child 1");
    // auto * child2 = rootItem->appendChild("Child 2");
    // child1->appendChild("Child 1-1");
    // child2->appendChild("Child 2-1");
    // child2->appendChild("Child 2-2");
    // child2->appendChild("Child 2-3");
    // child2->appendChild("Child 2-4");
    // child2->appendChild("Child 2-5");
}

TreeItem * TreeModel::addItem(QString text, TreeItem *parent) {
    auto child = new TreeItem(text, parent);
    parent->appendChild(child);
    return child;
}

TreeModel::~TreeModel() = default;

int TreeModel::columnCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent);
    return 1; // 只有一列数据
}

QVariant TreeModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || role != Qt::DisplayRole)
        return {};

    TreeItem *item = static_cast<TreeItem*>(index.internalPointer());
    return item->getText();
}

Qt::ItemFlags TreeModel::flags(const QModelIndex &index) const
{
    return index.isValid()
            ? QAbstractItemModel::flags(index) : Qt::ItemFlags(Qt::NoItemFlags);
}

QVariant TreeModel::headerData(int section, Qt::Orientation orientation,
                            int role) const
{
    return orientation == Qt::Horizontal && role == Qt::DisplayRole && section == 0
            ? rootItem->getText() : QVariant{};
}

QModelIndex TreeModel::index(int row, int column, const QModelIndex &parent) const
{
    if (!hasIndex(row, column, parent))
        return {};

    TreeItem *parentItem = parent.isValid()
                            ? static_cast<TreeItem*>(parent.internalPointer())
                            : rootItem.get();

    if (auto *childItem = parentItem->childAt(row))
        return createIndex(row, column, childItem);
    return {};
}

QModelIndex TreeModel::parent(const QModelIndex &index) const
{
    if (!index.isValid())
        return {};

    auto *childItem = static_cast<TreeItem*>(index.internalPointer());
    TreeItem *parentItem = childItem->getParentItem();

    return parentItem != rootItem.get()
            ? createIndex(parentItem->indexInParent(), 0, parentItem) : QModelIndex{};
}

int TreeModel::rowCount(const QModelIndex &parent) const
{
    if (parent.column() > 0)
        return 0;

    const TreeItem *parentItem = parent.isValid()
                                    ? static_cast<const TreeItem*>(parent.internalPointer())
                                    : rootItem.get();

    return parentItem->childCount();
}

void buildTreeFromJson(QJsonObject json, TreeItem * parent) {
    if (json.contains("text")) {
        parent->setText(json["text"].toString());
    }
    if (json.contains("items")) {
        QJsonArray children = json["items"].toArray();
        for (auto child : children) {
            QJsonObject childObject = child.toObject();
            auto * childItem = parent->appendChild("child");
            buildTreeFromJson(childObject, childItem);
        }
    }
}

void TreeModel::setitems(QString items)
{
    // drError("TreeModel::setItems ");
    rootItem->clear();
    QJsonParseError parseError;
    QJsonDocument doc = QJsonDocument::fromJson(items.toUtf8(), &parseError);
    
    if (parseError.error == QJsonParseError::NoError && doc.isObject()) {
        QJsonObject json = doc.object();
        buildTreeFromJson(json, rootItem.get());
    } else {
        // 如果解析失败，添加错误信息到树中
        rootItem->appendChild("Error: Invalid JSON");
        if (parseError.error != QJsonParseError::NoError) {
            rootItem->appendChild("Parse error: " + parseError.errorString());
        }
    }
}

void TreeModel::updateItems(const QString& items) {
    beginResetModel(); // 开始重置模型，通知视图数据即将变化
    setitems(items);
    endResetModel(); // 结束重置模型，通知视图数据已变化
    // emit itemsChanged();
}
#pragma endregion TreeModel }
