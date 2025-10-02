import QtQuick
import QtQuick.Templates as T
import QtQuick.Layouts
import "./utils.js" as Utils

import DrGraph

T.Button {
    id: control
    enum IconPosition {
        Icon_Left = 0,
        Icon_Top = 1,
        Icon_Right = 2,
        Icon_Bottom = 3
    }
    property int tag: -1
    property string message: ''
    property string contentDescription: ""
    property bool beginGroup: false
    property int iconPosition: DrButton.Icon_Left
    property bool inMenu: false     // 在菜单项中 - 如果有子菜单，则三角标志在最右侧
    property var menus: [] // 子菜单项配置 - 有值时，表示有子菜单项，会出现三角标志

    property int iconSize: 16
    property int orientation: (iconPosition === DrButton.Icon_Left || iconPosition === DrButton.Icon_Right) ? Qt.Horizontal : Qt.Vertical
    property bool showTitle: true
    property bool showIcon: true
    property string iconSrc: ""
    property color colorIcon: colorText

    property bool animationEnabled: DrTheme.animationEnabled
    property bool effectEnabled: text !== "-"
    property int hoverCursorShape: Qt.PointingHandCursor
    property int radiusBg: DrTheme.HusButton.radiusBg
    property color colorText: {     // 文本颜色
        if (enabled) {
            return control.down ? DrTheme.HusButton.colorTextActive :
                                    control.hovered ? DrTheme.HusButton.colorTextHover :
                                                        'black'; // DrTheme.HusButton.colorText;
        } else {
            return DrTheme.HusButton.colorTextDisabled;
        }
    }
    property color colorBg: {   // 背景颜色
        if (enabled) {
            return control.down ? DrTheme.Color.button_down_bg : 
                    control.hovered ? DrTheme.Color.button_hover_bg : DrTheme.Color.button_text_bg;
        } else {
            return DrTheme.HusButton.colorBgDisabled;
        }
    }
    property color colorBorder: {   // 边框颜色
        if (enabled) {
            return control.down ? DrTheme.HusButton.colorBorderActive :
                                    control.hovered ? DrTheme.HusButton.colorBorderHover :
                                                    DrTheme.HusButton.colorBorder;
        } else {
            return DrTheme.HusButton.colorBorderDisabled;
        }
    }

    objectName: '__DrButton__'
    height: 18
    implicitWidth: implicitContentWidth + leftPadding + rightPadding
    implicitHeight: implicitContentHeight + topPadding + bottomPadding
    font {
        family: "Segoe UI" // "SimSun" // DrTheme.HusButton.fontFamily
        pixelSize: DrTheme.HusButton.fontSize // 在按钮中，字体大小与button大小无关 control.inMenu ? control.iconSize * 3 / 4:
    }
    background: Item {  // 背景
        Rectangle { // 背景动画效果 - 主要是在点击弹起时，显示一个动画效果
            id: __effect
            width: __bg.width
            height: __bg.height
            radius: __bg.radius
            anchors.centerIn: parent
            visible: control.effectEnabled
            color: 'transparent'
            border.width: 0
            border.color: control.enabled ? DrTheme.HusButton.colorBorderHover : 'transparent'
            opacity: 0.2

            ParallelAnimation {
                id: __animation
                onFinished: __effect.border.width = 0;
                NumberAnimation {
                    target: __effect; property: 'width'; from: __bg.width + 3; to: __bg.width + 8;
                    duration: DrTheme.Primary.durationFast
                    easing.type: Easing.OutQuart
                }
                NumberAnimation {
                    target: __effect; property: 'height'; from: __bg.height + 3; to: __bg.height + 8;
                    duration: DrTheme.Primary.durationFast
                    easing.type: Easing.OutQuart
                }
                NumberAnimation {
                    target: __effect; property: 'opacity'; from: 0.2; to: 0;
                    duration: DrTheme.Primary.durationSlow
                }
            }

            Connections {
                target: control
                function onReleased() {     // 点击弹起 - 触发动画 - 在点击事件前触发
                    if (control.animationEnabled && control.effectEnabled) {                        
                        __effect.border.width = 8;
                        __animation.restart();
                    }
                }
            }
        }
        Rectangle { // 背景
            id: __bg
            width: realWidth
            height: realHeight
            anchors.centerIn: parent
            radius: control.radiusBg
            color: control.colorBg
            border.width: 0
            border.color: control.enabled ? control.colorBorder : 'transparent'

            property real realWidth: parent.width
            property real realHeight: parent.height

            Behavior on color { enabled: control.animationEnabled; ColorAnimation { duration: DrTheme.Primary.durationMid } }
            Behavior on border.color { enabled: control.animationEnabled; ColorAnimation { duration: DrTheme.Primary.durationMid } }
        }
    }

    HoverHandler { // 鼠标悬停处理器，用于控制鼠标光标形状 - 鼠标悬停在控件上时，根据control.hoverCursorShape属性设置对应的光标形状
        cursorShape: control.hoverCursorShape
    }

    onClicked: {
        if (control.text === "-")       // 分隔条
            return;
        if (control.menus.length > 0) { // 子菜单
            var component = Qt.createComponent("RibbonPopup.qml");
            if (component.status === Component.Ready) {
                // Utils.logInfo(control.menus[0])
                var globalPos = control.mapToGlobal(control.inMenu ? control.width + 8 : 0, control.inMenu ? 0 : control.height);
                var popup = component.createObject(mainWindow, {
                    "x": globalPos.x - mainWindow.x,
                    "y": globalPos.y - mainWindow.y,
                    "menus": control.menus });
                if (popup) {
                    Utils.logInfo("Popup created");
                    popup.visible = true;
                } else {
                    Utils.logError("Popup creation failed");
                }
            } else
                Utils.logError("component.status", component.status, "error = ", component.errorString());
        }
    }

    Rectangle {
        visible: control.text === '-'
        width: parent.width
        anchors.verticalCenter: parent.verticalCenter
        height: 2
        color: '#AAAAAA'
    }

    Component { // 待动态载入的垂直布局
        id: __layout_vert
        ColumnLayout {
            anchors.horizontalCenter: parent.horizontalCenter
            spacing: 5
            
            DrIcon {    // src  
                visible: control.showIcon
                iconSize: control.iconSize
                src:  control.iconSrc
                colorIcon: control.colorIcon
                Layout.preferredWidth: iconSize
                Layout.preferredHeight: iconSize
                Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter

                Behavior on colorIcon { enabled: control.animationEnabled; ColorAnimation { duration: DrTheme.Primary.durationFast } }
            }
            InnerTextArrow { bindControl: control }
        }
    }
    Component { // 待动态载入的垂直布局
        id: __layout_vert_reverse
        ColumnLayout {
            anchors.horizontalCenter: parent.horizontalCenter            
            spacing: 5
            
            InnerTextArrow { bindControl: control }
            DrIcon {    // src
                visible: control.showIcon
                iconSize: control.iconSize
                src:  control.iconSrc
                colorIcon: control.colorIcon
                Layout.preferredWidth: iconSize
                Layout.preferredHeight: iconSize
                Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter

                Behavior on colorIcon { enabled: control.animationEnabled; ColorAnimation { duration: DrTheme.Primary.durationFast } }
            }
        }
    }
    Component {
        id: __layout_horz        
        RowLayout {
            anchors.verticalCenter: parent.verticalCenter
            spacing: 5

            DrIcon {    // src
                visible: control.showIcon
                iconSize: control.iconSize
                colorIcon: control.colorIcon
                src:  control.iconSrc
                Layout.preferredWidth: iconSize
                Layout.preferredHeight: iconSize
                Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter

                Behavior on colorIcon { enabled: control.animationEnabled; ColorAnimation { duration: DrTheme.Primary.durationFast } }
            }
            InnerTextArrow {  bindControl: control }
        }
    }
    Component {
        id: __layout_horz_reverse
        RowLayout {
            anchors.verticalCenter: parent.verticalCenter
            // Layout.alignment: Qt.AlignRight | Qt.AlignVCenter
            spacing: 5

            InnerTextArrow { bindControl: control }
            DrIcon {    // src
                visible: control.showIcon
                iconSize: control.iconSize
                colorIcon: control.colorIcon
                src:  control.iconSrc
                Layout.preferredWidth: iconSize
                Layout.preferredHeight: iconSize
                Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter

                Behavior on colorIcon { enabled: control.animationEnabled; ColorAnimation { duration: DrTheme.Primary.durationFast } }
            }
        }
    }

    property var __destItem: control.iconPosition === DrButton.Icon_Left ? __loader_horz.item :
                    control.iconPosition === DrButton.Icon_Right ? __loader_horz_reverse.item :
                    control.iconPosition === DrButton.Icon_Top ? __loader_vert.item :
                    control.iconPosition === DrButton.Icon_Bottom ? __loader_vert_reverse.item : null;
    contentItem: Item {
        id: __content
        visible: control.text !== '-'
        Binding {
            target: __content
            property: "implicitWidth"
            value: __destItem ? __destItem.implicitWidth : 0
            when: __destItem !== null
        }
        Binding {
            target: __content
            property: "implicitHeight"
            value: control.inMenu ? (__destItem ? __destItem.implicitHeight : 0) + 10 : (__destItem ? __destItem.implicitHeight : 0)                
            when: __destItem !== null
        }
        Loader {
            id: __loader_horz
            active: control.iconPosition === DrButton.Icon_Left // control.orientation === Qt.Horizontal
            sourceComponent: __layout_horz
        }
        Loader {
            id: __loader_horz_reverse
            active: control.iconPosition === DrButton.Icon_Right // control.orientation === Qt.Horizontal
            sourceComponent: __layout_horz_reverse
        }   
        Loader {
            id: __loader_vert
            active: control.iconPosition === DrButton.Icon_Top
            sourceComponent: __layout_vert
        }
        Loader {
            id: __loader_vert_reverse
            active: control.iconPosition === DrButton.Icon_Bottom
            sourceComponent: __layout_vert_reverse
        }
    }
}
