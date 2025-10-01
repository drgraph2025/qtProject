// pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts
import DrGraph
import "../Ribbon/utils.js" as Utils

Rectangle { // Ribbon
    id: ribbon
    height: __ribbonRectangle.height
    color: 'transparent'

    property var targetWindow: null         // 窗口对象

    property url logoIcon: ''    // 窗口图标
    property alias logoIconWidth: __logoLoader.width  // 窗口图标宽度
    property alias logoIconHeight: __logoLoader.height // 窗口图标高度
    property alias logoIconVisible: __logoLoader.visible // 窗口图标可见性

    property string winTitle: targetWindow ? targetWindow.title : ''    // 窗口标题 - 可读写属性 - 带默认初始值    
    property font winTitleFont: Qt.font({
                                            family: DrTheme.Primary.fontPrimaryFamily,
                                            pixelSize: 14
                                        })
    property color winTitleColor: DrTheme.Primary.colorTextBase    // 绑定表达式特性、自动更新机制、响应式编程、除非被覆盖
                                                                    // 只要没有手动设置 winTitleColor 的值，它就会始终保持与 DrTheme.Primary.colorTextBase 同步变化
    property alias winTitleVisible: __winTitleLoader.visible // 属性别名机制，直接映射，无额外开销，双向同步

    property bool returnButtonVisible: false
    property bool themeButtonVisible: true
    property bool topButtonVisible: true
    property bool minimizeButtonVisible: Qt.platform.os !== 'osx'
    property bool maximizeButtonVisible: Qt.platform.os !== 'osx'
    property bool closeButtonVisible: Qt.platform.os !== 'osx'

    property var returnCallback: () => { }
    property var themeCallback: () => { DrTheme.darkMode = DrTheme.isDark ? DrTheme.Light : DrTheme.Dark; }
    property var minimizeCallback:
        () => { // 最小化窗口
            if (targetWindow) targetWindow.showMinimized();
        }
    property var maximizeCallback: () => { // 最大化窗口
            if (!targetWindow) return;

            if (targetWindow.visibility === Window.Maximized) targetWindow.showNormal(); // 已最大化 - 取消最大化
            else targetWindow.showMaximized(); // 未最大化 - 最大化
        }
    property var closeCallback: () => { if (targetWindow) targetWindow.close(); } // 关闭窗口
    property string contentDescription: targetWindow ? targetWindow.title : ''

    property Component logoIconDelegate: Image { // 窗口图标组件委托
        source: ribbon.logoIcon
        sourceSize.width: width
        sourceSize.height: height
        mipmap: true
    }
    property Component winTitleDelegate: Text { // 窗口标题组件委托
        text: targetWindow ? targetWindow.title : ''
        color: DrTheme.Color.window_title
        font: Qt.font({family: DrTheme.Primary.fontPrimaryFamily, pixelSize: 14 })
    }

    property Component winButtonsDelegate: RowLayout { // 窗口按钮组件委托
        spacing: 10
        DrButton {
            id: __themeButton
            visible: ribbon.themeButtonVisible
            iconSrc: DrTheme.isDark ? DrTextIcon.MoonOutlined : DrTextIcon.SunOutlined
            iconSize: 16
            colorIcon: DrTheme.Color.window_system_button
            contentDescription: qsTr('明暗主题切换')
            onClicked: ribbon.themeCallback();
        }

        DrButton {
            id: __minimizeButton
            visible: ribbon.minimizeButtonVisible
            iconSrc: DrTextIcon.LineOutlined
            iconSize: 14
            colorIcon: DrTheme.Color.window_system_button
            contentDescription: qsTr('最小化')
            onClicked: ribbon.minimizeCallback();
        }

        DrButton {
            id: __maximizeButton
            visible: ribbon.maximizeButtonVisible
            iconSrc: targetWindow ? (targetWindow.visibility === Window.Maximized ?
                                            DrTextIcon.SwitcherOutlined : DrTextIcon.BorderOutlined) : 0
            iconSize: 14
            colorIcon: DrTheme.Color.window_system_button
            contentDescription: qsTr('最大化')
            onClicked: ribbon.maximizeCallback();
        }

        DrButton {
            id: __closeButton
            visible: ribbon.closeButtonVisible
            iconSrc: DrTextIcon.CloseOutlined
            iconSize: 14
            colorIcon: DrTheme.Color.window_system_button
            // isError: true
            contentDescription: qsTr('关闭')
            onClicked: ribbon.closeCallback();
        }
    }

    objectName: '__Ribbon__'

    property var toolBars: []
    property bool toolBarPanelVisible: true // Ribbon中工具栏面板可见性
    onToolBarPanelVisibleChanged: {
        if (toolBarPanelVisible) {            
            if (targetWindow) {
                if(targetWindow.windowState === Window.Maximized) {
                    targetWindow.showNormal();
                    // 恢复最大化状态
                    Qt.callLater(function() {
                        targetWindow.showMaximized()
                    })
                }
                else {
                    targetWindow.width += 1
                    targetWindow.width -= 1
                    Qt.callLater(function() {
                        targetWindow.requestUpdate()
                    })
                }
            }
        }
    }

    property var tabs: []

    property var activedTab: null
    property var __lastActiveTab: null
    onActivedTabChanged: {
        if(__lastActiveTab)
            __lastActiveTab.actived = false
        if (activedTab) {
            tabSelectBar.x = activedTab.x
            tabSelectBar.width = activedTab.width
            Utils.log('change tab and select toolbars:', activedTab.toolBars)
        }
        __lastActiveTab = activedTab
    }

    Rectangle { // Ribbon界面对象
        id: __ribbonRectangle
        radius: 5    
        color: DrTheme.Color.ribbon_bg
        anchors.top: parent.top
        anchors.left: parent.left
        anchors.right: parent.right
        height: toolBarPanelVisible ? 153 : 53

        Rectangle { // tab选择横条
            id: tabSelectBar
            z: 100
            height: 4
            width: 20
            y: 45
            color: DrTheme.Color.ribbon_tab_bar
            x: 10
        }

        Column { // 界面列布局 - 标题栏(Logo、快捷按钮组、标题、系统按钮组)、菜单栏、工具条栏
            anchors.fill: parent

            RowLayout { // __ribbonTitleBar - 标题栏 - LOGO图标 快捷按钮组 标题 系统按钮组
                id: __ribbonTitleBar
                height: 24
                anchors.left: parent.left
                anchors.leftMargin: 5
                anchors.right: parent.right
                Loader { // LOGO图标
                    id: __logoLoader
                    width: 22
                    height: 22
                    sourceComponent: logoIconDelegate
                }
                Item {  // 弹性空间 - 将title推到中间
                    Layout.fillWidth: true
                }
                Loader { // title标题
                    id: __winTitleLoader
                    sourceComponent: winTitleDelegate
                }
                Item { // 弹性空间 - 将 系统按钮组 推到右侧
                    Layout.fillWidth: true
                }
                Loader { // 系统按钮组
                    id: __systemButtonsLoader
                    sourceComponent: winButtonsDelegate
                }
                // 以下在运行时会报警告：
                // QML MouseArea: Detected anchors on an item that is managed by a layout. This is undefined behavior; use Layout.alignment instead.
                // TODO: 但好象也可以正常工作，后续再完善
                MouseArea { 
                    id: titleMouseArea
                    Binding {
                        target: titleMouseArea
                        property: "anchors.left"
                        value: __logoLoader.right
                        when: __logoLoader.status === Loader.Ready
                    }
                    
                    Binding {
                        target: titleMouseArea
                        property: "anchors.right"
                        value: __systemButtonsLoader.left
                        when: __systemButtonsLoader.status === Loader.Ready
                    }

                    anchors.top: parent.top
                    anchors.bottom: parent.bottom                    
                    onDoubleClicked: {
                        ribbon.maximizeCallback();
                    }
                    onPressed: { // 开始系统拖动窗口操作
                        if (ribbon.targetWindow && ribbon.targetWindow.visibility !== Window.Maximized) {
                            ribbon.targetWindow.startSystemMove();
                        }
                    }
                }
            }

            RowLayout { // Ribbon的菜单栏 - Tab栏
                anchors.left: parent.left
                anchors.topMargin: 5
                height: 24
                Rectangle { // FILE - BackstageView
                    width: fileTextItem.width + 40
                    Layout.fillHeight: true
                    color: DrTheme.Color.ribbon_file_bg
                    Text {
                        id: fileTextItem
                        text: qsTr('文件')
                        font.pixelSize: 14
                        color: 'white'
                        anchors.centerIn: parent
                    }
                }
                Repeater {
                    model: ribbon.tabs
                    RibbonTab {
                        text: modelData.text
                        objectName: modelData.name
                        toolBars: modelData.toolBars
                        Component.onCompleted: {
                            Qt.callLater(() => actived = (index === 0))                            
                        }
                    }
                }
            }

            Rectangle { 
                anchors.left: parent.left
                anchors.topMargin: 5
                visible: toolBarPanelVisible
                anchors.right: parent.right
                implicitHeight: ribbonToolBar.height
                color: DrTheme.Color.ribbon_toolbar_bg
                RowLayout { // Ribbon的工具栏区域
                    id: ribbonToolBar
                    spacing: 5
                    Repeater { 
                        model: ribbon.toolBars
                        RibbonToolbar {
                            visible: ribbon.activedTab && (ribbon.activedTab.toolBars !== undefined) && ribbon.activedTab.toolBars.indexOf(modelData.name) >= 0
                            Layout.alignment: Qt.AlignLeft | Qt.AlignVCenter      
                            objectName: modelData.name
                            text: modelData.text
                            items: modelData.items
                        }
                    }
                }
            }
        } 
    }

    // 设置无障碍访问属性 - 使界面对于辅助技术(如屏幕阅读器)更加友好
    Accessible.role: Accessible.TitleBar     // 定义此组件在无障碍访问中的角色为"标题栏"
    Accessible.name: ribbon.contentDescription   // 设置无障碍访问的名称，使用内容描述属性
    Accessible.description: ribbon.contentDescription   // 设置无障碍访问的详细描述，同样使用内容描述属性
}

