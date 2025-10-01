pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts
import DrGraph

Rectangle { // RibbonTab
    width: tabText.width + 30
    height: parent.height
    property bool focused: (actived && ribbon !== null && ribbon.toolBarPanelVisible)
    border.width: focused ? 2 : 0
    border.color: '#EEEEEE'
    color: focused ? '#F5F6F7' : 'transparent'

    property var toolBars: []
    property alias text: tabText.text
    Text {
        id: tabText
        font.family: 'Segoe UI' // 'SimSun'
        font.pixelSize: 14
        color: actived ? DrTheme.Color.ribbon_tab_text_active : DrTheme.Color.ribbon_tab_text
        anchors.centerIn: parent
    }

    property bool actived: false
    onActivedChanged: {
        if (actived && mainWindow.ribbon !== null)
            mainWindow.ribbon.activedTab = this
    }

    MouseArea {
        anchors.fill: parent
        onClicked: {
            actived = true
        }
        onDoubleClicked: {
            if (mainWindow.ribbon !== null)
                mainWindow.ribbon.toolBarPanelVisible = !mainWindow.ribbon.toolBarPanelVisible
        }
    }
}
