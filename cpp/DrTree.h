#ifndef DRTREE_H
#define DRTREE_H

#include <QVariant>
#include <QList>
#include <memory>

#include <QAbstractItemModel>
#include <QModelIndex>
#include <QQmlEngine>
#include "DrMacros.h"

class TreeItem : public QObject
{
    Q_OBJECT
    PROPERTY_M_rw(QString, Text);
    PROPERTY_M_r(TreeItem *, ParentItem);
public:
    explicit TreeItem(QString text, TreeItem *parentItem = nullptr);
    ~TreeItem();

    int indexInParent() const;

    TreeItem* appendChild(TreeItem * child);
    TreeItem* appendChild(QString text);
    int childCount() const;
    TreeItem *childAt(int row);
    void clear();

private:
    std::vector<TreeItem *> mChildItems;
};

class TreeModel : public QAbstractItemModel
{
    Q_OBJECT
    QML_NAMED_ELEMENT(TreeModel)
    // PROPERTY_M_rW(QString, Content)
    // Q_PROPERTY(QString radius WRITE setRadius)
    PROPERTY_W(QString, items)
    Q_PROPERTY(QString items WRITE setitems NOTIFY itemsChanged FINAL)
public:
    Q_DISABLE_COPY_MOVE(TreeModel)
    explicit TreeModel(QObject *parent = nullptr);
    ~TreeModel() override;

    QVariant data(const QModelIndex &index, int role) const override;
    Qt::ItemFlags flags(const QModelIndex &index) const override;
    QVariant headerData(int section, Qt::Orientation orientation,
                        int role = Qt::DisplayRole) const override;
    QModelIndex index(int row, int column,
                const QModelIndex &parent = {}) const override;
    QModelIndex parent(const QModelIndex &index) const override;
    int rowCount(const QModelIndex &parent = {}) const override;
    int columnCount(const QModelIndex &parent = {}) const override;
    
    TreeItem * addItem(QString text, TreeItem *parent);
    Q_INVOKABLE void updateItems(const QString& items);
signals:
    void itemsChanged();
private:
    std::unique_ptr<TreeItem> rootItem;
};

#endif // DRTREE_H
