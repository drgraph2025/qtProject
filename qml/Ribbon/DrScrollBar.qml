import QtQuick
import QtQuick.Templates as T
import QtQuick.Controls
import DrGraph
import "./utils.js" as Utils
/*!
 * \qmltype DrScrollBar
 * \inqmlmodule DrGraph
 * \since 1.0
 * \brief 自定义滚动条组件，基于 QtQuick.Templates 的 ScrollBar 实现。
 *
 * 该组件实现了带有动画效果、悬停交互和方向图标按钮的滚动条控件，
 * 支持垂直和水平两种方向，并根据主题配置动态调整颜色与尺寸。
 *
 * \section1 属性列表
 *
 * \qmlproperty bool animationEnabled
 * 是否启用动画效果，默认值由 DrTheme.animationEnabled 提供。
 *
 * \qmlproperty int minimumHandleSize
 * 滚动条手柄的最小尺寸，默认为 24 像素。
 *
 * \qmlproperty color colorBar
 * 滚动条手柄的颜色，根据状态（按下/悬停/默认）动态变化。
 *
 * \qmlproperty color colorBg
 * 滚动条背景颜色，根据状态（按下/悬停/默认）动态变化。
 *
 * \qmlproperty string contentDescription
 * 无障碍访问描述文本。
 */
