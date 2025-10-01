import QtQuick
import QtQuick.Layouts
import QtQuick.Controls
import QtQuick.Controls.Basic
import QtQuick.Controls.impl
import DrGraph
import './Ribbon'
import "./Ribbon/utils.js" as Utils

RibbonWindow {        
    id: mainWindow
    width: 1500
    height: 850
    title: qsTr('Ribbon Demo')

    ribbon.toolBars: // 所有工具栏的配置
    [ // 工具栏列表
        {   // 工具栏
            "name":"ribbonToolBar_Clipboard", // 工具栏名称
            "text":"剪贴板",    // 工具栏标题
            "items": [  // 工具栏按钮等单项列表
                {"text": "连接WSS", "iconSrc": "PushpinOutlined", "tag": 1, "message": "wss.connect"},
                {"text": "断开WSS", "iconSrc": "FilterOutlined", "tag": 2, "message": "wss.disConnect"},
                {"text": "浏览", "iconSrc": "SearchOutlined", "color": "red", "tag": 2, "message": "wss.dir"},
                {"text": "打印", "iconSrc": "FilterOutlined", "beginGroup": true},
                {"text": "预览", "iconSrc": "SearchOutlined"},
                {"text": "邮件erq", "iconSrc": "FilterOutlined", "iconSize": 32,
                    "menus": [
                        {"text": "查找", "iconSrc": "SearchOutlined"},
                        {"text": "保存", "iconSrc": "PushpinOutlined"},
                        {"text": "打印", "iconSrc": "FilterOutlined"},
                        {"text": "预览", "iconSrc": "SearchOutlined"},
                        {"text": "邮件", "iconSrc": "FilterOutlined"}
                    ]
                },
                {"text": "预览", "iconSrc": "SearchOutlined"},
                {"text": "保存", "iconSrc": "PushpinOutlined"},
                {"text": "预览", "iconSrc": "SearchOutlined"},
                {"text": "邮件", "iconSrc": "FilterOutlined", "iconSize": 32},
                {"text": "保存", "iconSrc": "PushpinOutlined"},
                {
                    "type": "RibbonGallery", 
                    "colCount": 6, 
                    "buttons" : [
                        {"text": "查找", "iconSrc": "SearchOutlined"},
                        {"text": "交换", "iconSrc": "SwapOutlined"},
                        {"text": "推拉", "iconSrc": "PushpinOutlined"},
                        {"text": "过滤", "iconSrc": "FilterOutlined"},
                        {"text": "排序", "iconSrc": "SortAscendingOutlined"},
                        
                        {"text": "交换", "iconSrc": "SwapOutlined"},
                        {"text": "推拉", "iconSrc": "PushpinOutlined"},
                        {"text": "过滤", "iconSrc": "FilterOutlined"},
                        {"text": "排序", "iconSrc": "SortAscendingOutlined"},
                        {"text": "查找", "iconSrc": "SearchOutlined"},
                        
                        {"text": "推拉", "iconSrc": "PushpinOutlined"},
                        {"text": "过滤", "iconSrc": "FilterOutlined"},
                        {"text": "排序", "iconSrc": "SortAscendingOutlined"},
                        {"text": "查找", "iconSrc": "SearchOutlined"},
                        {"text": "交换", "iconSrc": "SwapOutlined"},
                        
                        {"text": "过滤", "iconSrc": "FilterOutlined"},
                        {"text": "排序", "iconSrc": "SortAscendingOutlined"},
                        {"text": "查找", "iconSrc": "SearchOutlined"},
                        {"text": "交换", "iconSrc": "SwapOutlined"},
                        {"text": "推拉", "iconSrc": "PushpinOutlined"},
                        
                        {"text": "排序", "iconSrc": "SortAscendingOutlined"},
                        {"text": "查找", "iconSrc": "SearchOutlined"},
                        {"text": "交换", "iconSrc": "SwapOutlined"},
                        {"text": "推拉", "iconSrc": "PushpinOutlined"},
                        {"text": "过滤", "iconSrc": "FilterOutlined"}
                    ], 
                    "menus": [
                        {"text": "查找", "iconSrc": "SearchOutlined", "iconSize": 48},
                        {"text": "保存", "iconSrc": "PushpinOutlined"},
                        {"text": "打印", "iconSrc": "FilterOutlined"},
                        {"text": "预览", "iconSrc": "SearchOutlined"},
                        {"text": "邮件", "iconSrc": "FilterOutlined"}
                    ]
                }
            ]
        },
        {
            "name":"clipboard",
            "text":"图像处理",
            "items": [
                {"text": "保存", "iconSrc": "PushpinOutlined"},
                {"text": "打印", "iconSrc": "FilterOutlined"},
                {"text": "预览", "iconSrc": "SearchOutlined"},
                {"text": "预览", "iconSrc": "SearchOutlined"},
                {"text": "打印", "iconSrc": "FilterOutlined"},
                {"text": "邮件", "iconSrc": "FilterOutlined", "iconSize": 32},
                {"text": "预览", "iconSrc": "SearchOutlined"},
                {"text": "保存", "iconSrc": "PushpinOutlined"},
                {"text": "预览", "iconSrc": "SearchOutlined"},
                {"text": "邮件", "iconSrc": "FilterOutlined", "iconSize": 32},
                {"text": "保存", "iconSrc": "PushpinOutlined"},
                {
                    "type": "RibbonGallery", 
                    "colCount": 6, 
                    "buttons" : [
                        {"text": "查找", "iconSrc": "SearchOutlined"},
                        {"text": "交换", "iconSrc": "SwapOutlined"},
                        {"text": "推拉", "iconSrc": "PushpinOutlined"},
                        {"text": "过滤", "iconSrc": "FilterOutlined"},
                        {"text": "排序", "iconSrc": "SortAscendingOutlined"},
                        
                        {"text": "交换", "iconSrc": "SwapOutlined"},
                        {"text": "推拉", "iconSrc": "PushpinOutlined"},
                        {"text": "过滤", "iconSrc": "FilterOutlined"},
                        {"text": "排序", "iconSrc": "SortAscendingOutlined"},
                        {"text": "查找", "iconSrc": "SearchOutlined"},
                        
                        {"text": "推拉", "iconSrc": "PushpinOutlined"},
                        {"text": "过滤", "iconSrc": "FilterOutlined"},
                        {"text": "排序", "iconSrc": "SortAscendingOutlined"},
                        {"text": "查找", "iconSrc": "SearchOutlined"},
                        {"text": "交换", "iconSrc": "SwapOutlined"},
                        
                        {"text": "过滤", "iconSrc": "FilterOutlined"},
                        {"text": "排序", "iconSrc": "SortAscendingOutlined"},
                        {"text": "查找", "iconSrc": "SearchOutlined"},
                        {"text": "交换", "iconSrc": "SwapOutlined"},
                        {"text": "推拉", "iconSrc": "PushpinOutlined"},
                        
                        {"text": "排序", "iconSrc": "SortAscendingOutlined"},
                        {"text": "查找", "iconSrc": "SearchOutlined"},
                        {"text": "交换", "iconSrc": "SwapOutlined"},
                        {"text": "推拉", "iconSrc": "PushpinOutlined"},
                        {"text": "过滤", "iconSrc": "FilterOutlined"}
                    ], 
                    "menus": [
                        {"text": "查找", "iconSrc": "SearchOutlined", "iconSize": 24},
                        {"text": "保存", "iconSrc": "PushpinOutlined", "iconSize": 24},
                        {"text": "打印", "iconSrc": "FilterOutlined", "iconSize": 24},
                        {"text": "预览", "iconSrc": "SearchOutlined", "iconSize": 24},
                        {"text": "邮件", "iconSrc": "FilterOutlined", "iconSize": 24}
                    ]
                }
            ]
        }
    ]

    ribbon.tabs: // RibbonTabs
    [
        {
            "name": "ribbonTab_Start",
            "text": "开始",
            "toolBars": [
                "ribbonToolBar_Clipboard","clipboard"
            ]
        },
        {
            "name": "ribbonTab_Edit",
            "text": "编辑",
            "toolBars": [
                "ribbonToolBar_Clipboard"
            ]
        },
        {
            "name": "ribbonTab_Design",
            "text": "设计","toolBars": [
                "clipboard"
            ]
        },
        {
            "name": "ribbonTab_Layout",
            "text": "页面布局",
        },
        {
            "name": "ribbonTab_Reference",
            "text": "引用",
        }
    ]

    docksite.panels:
    {
        "kind": "horz",
        "panels": [
            {
                "name": "panel_navigator",
                "title": "导航栏",
                "width": 300
            },
            {
                "width": 0,
                "kind": "vert",
                "panels": [
                    // {
                    //     "name": "panel_top",
                    //     "height": 200
                    // },
                    {
                        "name": "panel_center",
                        "title": "图1",
                        "height": 0
                    },
                    {
                        "name": "panel_output",
                        "title": "日志",
                        "height": 200
                    }                    
                ]
            // },
            // {
            //     "name": "panel_right",
            //     "width": 300
            }
        ]
    }

    // Item {
    //     id: container
    //     Rectangle {
    //         anchors.top: parent.top
    //         anchors.left: parent.left
    //         anchors.right: parent.right
    //         height: 40
    //         RowLayout {
    //             anchors.fill: parent
    //             spacing: 5
    //             Layout.alignment: Qt.AlignLeft | Qt.AlignVCenter
    //             DrIcon {    // src
    //                 id: iconTest
    //                 Layout.leftMargin: parent.spacing
    //                 src: "780.svg"  // DrTextIcon.FileSearchOutlined // "qrc:/DrGraph/resources/ images/huskarui_icon.svg"  // "780.svg" //
    //                 iconSize: 16 
    //                 width: iconSize
    //                 height: iconSize
    //             }
    //             DrText {
    //                 id: drText
    //                 text: "Hello DrUI!"
    //             }
    //             Item {  // 弹性空间 - 将title推到中间
    //                 Layout.fillWidth: true
    //             }           
                
    //         }
    //     }
    // }

    DrTreeView {
        viewType: DrTreeView.View_File
        id: treeView
        alternatingRows: false
        config: `
qml
	Ribbon
		DockPanel.qml
		DockSite.qml
		DrButton.qml
		DrIcon.qml
		DrScrollBar.qml
		DrTabView.qml
		DrText.qml
		DynamicComponent.qml
		InnerBorder.qml
    Control
        DrTextIcon.qml
        DrTextIcon.FileSearchOutlined.qml
        DrTextIcon.FileSearchOutlined.svg.qml
cpp
    DrApp.cpp
    DrApp.h
    DrBackground.cpp
    DrBackground.h
    DrButton.cpp
    DrButton.h
    DrIcon.cpp
    DrIcon.h
    DrScrollBar.cpp
    DrScrollBar.h
    DrText.cpp
    DrText.h
    DynamicComponent.cpp
    DynamicComponent.h
    InnerBorder.cpp
    InnerBorder.h
    DrTextIcon.cpp
    DrTextIcon.h
    DrTextIcon.FileSearchOutlined.cpp
`
        // items: {
        //     "text": "qml",
        //     "items": [
        //         {
        //         "text": "Ribbon",
        //         "items": [
        //             {
        //             "text": "DockPanel.qml"
        //             },
        //             {
        //             "text": "DockSite.qml"
        //             },
        //             {
        //             "text": "DrButton.qml"
        //             },
        //             {
        //             "text": "DrIcon.qml"
        //             },
        //             {
        //             "text": "DrScrollBar.qml"
        //             }
        //         ]
        //         }
        //     ]
        //     }
        // anchors.fill: parent
        // clip: true
    }
    // TreeView {
    //     id: treeView
    //     anchors.fill: parent
    //     anchors.margins: 10
    //     clip: true

    //     selectionModel: ItemSelectionModel {} // 选择模型 - 用于处理节点的选择状态管理

    //     model: TreeModel { // 数据源 - 提供树形结构的数据模型（此处使用TreeModel）   
    //         items: '{"text":"Root","items":[{"text":"Child 1","items":[{"text":"Child 1-1"},{"text":"Child 1-2"}]},{"text":"Child 2"}]}'
    //     }

    //     delegate: TreeViewDelegate { // 委托组件 - 定义每个树节点的外观与交互行为 - 包括：背景颜色控制、展开指示器、文本内容显示及点击事件处理
    //         id: viewDelegate
    //         readonly property real _padding: 0
    //         readonly property real szHeight: contentItem.implicitHeight * 2

    //         /// 根据内容自动计算委托尺寸
    //         implicitWidth: parent.width // _padding + contentItem.x + contentItem.implicitWidth + _padding
    //         implicitHeight: szHeight

    //         background: Rectangle { // 背景定义 - 控制每行的背景色和选中效果
    //             id: background
    //             anchors.fill: parent
    //             color: { // 动态背景颜色逻辑
    //                 if (viewDelegate.model.row === viewDelegate.treeView.currentRow) {
    //                     return Qt.lighter(palette.highlight, 1.2)
    //                 } else {
    //                     return palette.base
    //                     // if (viewDelegate.treeView.alternatingRows && viewDelegate.model.row % 2 !== 0) {
    //                     //     return (Application.styleHints.colorScheme === Qt.Light) ?
    //                     //                 Qt.darker(palette.alternateBase, 1.25) :
    //                     //                 Qt.lighter(palette.alternateBase, 2.)
    //                     // } else {
    //                     //     return palette.base
    //                     // }
    //                 }
    //             }
    //             Rectangle { // 选中指示器 - 在左侧显示一个垂直彩色条表示当前选中行
    //                 width: viewDelegate._padding
    //                 height: parent.height
    //                 visible: !viewDelegate.model.column
    //                 color: {
    //                     if (viewDelegate.model.row === viewDelegate.treeView.currentRow) {
    //                         return (Application.styleHints.colorScheme === Qt.Light) ?
    //                                     Qt.darker(palette.highlight, 1.25) :
    //                                     Qt.lighter(palette.highlight, 2.)
    //                     } else {
    //                         return "transparent"
    //                     }
    //                 }
    //             }
    //         }

    //         indicator: Item {
    //             id: indicator
    //             x: viewDelegate.depth * viewDelegate.indentation / 2
    //             // 调整位置以确保图标居中显示在节点缩进区域
    //             implicitWidth: viewDelegate.szHeight
    //             implicitHeight: viewDelegate.szHeight
    //             visible: viewDelegate.isTreeNode && viewDelegate.hasChildren
    //             rotation: viewDelegate.expanded ? 90 : 0
    //             // Rectangle {
    //             //     anchors.centerIn: parent
    //             //     width: parent.width
    //             //     height: parent.height
    //             //     color: '#eeeeee'
    //             // }
    //             TapHandler {
    //                 onSingleTapped: {
    //                     let index = viewDelegate.treeView.index(viewDelegate.model.row, viewDelegate.model.column)
    //                     viewDelegate.treeView.selectionModel.setCurrentIndex(index, ItemSelectionModel.NoUpdate)
    //                     viewDelegate.treeView.toggleExpanded(viewDelegate.model.row)
    //                 }
    //             }
    //             DrIcon {
    //                 width: 8
    //                 height: 8
    //                 x: parent.width / 2 - width
    //                 y: parent.height / 2 - height
    //                 src: "${RES}/images/Arrows/AngleRight_16x16.png"
    //                 colorIcon: palette.buttonText
    //             }
    //         }

    //         contentItem: Label {
    //             anchors.left: indicator.right
    //             anchors.leftMargin: 2
    //             // x: viewDelegate._padding + (viewDelegate.depth + viewDelegate.indentation / 2)
    //             width: parent.width // - viewDelegate._padding - x
    //             text: viewDelegate.model.display
    //             elide: Text.ElideRight
    //         }
    //     }
    // }

    Component.onCompleted: {
        mainWindow.addLog('程序开始', 'warning')

        var fontFamilies = Qt.fontFamilies();
        for (var i = 0; i < fontFamilies.length; i++) {
            if (fontFamilies[i].toLowerCase().includes("icon") || 
                fontFamilies[i].toLowerCase().includes("drui")) {
                mainWindow.addLog(`Found potential icon font: ${fontFamilies[i]}`, 'info');
            }
        }
        docksite.setParent(treeView, "panel_navigator")
        docksite.setParent(output, "panel_output")
        // docksite.setParent(container, "panel_center")
        // icon.iconUrl = "659.svg"; 
    }

    Flickable { 
        id: output
        contentHeight: edit.paintedHeight
        ScrollBar.vertical: DrScrollBar { } // 垂直滚动条
        property var lines: []
        property alias text: edit.text

        TextEdit {
            id: edit
            width: parent.width
            textFormat: TextEdit.RichText
            wrapMode: TextEdit.Wrap
            font {
                family: DrTheme.Primary.fontPrimaryFamily
                pixelSize: DrTheme.Primary.fontPrimarySize + 2
            }
        }
    }

    function addLog(msg, type = "info") {
        if(!output)
            return;
        var now = new Date();
        var milliseconds = String(now.getMilliseconds()).padStart(3, '0');
        var timeString = now.toTimeString().slice(0, 8); // 获取 HH:MM:SS 格式的时间      
        var colorTag = "";
        var levelPrefix = "";
        switch(type) {
            case "debug":
            // case QtDebugMsg:  // 如果你能访问 Qt 枚举
                colorTag = "<font color='#00CED1'>";
                levelPrefix = "[DEBUG]";
                break;
            case "warning":
            // case QtWarningMsg:
                colorTag = "<font color='#7A7A1C'>";
                levelPrefix = "[WARNING]";
                break;
            case "critical":
            case "error":
            // case QtCriticalMsg:
                colorTag = "<font color='#FF0000'>";
                levelPrefix = "[ERROR]";
                break;
            case "fatal":
            // case QtFatalMsg:
                colorTag = "<font color='#800080'>";
                levelPrefix = "[FATAL]";
                break;
            // case QtInfoMsg:
            case "info":
            default:
                colorTag = "<font color='#008000'>";
                levelPrefix = "[INFO]";
        }
        var fullMsg = colorTag + timeString + ":" + milliseconds + " " + levelPrefix + " " + msg + "</font>";
    
        output.lines.push(fullMsg)
        while(output.lines.length > 100)
            output.lines.shift()
        output.text = output.lines.join("<br>")
        output.contentY = output.contentHeight - output.height
    }
}
