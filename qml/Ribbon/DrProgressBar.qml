import QtQuick
import QtQuick.Layouts
import QtQuick.Controls
import QtQuick.Controls.Basic
import DrGraph

Rectangle {
    id: container
    property alias value: progressBar.value
    property alias min: progressBar.from
    property alias max: progressBar.to
    property alias indeterminate: progressBar.indeterminate
    property real barHeight: 8
    property color barColor: DrTheme.Color.progress_bar
    property color backgroundColor: DrTheme.Color.progress_bg
    property real radius: 4
    
    implicitWidth: 200
    implicitHeight: barHeight + 8
    color: "transparent"
    
    ProgressBar {
        id: progressBar
        anchors.fill: parent
        anchors.topMargin: 4
        anchors.leftMargin: 4
        anchors.rightMargin: 4
        anchors.bottomMargin: 4
        from: 0
        to: 1
        value: 0
        
        // 自定义进度条样式
        contentItem: Rectangle {
            implicitWidth: 200
            implicitHeight: progressBar.height
            radius: container.radius
            color: container.backgroundColor
            
            Rectangle {
                id: progress
                // 使用不确定模式的自定义动画值或正常的visualPosition
                width: progressBar.indeterminate ? 
                       (parent.width * 0.3) + (parent.width * 0.4 * indeterminateValue) : 
                       parent.width * progressBar.visualPosition
                height: parent.height
                radius: container.radius
                color: container.barColor
                anchors.top: parent.top
                anchors.bottom: parent.bottom
                anchors.left: progressBar.indeterminate ? parent.left : undefined
                x: progressBar.indeterminate ? parent.width * 0.3 * indeterminateValue : 0
            }
        }
    }
    
    // 不确定模式的动画属性
    property real indeterminateValue: 0
    
    // 为不确定模式添加动画
    SequentialAnimation {
        id: indeterminateAnimation
        running: progressBar.indeterminate
        loops: Animation.Infinite
        
        ParallelAnimation {
            NumberAnimation {
                target: container
                property: "indeterminateValue"
                from: 0
                to: 1
                duration: 1000
                easing.type: Easing.InOutQuad
            }
        }
        
        ParallelAnimation {
            NumberAnimation {
                target: container
                property: "indeterminateValue"
                from: 1
                to: 0
                duration: 1000
                easing.type: Easing.InOutQuad
            }
        }
    }
}
