import QtQuick
import QtQuick.Layouts
import DrGraph
import "./utils.js" as Utils

Window {
    id: ribbonWindow  
    flags: Qt.FramelessWindowHint | Qt.Window// | Qt.WindowSystemMenuHint | Qt.WindowTitleHint | Qt.WindowCloseButtonHint | Qt.WindowMinMaxButtonsHint
    minimumWidth: 800
    minimumHeight: 600  

    property real contentHeight: height - ribbon.height
    property alias dockSite: __docksite
    property alias ribbon: __ribbon
    property alias content: __content
    property alias statusText: statusBar_brief.text
    property bool followThemeSwitch: true
    property bool initialized: false
    property bool isDesktopPlatform: Qt.platform.os === 'windows' ||
                                    Qt.platform.os === 'osx' ||
                                    Qt.platform.os === 'linux'

    visible: true
    objectName: '__RibbonWindow__'

    Rectangle { 
        id: __window_background
        anchors.fill: parent
        color: '#DDDDDD'
        // 用于缩放的4边框
        InnerBorder {
            destWindow: ribbonWindow
            visible: ribbonWindow.visibility !== Window.Maximized;
            side: Qt.AlignTop
        }
        InnerBorder {
            destWindow: ribbonWindow
            visible: ribbonWindow.visibility !== Window.Maximized;
            side: Qt.AlignBottom
        }
        InnerBorder {
            destWindow: ribbonWindow
            visible: ribbonWindow.visibility !== Window.Maximized;
            side: Qt.AlignLeft
        }
        InnerBorder {
            destWindow: ribbonWindow
            visible: ribbonWindow.visibility !== Window.Maximized;
            side: Qt.AlignRight
        }        

        Rectangle {
            id: __galleryBackground
            anchors.fill: __content   // 填充整个__content元素，该元素在后面定义
            color: '#f5f5f5'
            opacity: 1
        }
        Item {
            id: __content // __content元素填充窗口，为状态栏留出空间
            anchors.top: ribbonWindow.ribbon.bottom
            anchors.bottom: statusBar.top
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.leftMargin: 1
            anchors.rightMargin: 1

            DockSite {
                id: __docksite
            }
        }
        
        // 状态栏组件
        Rectangle {
            id: statusBar
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.bottom: parent.bottom
            height: 24
            color: DrTheme.Color.status_bg
            border.color: DrTheme.Color.status_border
            
            RowLayout {
                anchors.fill: parent
                spacing: 10
                
                // 左侧状态信息
                Text {
                    id: statusBar_brief
                    text: "就绪"
                    color: DrTheme.Color.edit_text
                    font.pixelSize: 12
                    padding: 5
                }
                
                // 右侧状态信息占位
                Item {
                    Layout.fillWidth: true
                }
                
                // 右侧显示主题信息
                Text {
                    id: statusBar_mode
                    text: DrTheme.isDark ? "深色模式" : "浅色模式"
                    color: DrTheme.Color.status_text
                    font.pixelSize: DrTheme.Font.status_text
                    padding: 5
                }
            }
        }
        Ribbon {
            id: __ribbon
            z: 65535
            width: parent.width
            anchors.top: parent.top
            anchors.topMargin: 1
            anchors.leftMargin: 1
            anchors.rightMargin: 1
            targetWindow: ribbonWindow
            logoIcon: 'qrc:/DrGraph/resources/images/DrGraph.ico'
            themeCallback: () => themeSwitchLoader.active = true;
            // topCallback: (checked) => HusApi.setWindowStaysOnTopHint(ribbonWindow, checked);
        }
    }    
    
    Loader {    // 创建一个Loader对象，用于加载主题切换组件
        id: themeSwitchLoader
        z: 65536    // 设置Loader的z属性为65536，即位于最顶层
        active: false
        anchors.fill: ribbonWindow.contentItem
        sourceComponent: ThemeSwitchItem { // QT中声明为QML_NAMED_ELEMENT,这样在QML中可用
            opacity: 1
            target: ribbonWindow.contentItem
            colorBg: '#0000FF'
            isDark: DrTheme.isDark
            onSwitchStarted: {
                __galleryBackground.color = DrTheme.isDark ? '#f5f5f5' : '#181818';
                themeSwitchLoader.changeDark();
            }
            onAnimationFinished: {
                ribbonWindow.color = DrTheme.Primary.colorBgBase;
                themeSwitchLoader.active = false;
            }
            Component.onCompleted: {
                colorBg = DrTheme.isDark ? '#f5f5f5' : '#181818';
                const distance = function(x1, y1, x2, y2) {
                    return Math.sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2));
                }
                const startX = __content.width - 170; // 以主题按钮中心为圆心（起点）
                const startY = 0;
                const radius = Math.max(distance(startX, startY, 0, 0), // 距离窗口矩形4个角点的最大距离
                                        distance(startX, startY, __content.width, 0),
                                        distance(startX, startY, 0, __content.height),
                                        distance(startX, startY, __content.width, __content.height));
                start(width, height, Qt.point(startX, startY), radius); // 启动动画 - start在ThemeSwitchItem(C++)中定义为Q_INVOKABLE void start(int width, int height, const QPoint &center, int radius);
            }
        }

        function changeDark() {
            DrTheme.darkMode = DrTheme.isDark ? DrTheme.Light : DrTheme.Dark;
        }

        Connections {
            target: DrTheme
            function onIsDarkChanged() {
                if (DrTheme.darkMode == DrTheme.System) {
                    ribbonWindow.setWindowMode(DrTheme.isDark);
                    galleryBackground.color = DrTheme.isDark ? '#181818' : '#f5f5f5';
                }
            }
        }
    }

    property var primaryTokens: []  // 在 Component.onCompleted 中由DrTheme.Primary更新
    property var componentTokens: new Object // 在 Component.onCompleted 中由/HuskarUI/theme/Index.json更新
    Component.onCompleted: {
        initialized = true;
        setWindowMode(DrTheme.isDark);
        if (followThemeSwitch)
            __connections.onIsDarkChanged();

        for (const token in DrTheme.Primary) {
            primaryTokens.push({ label: `@${token}` });
        }
    }

    function setMacSystemButtonsVisble(visible) {
        if (Qt.platform.os === 'osx') {
            windowAgent.setWindowAttribute('no-system-buttons', !visible);
        }
    }

    function setWindowMode(isDark) {
        if (isDesktopPlatform) {
            // if (ribbonWindow.initialized)
            //     return windowAgent.setWindowAttribute('dark-mode', isDark);
            return false;
        } else {
            return false;
        }
    }
    
    Connections {
        target: DrTheme
        enabled: Qt.platform.os === 'osx' /*! 需额外为 MACOSX 处理*/
        function onIsDarkChanged() {
            // if (ribbonWindow.specialEffect === HusWindow.Mac_BlurEffect)
            //     windowAgent.setWindowAttribute('blur-effect', DrTheme.isDark ? 'dark' : 'light');
        }
    }

    Connections {
        id: __connections
        target: DrTheme
        enabled: ribbonWindow.followThemeSwitch
        function onIsDarkChanged() {
            // if (ribbonWindow.specialEffect == HusWindow.None)
            ribbonWindow.color = DrTheme.Primary.colorBgBase;
            ribbonWindow.setWindowMode(DrTheme.isDark);
        }
    }

    property alias docksite: __docksite
    
    function onControlClicked(sender) {
        var tag = sender.tag || -1
        var message = sender.message || ''
        // var className = sender.toString().split('_QMLTYPE_')[0]
        // Utils.logWarning(`clickRequest: tag=${tag}, message=${message}, by [${sender}]' className=${className} objectName=${sender.objectName}`)
        DrApp.clickInQml(tag, message);
    }
}
