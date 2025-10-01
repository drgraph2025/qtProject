import QtQuick
import QtQuick.Layouts
import DrGraph

RowLayout {
    spacing: 5
    Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter
    property var bindControl: null

    DrText {   // 名称标题
        id: __horz_text
        visible: bindControl.showTitle
        text: bindControl.text
        font: bindControl.font
        lineHeight: DrTheme.HusButton.fontLineHeight
        color: bindControl.colorText
        elide: Text.ElideRight

        Behavior on color { enabled: bindControl.animationEnabled; ColorAnimation { duration: DrTheme.Primary.durationFast } }
    }
    Item {  // 弹性空间 - 将菜单小图标推到右端
        visible: bindControl.inMenu
        width: parent.parent.width - 10 - __horz_text.width
    }
    DrIcon {   // 菜单小图标 - 小倒三角 - 表示有子菜单
        visible: bindControl.menus.length > 0
        colorIcon: bindControl.colorIcon
        iconSize: 8
        width: iconSize
        height: iconSize
        src: DrTextIcon.CaretDownOutlined // 小倒三角图标

        Behavior on colorIcon { enabled: bindControl.animationEnabled; ColorAnimation { duration: DrTheme.Primary.durationFast } }
    }
}