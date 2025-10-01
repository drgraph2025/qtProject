import QtQuick
import QtQuick.Layouts
import DrGraph
import "../Ribbon/utils.js" as Utils

Rectangle { // RibbonToolbar
    id: toolBar
    color: DrTheme.Color.ribbon_toolbar_bg
    height: 105
    Layout.preferredWidth: rowLayoutInToolBar.width
    border.width: 2
    border.color: '#EEEEEE'
    objectName: '__RibbonToolbar__'

    property string text: 'Noname'
    property var items: []
    onItemsChanged: {
        while(toolBarRowLayout.children.length > 0) {
            toolBarRowLayout.children[0].destroy();
        }
        if (items.length === 0) 
            return;
        var columnLayout = Utils.createObject("ColumnLayout", toolBarRowLayout);
        var nextRowIndex = 0
        for (var i = 0; i < items.length; i++) {
            var buttonData = items[i];
            var lineNumber = 3
            if (buttonData.type === undefined || buttonData.type === 'DrButton') {
                buttonData.type = 'DrButton'
                if (buttonData.iconSize === undefined) {
                    buttonData.iconSize = 16
                    lineNumber = 1
                }
                if (buttonData.iconSize === 32)
                    buttonData.iconPosition = DrButton.Icon_Top
                if(buttonData.hasOwnProperty("beginGroup") && buttonData.beginGroup) {
                    lineNumber = 4 - nextRowIndex;
                    var bar = Utils.createObject("Rectangle", toolBarRowLayout);
                    bar.color = '#DDDDDD'                  
                    bar.width = 2
                    bar.height = 50
                    bar.Layout.alignment = Qt.AlignLeft | Qt.AlignVCenter
                    bar.Layout.leftMargin = 5
                    // bar.Layout.fillHeight = true
                    // bar.Layout.alignment = Qt.AlignLeft | Qt.AlignVCenter  
                }
            }
            nextRowIndex += lineNumber
            if (nextRowIndex > 3) {
                columnLayout = Utils.createObject("ColumnLayout", toolBarRowLayout);
                nextRowIndex = lineNumber            
            }
        
            try {
                var button = Utils.createObject(buttonData.type, columnLayout);
                if(button) {
                    delete buttonData.type
                    Utils.refreshObject(button, buttonData);
                }
            } catch (error) {
                Utils.logError("Failed to create QML object -> ", error.message, "\n\tQML String was:", qmlString)
            }
        }
    }

    RowLayout{  // 主体 + 右侧竖条分割线
        id: rowLayoutInToolBar
        ColumnLayout {
            RowLayout {
                Layout.topMargin: 10
                Layout.leftMargin: 10
                id: toolBarRowLayout
            }
            RowLayout { // 工具栏名称与右侧详情图标
                Rectangle { // 工具栏名称
                    Layout.fillWidth: true
                    height: 20
                    color: 'transparent'
                    Text {
                        id: toolBarName
                        text: toolBar.text
                        color: '#999999'
                        font.pointSize: 10
                        anchors.centerIn: parent
                    }
                    DrButton {
                        iconSrc: DrTextIcon.ExportOutlined
                        height: 6
                        width: 6
                        z: 1
                        anchors.right: parent.right
                        anchors.bottom: parent.bottom
                        colorIcon: toolBarName.color
                        anchors.rightMargin: 5
                        anchors.top: toolBarName.top
                        onClicked: {
                            Utils.logWarning(`配置工具条 ${toolBar.text}，逻辑待实现...`)
                        }
                    }
                }
            }
        }
        Rectangle { // 右侧竖条分割线
            Layout.leftMargin: 10
            height: 80
            y: 15
            width: 2            
            color: '#EEEEEE'
        }
    }
}
