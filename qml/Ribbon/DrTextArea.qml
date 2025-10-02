import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import DrGraph

Rectangle {
    id: container
    objectName: '__DrTextArea__'
    color: DrTheme.Color.edit_bg  
    border.color: DrTheme.Color.edit_border
    border.width: 1
    radius: 4

    implicitHeight: 100
    property real savedScrollPosition: 0
    
    property alias text: control.text
    property alias textFormat: control.textFormat
    property alias fontColor: control.color
    property alias font: control.font
    property alias readOnly: control.readOnly
    property alias selectByMouse: control.selectByMouse
    property alias cursorPosition: control.cursorPosition
    property alias selectionStart: control.selectionStart
    property alias selectionEnd: control.selectionEnd
    property alias placeholderText: control.placeholderText
    property alias placeholderTextColor: control.placeholderTextColor
    property alias wrapMode: control.wrapMode
    property alias verticalAlignment: control.verticalAlignment     

    Flickable {
        id: flickable
        anchors.fill: parent
        anchors.margins: container.border.width
        contentHeight: Math.max(control.paintedHeight, flickable.height)
        contentWidth: control.contentWidth
        flickableDirection: Flickable.VerticalFlick // 仅允许垂直滚动
        boundsBehavior: Flickable.StopAtBounds  // 禁用回弹效果，保持滚动稳定
        clip: true  // 启用裁剪确保内容不溢出
                
        onContentYChanged: {    // 保存滚动位置
            savedScrollPosition = contentY
        }

        TextArea {
            id: control
            // 设置宽度为flickable的可用宽度
            width: flickable.width
            // 不设置高度，让内容自然流动
            objectName: '__DrTextAreaInner__'
            renderType: DrTheme.textRenderType        
            color: DrTheme.Color.edit_text        
            font {
                family: DrTheme.Font.base_family // .fontPrimaryFamily
                pixelSize: DrTheme.Font.base_size // .fontPrimarySize
            }
            wrapMode: Text.WordWrap
            // 确保文本始终从顶部开始显示
            verticalAlignment: TextEdit.AlignTop                    
        }
        
        ScrollBar.vertical: DrScrollBar {
        }
    }
}