T.ScrollBar {
    id: control

    property bool animationEnabled: DrTheme.animationEnabled    // 是否启用动画效果，默认值由 DrTheme.animationEnabled 提供
    property int minimumHandleSize: 24  // 滚动条手柄的最小尺寸，默认为 24 像素
    property color colorBar: control.pressed ? DrTheme.HusScrollBar.colorBarActive :    // 滚动条手柄的颜色，根据状态（按下/悬停/默认）动态变化
                                               control.hovered ? DrTheme.HusScrollBar.colorBarHover :
                                                                 DrTheme.HusScrollBar.colorBar
    property color colorBg: control.pressed ? DrTheme.HusScrollBar.colorBgActive :  // 滚动条背景颜色，根据状态（按下/悬停/默认）动态变化
                                              control.hovered ? DrTheme.HusScrollBar.colorBgHover :
                                                                DrTheme.HusScrollBar.colorBg
    property string contentDescription: ''  // 无障碍访问描述文本

    objectName: '__DrScrollBar__'
    width: control.orientation == Qt.Vertical ? 10 : parent.width   // 滚动条宽度
    height: control.orientation == Qt.Horizontal ? 10 : parent.height // 滚动条高度
    anchors.right: control.orientation == Qt.Vertical ? parent.right : undefined // 滚动条的右边界
    anchors.bottom: control.orientation == Qt.Horizontal ? parent.bottom : undefined // 滚动条的底边界
    // leftInset、rightInset、topInset、bottomInset 是只读的附加填充属性
    leftPadding: control.orientation == Qt.Horizontal ? (leftInset + 10) : leftInset // 滚动条的左边界
    rightPadding: control.orientation == Qt.Horizontal ? (rightInset + 10) : rightInset
    topPadding: control.orientation == Qt.Vertical ? (topInset + 10) : topInset
    bottomPadding: control.orientation == Qt.Vertical ? (bottomInset + 10) : bottomInset
    policy: T.ScrollBar.AlwaysOn    // 滚动条的显示策略
    minimumSize: {
        if (control.orientation == Qt.Vertical)
            return size * height < minimumHandleSize ? minimumHandleSize / height : 0;
        else
            return size * width < minimumHandleSize ? minimumHandleSize / width : 0;
    }
    visible: (control.policy != T.ScrollBar.AlwaysOff) && control.size !== 1
    // contentItem 是所有 T.Control 派生类（包括 T.ScrollBar）的标准属性，用于定义控件的主要可视化内容
    // T.ScrollBar (control)
    // └── contentItem: Item  <- 这是 parent 指向的对象
    //     └── Rectangle      <- 这里使用 parent 引用的就是上面的 Item
    contentItem: Item { 
        Rectangle {
            width: {
                if (control.orientation == Qt.Vertical) {
                    return __private.actived ? 6 : 2;
                } else {
                    return parent.width;
                }
            }
            height: {
                if (control.orientation == Qt.Vertical) {
                    return parent.height;
                } else {
                    return __private.actived ? 6 : 2;
                }
            }
            anchors.verticalCenter: parent.verticalCenter   // parent 为 contentItem
            anchors.horizontalCenter: parent.horizontalCenter
            radius: control.orientation == Qt.Vertical ? width * 0.5 : height * 0.5
            color: control.colorBar
            opacity: {  // 根据滚动条的显示策略动态调整透明度
                if (control.policy == T.ScrollBar.AlwaysOn) {
                    return 1;   // 显示时透明度为 1
                } else if (control.policy == T.ScrollBar.AsNeeded) {
                    return __private.actived ? 1 : 0;   // 显示时透明度为1，不显示时透明度为 0
                } else {
                    return 0;   // 不显示时透明度为 0
                }
            }

            Behavior on width { enabled: control.animationEnabled; NumberAnimation { duration: DrTheme.Primary.durationFast } }
            Behavior on height { enabled: control.animationEnabled; NumberAnimation { duration: DrTheme.Primary.durationFast } }
            Behavior on opacity { enabled: control.animationEnabled; NumberAnimation { duration: DrTheme.Primary.durationFast } }
        }
    }
    // background 是所有 T.Control 派生类（包括 T.ScrollBar）的标准属性，用于定义控件的背景
    background: Rectangle {
        color: control.colorBg
        opacity: __private.actived ? 1 : 0

        Behavior on opacity { enabled: control.animationEnabled; NumberAnimation { duration: DrTheme.Primary.durationFast } }
    }
    /*!
        \brief 处理悬停状态改变的事件处理函数
        
        当鼠标悬停状态发生变化时，此函数会被调用。
        当鼠标进入组件时，停止退出计时器并重置退出标志；
        当鼠标离开组件时，重新启动退出计时器。
        
        \param hovered Boolean值，表示当前是否处于悬停状态
    */
    onHoveredChanged: {
        if (hovered) { // 鼠标进入组件，停止退出计时器并重置退出标志
            __exitTimer.stop();
            __private.exit = false;
        } else {  // 鼠标离开组件，重新启动退出计时器
            __exitTimer.restart();
        }
    }
    Timer {
        id: __exitTimer
        interval: 800
        onTriggered: __private.exit = true;
    }
    /**
     * HoverIcon组件
     * 
     * 这是一个可悬停的图标组件，继承自DrIcon。
     * 当鼠标悬停时会改变图标颜色，并支持点击事件。
     * 
     * 信号:
     *   clicked() - 当图标被点击时发出
     * 
     * 属性:
     *   hovered: bool - 表示鼠标是否悬停在图标上
     */

    component HoverIcon: DrIcon { // src
        signal clicked()
        property bool hovered: false

        colorIcon: hovered ? DrTheme.HusScrollBar.colorIconHover : DrTheme.HusScrollBar.colorIcon
        opacity: __private.actived ? 1 : 0

        Behavior on opacity { enabled: control.animationEnabled; NumberAnimation { duration: DrTheme.Primary.durationFast } }

        MouseArea {
            anchors.fill: parent
            hoverEnabled: true
            onEntered: parent.hovered = true;
            onExited: parent.hovered = false;
            onClicked: parent.clicked();
        }
    }

    QtObject {
        id: __private
        property bool actived: control.hovered || control.pressed || !exit  // 控制背景可见，滚动条宽/高
        property bool exit: true
    }
    // 这四个Loader组件负责创建方向箭头按钮，用户可以通过点击这些按钮来滚动内容。它们根据滚动条的方向动态加载HoverIcon组件。
    Loader {    // 垂直滚动条的顶部箭头
        active: control.orientation == Qt.Vertical          // 仅当control.orientation为Qt.Vertical时激活
        anchors.horizontalCenter: parent.horizontalCenter   // 水平居中于滚动条顶部
        anchors.top: parent.top                             // 水平居中于滚动条顶部
        sourceComponent: HoverIcon {    // 使用 sourceComponent 加载组件 / 使用 source 加载外部文件
            iconSize: parent.width
            src: DrTextIcon.CaretUpOutlined                 // 使用DrIcon.CaretUpOutlined表示向上滚动
            onClicked: control.decrease();                  // 点击时调用control.decrease()使内容向上滚动
        }
    }

    Loader {
        active: control.orientation == Qt.Vertical
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.bottom: parent.bottom
        sourceComponent: HoverIcon {
            iconSize: parent.width
            src: DrTextIcon.CaretDownOutlined
            onClicked: control.increase();
        }
    }

    Loader {
        active: control.orientation == Qt.Horizontal
        anchors.verticalCenter: parent.verticalCenter
        anchors.left: parent.left
        sourceComponent: HoverIcon {
            iconSize: parent.height
            src: DrTextIcon.CaretLeftOutlined
            onClicked: control.decrease();
        }
    }

    Loader {
        active: control.orientation == Qt.Horizontal
        anchors.verticalCenter: parent.verticalCenter
        anchors.right: parent.right
        sourceComponent: HoverIcon {
            iconSize: parent.height
            src: DrTextIcon.CaretRightOutlined
            onClicked: control.increase();
        }
    }

    Accessible.role: Accessible.ScrollBar
    Accessible.description: control.contentDescription
}
