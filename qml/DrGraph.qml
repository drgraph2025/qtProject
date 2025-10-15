import QtQuick
import QtQuick.Layouts
import QtQuick.Controls
import QtQuick.Controls.Basic
import QtQuick.Controls.impl
import DrGraph
import './Ribbon'
import "./Ribbon/utils.js" as Utils
import DrUI.Custom

RibbonWindow {        
    id: mainWindow
    width: 1500
    height: 850
    title: qsTr('Ribbon Demo')
    
    // 示例：使用自定义的MyPainter组件
    Rectangle {
        id: myCanvas
        anchors.centerIn: parent
        width: 200
        height: 200
        color: "#f0f0f0"
        border.color: "#cccccc"
        border.width: 1
        
        PaintBox {
            id: canvasControl
            anchors.fill: parent
        }
    }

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
 /*
    Rectangle {
        id: textInput
        anchors.fill: parent
        property real progressValue: 0
        ColumnLayout {
            anchors.fill: parent
            spacing: 10 // 添加间距
            DrTextInput {   
                Layout.fillWidth: true
                autoHeight: true
                text: "Hello World"
                fontColor: 'black'
                font.pixelSize: 50
            }
            DrProgressBar {
                id: progressBar
                barHeight: 20
                width: 200
                value: textInput.progressValue  // 当前进度为50%
            }
            Timer {
                interval: 100  // 每100ms更新一次
                running: true
                repeat: true
                onTriggered: {
                    if (textInput.progressValue < 1) {
                        textInput.progressValue += 0.01;
                    } else {
                        textInput.progressValue = 0;
                    }
                }
            }
            DrComboBox {
                id: comboBox
                width: 200
                model: ["选项1", "选项2", "选项3"]
            }
            DrTextArea {
                id: textArea
                Layout.fillWidth: true
                Layout.fillHeight: true // DrTextArea自动填充剩余空间
                placeholderText: "请输入内容..."
                textFormat: Text.RichText // 设置为富文本格式
                // 使用HTML标签设置文本颜色和格式的示例
                text: `<h2>富文本格式示例</h2>
<p><font color="red">红色文本</font></p>
<p><font color="blue">蓝色文本</font></p>
<p><font color="green">绿色文本</font></p>
<p><font size="10">小字号文本</font></p>
<p><font size="16">中字号文本</font></p>
<p><font size="24">大字号文本</font></p>
<p><b>粗体文本</b></p>
<p><i>斜体文本</i></p>
<p><u>下划线文本</u></p>
<p><b><i><font color="purple" size="18">粗斜体紫色大文本</font></i></b></p>
<p>这是一个<a href="https://example.com">超链接</a></p>
<ul>
  <li>列表项1</li>
  <li>列表项2</li>
  <li>列表项3</li>
</ul>
<p>可以使用CSS样式: <span style="color:orange; font-family:Arial; font-weight:bold;">橙色Arial粗体文本</span></p>`
            }
        }
    }
 */
    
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
        docksite.setParent(myCanvas, "panel_center")
        // textInput.anchors.fill: undefined
        // icon.iconUrl = "659.svg"; 
    }

    Flickable { 
        id: output         
        interactive: false  // 禁用内容区域的拖动功能
        // contentHeight: outputTextArea.paintedHeight
        property var lines: []
        property alias text: outputTextArea.text

        DrTextArea {
            id: outputTextArea
            anchors.fill: parent
            textFormat: TextEdit.RichText
            font {
                family: DrTheme.Primary.fontPrimaryFamily
                pixelSize: DrTheme.Primary.fontPrimarySize + 2
            }
        }
    }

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
    DrTextIcon.FileSearchOutlined.cpp`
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
        // statusBar_brief.text = msg
        // output.contentY = output.contentHeight - output.height
    }
}
