import QtQuick
import QtQuick.Layouts
import DrGraph

Rectangle {
    id: container
    objectName: '__DrTextInput__'
    border.color: DrTheme.Primary.colorBorder
    border.width: 1
    radius: 4
    anchors.left: parent.left
    anchors.top: parent.top
    color: 'lightblue'
    
    height: 36
    width: 400
    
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
        anchors.fill: parent
        renderType: DrTheme.textRenderType        
        color: 'black'
        font {
            family: DrTheme.Primary.fontPrimaryFamily
            pixelSize: DrTheme.Primary.fontPrimarySize
        }
        
        onAccepted: container.accepted()
    }
}
