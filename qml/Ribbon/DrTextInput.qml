import QtQuick
import QtQuick.Layouts
import DrGraph

Rectangle {
    id: container
    objectName: '__DrTextInput__'
    color: DrTheme.Color.edit_bg  
    border.color: DrTheme.Color.edit_border
    border.width: 1
    radius: 4
    
    // 控制是否自动调整高度以适应字体大小
    property bool autoHeight: false
    
    // 当autoHeight为true时，自动调整高度以适应字体大小
    // 使用更精确的系数来确保高度与字体渲染正确匹配
    height: autoHeight ? control.font.pixelSize * 1.7 + border.width * 2 : undefined
    
    property alias text: control.text
    property alias fontColor: control.color
    property alias font: control.font
    property alias readOnly: control.readOnly
    property alias validator: control.validator
    property alias inputMask: control.inputMask
    property alias echoMode: control.echoMode
    property alias maximumLength: control.maximumLength
    property alias selectByMouse: control.selectByMouse
    property alias cursorPosition: control.cursorPosition
    property alias selectionStart: control.selectionStart
    property alias selectionEnd: control.selectionEnd
    
    // 暴露信号
    signal accepted
    
    TextInput {
        id: control
        // 简化布局，实现文本垂直居中
        anchors.fill: container.autoHeight ? undefined : parent
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.margins: container.autoHeight ? 4 : 0        
        // 对于autoHeight模式，移除顶部和底部锚点，使用centerIn
        anchors.top: container.autoHeight ? undefined : parent.top
        anchors.bottom: container.autoHeight ? undefined : parent.bottom
        
        // 设置垂直居中对齐
        verticalAlignment: TextInput.AlignVCenter
        
        // 当autoHeight为true时，确保文本垂直居中
        anchors.verticalCenter: container.autoHeight ? parent.verticalCenter : undefined
        renderType: DrTheme.textRenderType        
        color: DrTheme.Color.edit_text
        font {
            family: DrTheme.Font.base_family// Primary.fontPrimaryFamily
            pixelSize: DrTheme.Font.base_size // Primary.fontPrimarySize
        }
        
        onAccepted: container.accepted()
    }
}
