import QtQuick
import QtQuick.Layouts
import DrGraph
import QtQuick.Controls
import QtQuick.Controls.Basic
import QtQuick.Controls.impl
import "../Ribbon/utils.js" as Utils

TreeView {
    id: treeView
    anchors.fill: parent
    anchors.margins: 10
    // clip: true // 启用裁剪以确保内容不会超出可视区域
    
    // 移除clip以确保背景可见
    clip: false
    
    // // 使用直接的背景矩形，放在TreeView内部
    // Rectangle {
    //     id: treeBackground
    //     anchors.fill: parent
    //     color: 'lightblue' // DrTheme.Color.tv_bg
    //     z: -1 // 确保在所有内容之下
    // }

    enum ViewType    // 枚举 - 视图类型 - 自动决定图标
    {
        View_Normal = 0,   // 普通视图
        View_File = 1,   // 文件视图
        View_None
    }
    property int viewType: DrTreeView.View_None

    property string config: ''  // 直观配置，按缩进方式描述
    onConfigChanged: {
        var json = Utils.parseConfigToTreeItems(config)
        items = json
    }

    property var items: {}
    onItemsChanged: {
        treeModel.updateItems(JSON.stringify(items))
    }

    selectionModel: ItemSelectionModel {} // 选择模型 - 用于处理节点的选择状态管理

    model: TreeModel { 
        id: treeModel    
    }

    delegate: TreeViewDelegate { // 委托组件 - 定义每个树节点的外观与交互行为 - 包括：背景颜色控制、展开指示器、文本内容显示及点击事件处理
        id: viewDelegate
        readonly property real _padding: 0
        readonly property real szHeight: contentItem.implicitHeight * 2

        /// 根据内容自动计算委托尺寸
        implicitWidth: parent.width // _padding + contentItem.x + contentItem.implicitWidth + _padding
        implicitHeight: szHeight

        background: Rectangle { // 背景定义 - 控制每行的背景色和选中效果
            id: background
            anchors.fill: parent
            color: { // 动态背景颜色逻辑
                if (viewDelegate.model.row === viewDelegate.treeView.currentRow) 
                    return DrTheme.Color.tv_select_bg  // 选中行的背景色
                if (viewDelegate.treeView.alternatingRows && viewDelegate.model.row % 2 !== 0) 
                    return DrTheme.Color.tv_odd_bg                
                return DrTheme.Color.tv_bg
            }
            Rectangle { // 选中指示器
                width: viewDelegate._padding
                height: parent.height
                visible: !viewDelegate.model.column
                color: {
                    if (viewDelegate.model.row === viewDelegate.treeView.currentRow) {
                        return (Application.styleHints.colorScheme === Qt.Light) ?
                                    Qt.darker(palette.highlight, 1.25) :
                                    Qt.lighter(palette.highlight, 2.)
                    } else {
                        return "transparent"
                    }
                }
            }
        }
        
        // 节点左边的竖线 - 使用不同的实现方式
        Rectangle {
            width: 2            
            height: viewDelegate.height // 从当前节点顶部延伸到底部
            x: viewDelegate.depth * viewDelegate.indentation / 2
            y: 0
            color: '#DDDDDD'
            opacity: Math.min(0.4 + viewDelegate.depth / 5.0, 1.0)
            z: 1 // 确保在内容之下
            visible: viewDelegate.depth > 0
            clip: false          
        }        

        indicator: Item {
            id: indicator
            x: viewDelegate.depth * viewDelegate.indentation / 2
            // 调整位置以确保图标居中显示在节点缩进区域
            implicitWidth: viewDelegate.szHeight
            implicitHeight: viewDelegate.szHeight
            visible: viewDelegate.isTreeNode && viewDelegate.hasChildren
            rotation: viewDelegate.expanded ? 90 : 0            
            TapHandler {
                onSingleTapped: {
                    let index = viewDelegate.treeView.index(viewDelegate.model.row, viewDelegate.model.column)
                    viewDelegate.treeView.selectionModel.setCurrentIndex(index, ItemSelectionModel.NoUpdate)
                    viewDelegate.treeView.toggleExpanded(viewDelegate.model.row)
                }
            }
            DrIcon {
                id: icon
                width: 8
                height: 8
                x: parent.width / 2 - width
                y: parent.height / 2 - height
                src: "${RES}/images/Arrows/AngleRight_16x16.png"
                colorIcon: palette.buttonText
            }
        }
        contentItem: RowLayout {
            z: 10 // 确保内容在所有线条之上
            anchors.left: indicator.right
            anchors.leftMargin: -2
            anchors.verticalCenter: parent.verticalCenter
            width: parent.width
            DrIcon {
                visible: treeView.viewType !== DrTreeView.View_None
                width: 16
                height: 16
                src: {
                    var currentViewType = treeView.viewType;
                    
                    // 直接使用数值进行比较，避免枚举访问问题
                    if (currentViewType === DrTreeView.View_File) {
                        if (viewDelegate.hasChildren) {
                            return "${RES}/images/FileType/Folder.png";
                        } else {
                            var fileName = viewDelegate.model.display;
                            var dotIndex = fileName.lastIndexOf('.');
                            var fileExtension = dotIndex !== -1 ? fileName.substring(dotIndex + 1).toLowerCase() : '';
                            return "${RES}" + `/images/FileType/file_${fileExtension}.png`;
                        }
                    } else {
                        return "${RES}/images/Format/ListBullets_16x16.png";
                    }
                }                          
                colorIcon: palette.buttonText
            }
            Label {
                text: viewDelegate.model.display
                elide: Text.ElideRight
                font.pointSize: 11
            }
            Item {  // 弹性空间
                Layout.fillWidth: true
            }
        }
    }
}
