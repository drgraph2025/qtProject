import QtQuick
import QtQuick.Layouts
// import HuskarUI.Basic
import QtQuick.Controls
import DrGraph
import "../Ribbon/utils.js" as Utils

Item {
    id: control
    objectName: '__DockPanel__'
    clip: true

    enum TabPosition    // 枚举 - Tab 位置
    {
        Position_Top = 0,   // 顶部
        Position_Bottom = 1,// 底部
        Position_Left = 2,  // 左侧
        Position_Right = 3  // 右侧
    }

    enum TabType    // 枚举 - Tab 类型
    {
        Type_Default = 0,   // 默认
        Type_Card = 1,      // 卡片
        Type_CardEditable = 2   // 卡片可编辑
    }

    enum TabSize    // 枚举 - Tab 大小
    {
        Size_Auto = 0,  // 自适应
        Size_Fixed = 1  // 固定
    }

    property bool animationEnabled: DrTheme.animationEnabled
    property alias currentIndex: __tabView.currentIndex
    property int tabType: DrTabView.Type_Default
    property int tabSize: DrTabView.Size_Auto
    property int tabPosition: DrTabView.Position_Bottom
    property bool tabCentered: false
    property bool tabCardMovable: true
    property bool showTabs: true    // 控制Tab栏的显示与隐藏
    property int defaultTabWidth: 80
    property int defaultTabHeight: DrTheme.HusTabView.fontSize + 16
    property int defaultTabSpacing: 2
    property int defaultTabBgRadius: DrTheme.HusTabView.radiusTabBg
    property int defaultHighlightWidth: __private.isHorizontal ? 30 : 20

    property Component contentDelegate: Rectangle { 
        objectName: model.name
        anchors.fill: parent 
    }
    property Component highlightDelegate: Item {
        Loader {
            id: __highlight
            width: __private.isHorizontal ? defaultHighlightWidth : 2
            height: __private.isHorizontal ? 2 : defaultHighlightWidth
            anchors {
                bottom: control.tabPosition == DrTabView.Position_Top ? parent.bottom : undefined
                right: control.tabPosition == DrTabView.Position_Left ? parent.right : undefined
            }
            state: __content.state
            states: [
                State {
                    name: 'top'
                    AnchorChanges {
                        target: __highlight
                        anchors.top: undefined
                        anchors.bottom: parent.bottom
                        anchors.left: undefined
                        anchors.right: undefined
                        anchors.horizontalCenter: parent.horizontalCenter
                        anchors.verticalCenter: undefined
                    }
                },
                State {
                    name: 'bottom'
                    AnchorChanges {
                        target: __highlight
                        anchors.top: parent.top
                        anchors.bottom: undefined
                        anchors.left: undefined
                        anchors.right: undefined
                        anchors.horizontalCenter: parent.horizontalCenter
                        anchors.verticalCenter: undefined
                    }
                },
                State {
                    name: 'left'
                    AnchorChanges {
                        target: __highlight
                        anchors.top: undefined
                        anchors.bottom: undefined
                        anchors.left: undefined
                        anchors.right: parent.right
                        anchors.horizontalCenter: undefined
                        anchors.verticalCenter: parent.verticalCenter
                    }
                },
                State {
                    name: 'right'
                    AnchorChanges {
                        target: __highlight
                        anchors.top: undefined
                        anchors.bottom: undefined
                        anchors.left: parent.left
                        anchors.right: undefined
                        anchors.horizontalCenter: undefined
                        anchors.verticalCenter: parent.verticalCenter
                    }
                }
            ]
            active: control.tabType === DrTabView.Type_Default
            sourceComponent: Rectangle {
                color: DrTheme.isDark ? DrTheme.HusTabView.colorHightlightDark : DrTheme.HusTabView.colorHightlight
            }
        }
    }

    property var initModel: []
    onInitModelChanged: {
        clear();
        for (const object of initModel) {
            append(object);
        }
    }

    function flick(xVelocity: real, yVelocity: real) {
        __tabView.flick(xVelocity, yVelocity);
    }

    function positionViewAtBeginning() {
        __tabView.positionViewAtBeginning();
    }

    function positionViewAtIndex(index, mode) {
        __tabView.positionViewAtIndex(index, mode);
    }

    function positionViewAtEnd() {
        __tabView.positionViewAtEnd();
    }

    property alias count: __tabModel.count
    function get(index) {
        return __tabModel.get(index);
    }

    function set(index, object) {
        //默认为true
        if (object.editable === undefined)
            object.editable = true;
        __tabModel.set(index, object);
    }

    function setProperty(index, propertyName, value) {
        __tabModel.setProperty(index, propertyName, value);
    }

    function move(from, to, count = 1) {
        __tabModel.move(from, to, count);
    }

    function insert(index, object) {
        //默认为true
        if (object.editable === undefined)
            object.editable = true;
        __tabModel.insert(index, object);
    }

    function append(object) {
        //默认为true
        if (object.editable === undefined)
            object.editable = true;
        __tabModel.append(object);
    }

    function remove(index, count = 1) {
        __tabModel.remove(index, count);
    }

    function clear() {
        __tabModel.clear();
    }

    property Component tabDelegate: tabType == DrTabView.Type_Default ? __defaultTabDelegate : __cardTabDelegate
    Component {  // __defaultTabDelegate
        id: __defaultTabDelegate

        DrButton {
            id: __tabItem_button
            width: (!__private.isHorizontal && control.tabSize == DrTabView.Size_Auto) ? Math.max(__private.tabMaxWidth, tabWidth) : tabWidth
            height: tabHeight
            leftPadding: 5
            rightPadding: 5
            iconSize: tabIconSize
            iconSrc: tabIcon
            text: tabTitle
            animationEnabled: control.animationEnabled
            effectEnabled: false
            colorBg: 'transparent'
            colorBorder: 'transparent'
            colorText: {
                if (isCurrent) {
                    return DrTheme.isDark ? DrTheme.HusTabView.colorHightlightDark : DrTheme.HusTabView.colorHightlight;
                } else {
                    return down ? DrTheme.HusTabView.colorTabActive :
                                hovered ? DrTheme.HusTabView.colorTabHover :
                                            DrTheme.HusTabView.colorTab;
                }
            }
            font {
                family: DrTheme.HusTabView.fontFamily
                pixelSize: DrTheme.HusTabView.fontSize
            }
            contentItem: Item {
                implicitWidth: control.tabSize == DrTabView.Size_Auto ? (__text.width + calcIconWidth) : __tabItem_button.tabFixedWidth
                implicitHeight: Math.max(__icon.implicitHeight, __text.implicitHeight)

                property int calcIconWidth: iconSrc == "" ? 0 : (__icon.implicitWidth + __tabItem_button.tabIconSpacing)

                DrIcon { // src
                    id: __icon
                    width: iconSrc == "" ? 0 : implicitWidth
                    anchors.left: parent.left
                    anchors.verticalCenter: parent.verticalCenter
                    colorIcon: __tabItem_button.colorIcon
                    iconSize: __tabItem_button.iconSize
                    src: __tabItem_button.iconSrc
                    // verticalAlignment: Text.AlignVCenter

                    Behavior on colorIcon { enabled: control.animationEnabled; ColorAnimation { duration: DrTheme.Primary.durationFast } }
                }

                Text {
                    id: __text
                    width: control.tabSize == DrTabView.Size_Auto ? implicitWidth :
                                                                    Math.max(0, __tabItem_button.tabFixedWidth - 5 - parent.calcIconWidth)
                    anchors.left: __icon.right
                    anchors.leftMargin: __icon.src == "" ? 0 : __tabItem_button.tabIconSpacing
                    anchors.verticalCenter: parent.verticalCenter
                    text: __tabItem_button.text
                    font: __tabItem_button.font
                    color: __tabItem_button.colorText
                    elide: Text.ElideRight

                    Behavior on color { enabled: control.animationEnabled; ColorAnimation { duration: DrTheme.Primary.durationFast } }
                }
            }
            onTabWidthChanged: {
                if (index == 0)
                    __private.tabMaxWidth = 0;
                __private.tabMaxWidth = Math.max(__private.tabMaxWidth, __tabItem_button.tabWidth);
            }
            onClicked: __tabView.currentIndex = index;

            required property int index
            required property var model
            property alias modelData: __tabItem_button.model
            property bool isCurrent: __tabView.currentIndex === index
            property string tabKey: modelData.key || ''
            property int tabIcon: modelData.icon || 0
            property int tabIconSize: modelData.iconSize || DrTheme.HusTabView.fontSize
            property int tabIconSpacing: modelData.iconSpacing || 5
            property string tabTitle: modelData.title || ''
            property int tabFixedWidth: modelData.tabWidth || defaultTabWidth
            property int tabWidth: control.tabSize == DrTabView.Size_Auto ? (implicitContentWidth + leftPadding + rightPadding) :
                                                                            implicitContentWidth
            property int tabHeight: modelData.tabHeight || defaultTabHeight
        }
    }

    Component { // __cardTabDelegate
        id: __cardTabDelegate

        Item {
            id: __tabContainer
            width: __tabItem_card.width
            height: __tabItem_card.height

            required property int index
            required property var model
            property alias modelData: __tabContainer.model
            property alias tabItem: __tabItem_card
            property bool isCurrent: __tabView.currentIndex === index
            property string tabKey: modelData.key || ''
            property int tabIcon: modelData.icon || 0
            property int tabIconSize: modelData.iconSize || DrTheme.HusTabView.fontSize
            property int tabIconSpacing: modelData.iconSpacing || 5
            property string tabTitle: modelData.title || ''
            property int tabFixedWidth: modelData.tabWidth || defaultTabWidth
            property int tabWidth: __tabItem_card.calcWidth
            property int tabHeight: modelData.tabHeight || defaultTabHeight

            property bool tabEditable: modelData.editable && control.tabType == DrTabView.Type_CardEditable

            onTabWidthChanged: {
                if (__private.needResetTabMaxWidth) {
                    __private.needResetTabMaxWidth = false;
                    __private.tabMaxWidth = 0;
                }
                __private.tabMaxWidth = Math.max(__private.tabMaxWidth, __tabItem_card.calcWidth);
            }

            DrRectangle {
                id: __tabItem_card
                width: (!__private.isHorizontal && control.tabSize == DrTabView.Size_Auto) ? Math.max(__private.tabMaxWidth, tabWidth) : tabWidth
                height: tabHeight
                z: __dragHandler.drag.active ? 1 : 0
                color: {
                    if (DrTheme.isDark)
                        return isCurrent ? DrTheme.HusTabView.colorTabCardBgCheckedDark : DrTheme.HusTabView.colorTabCardBgDark;
                    else
                        return isCurrent ? DrTheme.HusTabView.colorTabCardBgChecked : DrTheme.HusTabView.colorTabCardBg;
                }
                border.color: DrTheme.HusTabView.colorTabCardBorder
                topLeftRadius: control.tabPosition == DrTabView.Position_Top || control.tabPosition == DrTabView.Position_Left ? defaultTabBgRadius : 0
                topRightRadius: control.tabPosition == DrTabView.Position_Top || control.tabPosition == DrTabView.Position_Right ? defaultTabBgRadius : 0
                bottomLeftRadius: control.tabPosition == DrTabView.Position_Bottom || control.tabPosition == DrTabView.Position_Left ? defaultTabBgRadius : 0
                bottomRightRadius: control.tabPosition == DrTabView.Position_Bottom || control.tabPosition == DrTabView.Position_Right ? defaultTabBgRadius : 0

                property int calcIconWidth: __icon.src == "" ? 0 : (__icon.implicitWidth + __tabContainer.tabIconSpacing)
                property int calcCloseWidth: __close.visible ? (__close.implicitWidth + 5) : 0
                property real calcWidth: control.tabSize == DrTabView.Size_Auto ? (__text.width + calcIconWidth + calcCloseWidth + 10)
                                                                                : __tabContainer.tabFixedWidth
                property real calcHeight: Math.max(__icon.implicitHeight, __text.implicitHeight, __close.height)
                property color colorText: {
                    if (isCurrent) {
                        return DrTheme.isDark ? DrTheme.HusTabView.colorHightlightDark : DrTheme.HusTabView.colorHightlight;
                    } else {
                        return down ? DrTheme.HusTabView.colorTabActive :
                                    hovered ? DrTheme.HusTabView.colorTabHover :
                                                DrTheme.HusTabView.colorTab;
                    }
                }
                property bool down: false
                property bool hovered: false

                Behavior on color { enabled: control.animationEnabled; ColorAnimation { duration: DrTheme.Primary.durationMid } }

                MouseArea {
                    id: __dragHandler
                    anchors.fill: parent
                    hoverEnabled: true
                    drag.target: control.tabCardMovable ? __tabItem_card : null
                    drag.axis: __private.isHorizontal ? Drag.XAxis : Drag.YAxis
                    onEntered: __tabItem_card.hovered = true;
                    onExited: __tabItem_card.hovered = false;
                    onClicked: __tabView.currentIndex = index;
                    onPressed:
                        (mouse) => {
                            __tabView.currentIndex = index;
                            __tabItem_card.down = true;

                            if (control.tabCardMovable) {
                                const pos = __tabView.mapFromItem(__tabContainer, 0, 0);
                                __tabItem_card.parent = __tabView;
                                __tabItem_card.x = pos.x;
                                __tabItem_card.y = pos.y;
                            }
                        }
                    onPositionChanged: move();
                    onReleased: {
                        __keepMovingTimer.stop();
                        __tabItem_card.down = false;
                        __tabItem_card.parent = __tabContainer;
                        __tabItem_card.x = __tabItem_card.y = 0;
                        __tabView.forceLayout();
                    }

                    function move() {
                        if (pressed && control.tabCardMovable) {
                            if (!__keepMovingTimer.running)
                                __keepMovingTimer.restart();
                            const pos = __tabView.mapFromItem(__tabItem_card, width * 0.5, height * 0.5);
                            const item = __tabView.itemAt(pos.x + __tabView.contentX + 1, pos.y + __tabView.contentY + 1);
                            if (item) {
                                if (item.index !== __tabContainer.index) {
                                    __tabModel.move(item.index, __tabContainer.index, 1);
                                }
                            }
                        }
                    }

                    Timer {
                        id: __keepMovingTimer
                        repeat: true
                        interval: 100
                        onTriggered: __dragHandler.move();
                    }
                }

                DrIcon {
                    id: __icon
                    anchors.left: parent.left
                    anchors.leftMargin: 5
                    anchors.verticalCenter: parent.verticalCenter
                    colorIcon: __tabItem_card.colorText
                    iconSize: tabIconSize
                    src: tabIcon

                    Behavior on colorIcon { enabled: control.animationEnabled; ColorAnimation { duration: DrTheme.Primary.durationFast } }
                }

                Text {
                    id: __text
                    width: control.tabSize == DrTabView.Size_Auto ? implicitWidth :
                                                                    Math.max(0, __tabContainer.tabFixedWidth - 5 - __tabItem_card.calcIconWidth - __tabItem_card.calcCloseWidth)
                    anchors.left: __icon.right
                    anchors.leftMargin: __icon.src == "" ? 0 : __tabContainer.tabIconSpacing
                    anchors.verticalCenter: parent.verticalCenter
                    text: tabTitle
                    font {
                        family: DrTheme.HusTabView.fontFamily
                        pixelSize: DrTheme.HusTabView.fontSize
                    }
                    color: __tabItem_card.colorText
                    elide: Text.ElideRight

                    Behavior on color { enabled: control.animationEnabled; ColorAnimation { duration: DrTheme.Primary.durationFast } }
                }

                DrButton {
                    id: __close
                    visible: __tabContainer.tabEditable
                    enabled: visible
                    implicitWidth: visible ? (implicitContentWidth + leftPadding + rightPadding) : 0
                    topPadding: 0
                    bottomPadding: 0
                    leftPadding: 2
                    rightPadding: 2
                    anchors.right: parent.right
                    anchors.rightMargin: 5
                    anchors.verticalCenter: parent.verticalCenter
                    animationEnabled: control.animationEnabled
                    iconSize: tabIconSize
                    iconSrc: DrTextIcon.CloseOutlined
                    colorIcon: hovered ? DrTheme.HusTabView.colorTabCloseHover : DrTheme.HusTabView.colorTabClose
                    onClicked: {
                        control.remove(index);
                    }

                    HoverHandler {
                        cursorShape: Qt.PointingHandCursor
                    }
                }
            }
        }
    }

    Connections {   // 监听 control 属性变化 - tabType, tabSize
        target: control
        function onTabTypeChanged() {   // tabType属性变化
            __private.needResetTabMaxWidth = true;
        }
        function onTabSizeChanged() {   // tabSize属性变化
            __private.needResetTabMaxWidth = true;
        }
    }

    QtObject { // __private私有属性
        id: __private
        property bool isHorizontal: control.tabPosition == DrTabView.Position_Top || control.tabPosition == DrTabView.Position_Bottom
        property int tabMaxWidth: 0
        property bool needResetTabMaxWidth: false
    }

    MouseArea {
        anchors.fill: __tabView
        onWheel: (wheel) => {
            if (__private.isHorizontal) // 水平滚动
                __tabView.flick(wheel.angleDelta.y * 6.5, 0);
            else    // 垂直滚动
                __tabView.flick(0, wheel.angleDelta.y * 6.5);  // flick() 方法用于实现带有惯性的滚动效
        }
    }

    ListView {
        id: __tabView
        visible: showTabs
        width: {    // 宽度计算逻辑
            if (__private.isHorizontal) {
                const maxWidth = control.width - (__addButtonLoader.width + 5) * (control.tabCentered ? 2 : 1);
                return (control.tabCentered ? Math.min(contentWidth, maxWidth) : maxWidth);
            } else {
                return __private.tabMaxWidth;
            }
        }
        height: {   // 高度计算逻辑
            if (__private.isHorizontal) {
                return defaultTabHeight;
            } else {
                const maxHeight = control.height - (__addButtonLoader.height + 5) * (control.tabCentered ? 2 : 1);
                return (control.tabCentered ? Math.min(contentHeight, maxHeight) : maxHeight)
            }
        }
        clip: true
        onContentWidthChanged: if (__private.isHorizontal) cacheBuffer = contentWidth;
        onContentHeightChanged: if (!__private.isHorizontal) cacheBuffer = contentHeight;
        spacing: defaultTabSpacing
        move: Transition { // 在标签页移动时创建平滑的过渡效果
            NumberAnimation { properties: 'x,y'; duration: control.animationEnabled ? DrTheme.Primary.durationMid : 0 }
        }
        model: ListModel { id: __tabModel }
        delegate: tabDelegate
        highlight: highlightDelegate
        highlightMoveDuration: control.animationEnabled ? DrTheme.Primary.durationMid : 0
        orientation: __private.isHorizontal ? Qt.Horizontal : Qt.Vertical
        boundsBehavior: Flickable.StopAtBounds
        state: control.tabCentered ? (__content.state + 'Center') : __content.state
        states: [   // 标签页的显示状态
            State {
                name: 'top' // 顶部 - 标签页位置 - 顶端靠左
                AnchorChanges {
                    target: __tabView
                    anchors.top: control.top
                    anchors.bottom: undefined
                    anchors.left: control.left
                    anchors.right: undefined
                    anchors.horizontalCenter: undefined
                    anchors.verticalCenter: undefined
                }
            },
            State {
                name: 'topCenter'   // 上中 - 标签页位置 - 顶端居中
                AnchorChanges {
                    target: __tabView
                    anchors.top: control.top
                    anchors.bottom: undefined
                    anchors.left: undefined
                    anchors.right: undefined
                    anchors.horizontalCenter: control.horizontalCenter
                    anchors.verticalCenter: undefined
                }
            },
            State {
                name: 'bottom'  // 底部 - 标签页位置 - 底端靠左
                AnchorChanges {
                    target: __tabView
                    anchors.top: undefined
                    anchors.bottom: control.bottom
                    anchors.left: control.left
                    anchors.right: undefined
                    anchors.horizontalCenter: undefined
                    anchors.verticalCenter: undefined
                }
            },
            State {
                name: 'bottomCenter'    // 底中 - 标签页位置 - 底端居中
                AnchorChanges {
                    target: __tabView
                    anchors.top: undefined
                    anchors.bottom: control.bottom
                    anchors.left: undefined
                    anchors.right: undefined
                    anchors.horizontalCenter: control.horizontalCenter
                    anchors.verticalCenter: undefined
                }
            },
            State {
                name: 'left'    // 左侧 - 标签页位置 - 左侧靠上
                AnchorChanges {
                    target: __tabView
                    anchors.top: control.top
                    anchors.bottom: undefined
                    anchors.left: control.left
                    anchors.right: undefined
                    anchors.horizontalCenter: undefined
                    anchors.verticalCenter: undefined
                }
            },
            State {
                name: 'leftCenter'  // 左中 - 标签页位置 - 左侧垂直居中
                AnchorChanges {
                    target: __tabView
                    anchors.top: undefined
                    anchors.bottom: undefined
                    anchors.left: control.left
                    anchors.right: undefined
                    anchors.horizontalCenter: undefined
                    anchors.verticalCenter: control.verticalCenter
                }
            },
            State {
                name: 'right'   // 右侧 - 标签页位置 - 右侧靠上
                AnchorChanges {
                    target: __tabView
                    anchors.top: control.top
                    anchors.bottom: undefined
                    anchors.left: undefined
                    anchors.right: control.right
                    anchors.horizontalCenter: undefined
                    anchors.verticalCenter: undefined
                }
            },
            State {
                name: 'rightCenter' // 右中 - 标签页位置 - 右侧垂直居中
                AnchorChanges {
                    target: __tabView
                    anchors.top: undefined
                    anchors.bottom: undefined
                    anchors.left: undefined
                    anchors.right: control.right
                    anchors.horizontalCenter: undefined
                    anchors.verticalCenter: control.verticalCenter
                }
            }
        ]
    }

    property bool showAddButton: true
    DrButton { // Tab栏右侧的添加按钮
        id: __addButton
        visible: showAddButton
        iconSize: DrTheme.HusTabView.fontSize
        iconSrc: DrTextIcon.PlusOutlined
        colorIcon: DrTheme.HusTabView.colorTabCloseHover
        background: Rectangle {
            radius: DrTheme.HusTabView.radiusButton
            color: __addButton.colorBg
        }
        onClicked: () => {
            append({ title: `New Tab ${__tabView.count + 1}` });
            positionViewAtEnd();
        }
    }    
    Loader {    // __addButtonLoader
        id: __addButtonLoader
        x: {
            switch (tabPosition) {
            case DrTabView.Position_Left:
                return Math.max(0, __tabView.width - width);
            case DrTabView.Position_Right:
                return Math.max(0, __tabView.x);
            case DrTabView.Position_Top:
            case DrTabView.Position_Bottom:
            default:
                return Math.min(__tabView.x + __tabView.contentWidth + 5, control.width - width);
            }
        }
        y: {
            switch (tabPosition) {
            case DrTabView.Position_Bottom:
                return __tabView.y;
            case DrTabView.Position_Left:
            case DrTabView.Position_Right:
                return Math.min(__tabView.y + __tabView.contentHeight + 5, control.height - height);
            case DrTabView.Position_Top:
            default:
                return Math.max(0, __tabView.y + __tabView.height - height);
            }
        }
        z: 10
        sourceComponent: showAddButton ? addButtonDelegate : null  // 条件加载
    }

    Item {
        id: __content
        state: {
            switch (tabPosition) {
            case DrTabView.Position_Top: return 'top';
            case DrTabView.Position_Bottom: return 'bottom';
            case DrTabView.Position_Left: return 'left';
            case DrTabView.Position_Right: return 'right';
            default: return 'top';
            }
        }
        states: [
            State {
                name: 'top'
                AnchorChanges {
                    target: __content
                    anchors.top: __tabView.visible ? __tabView.bottom : control.top
                    anchors.bottom: control.bottom
                    anchors.left: control.left
                    anchors.right: control.right
                }
            },
            State {
                name: 'bottom'
                AnchorChanges {
                    target: __content
                    anchors.top: control.top
                    anchors.bottom: __tabView.visible ? __tabView.top : control.bottom
                    anchors.left: control.left
                    anchors.right: control.right
                }
            },
            State {
                name: 'left'
                AnchorChanges {
                    target: __content
                    anchors.top: control.top
                    anchors.bottom: control.bottom
                    anchors.left: __tabView.visible ? __tabView.right : control.left
                    anchors.right: control.right
                }
            },
            State {
                name: 'right'
                AnchorChanges {
                    target: __content
                    anchors.top: control.top
                    anchors.bottom: control.bottom
                    anchors.left: control.left
                    anchors.right: __tabView.visible ? __tabView.left : control.right
                }
            }
        ]

        Repeater {
            model: __tabModel
            delegate: Loader {
                id: __contentLoader
                anchors.fill: parent
                sourceComponent: contentDelegate
                visible: __tabView.currentIndex === index
                required property int index
                required property var model
                // onLoaded: {
                //     if (item) {
                //         // 直接在Loader的item上设置objectName
                //         item.objectName = "canvasItem_" + index
                //         // 如果item有子对象，也为PaintBox设置objectName
                //         if (item.children) {
                //             for (var i = 0; i < item.children.length; i++) {
                //                 var child = item.children[i];
                //                 if (child.toString().includes("PaintBox")) {
                //                     child.objectName = "dynamicPaintBoxControl_" + index
                //                     console.log("已设置PaintBox的objectName: " + child.objectName)
                //                     // 如果存在mainWindow对象，通知它组件已加载
                //                     if (DrApp) {
                //                             DrApp.notifyObjectLoaded(index, item.objectName)
                //                         }
                //                 }
                //             }
                //         }
                //     }
                // }
            }
        }
    }
}
