import QtQuick
import QtQuick.Layouts
import QtQuick.Controls
import DrGraph

Rectangle {
    id: container
    objectName: '__DrComboBox__'
    color: DrTheme.Color.edit_bg  
    border.color: DrTheme.Color.edit_border
    border.width: 1
    radius: 4
    
    // 默认尺寸
    // implicitWidth: 120
    // implicitHeight: 24
    
    // 控制是否自动调整高度以适应字体大小
    property bool autoHeight: true
    
    // 当autoHeight为true时，自动调整高度以适应字体大小
    height: autoHeight ? control.font.pixelSize * 1.7 + border.width * 2 : undefined
    
    // ComboBox属性别名
    property alias currentIndex: control.currentIndex
    property alias model: control.model
    property alias textRole: control.textRole
    property alias valueRole: control.valueRole
    property alias displayText: control.displayText
    property alias editable: control.editable
    property alias popup: control.popup
    property alias font: control.font
    
    // 增强数据模型支持的属性
    property bool hasModel: model !== null && model !== undefined && (Array.isArray(model) ? model.length > 0 : true)
    
    // 监听模型变化，当模型加载后自动设置默认选中项
    onModelChanged: {
        // 当模型有数据且当前没有选中项时，自动选择第一个项目
        if (hasModel && control.currentIndex === -1) {
            control.currentIndex = 0;
        }
    }
    
    // 监听hasModel变化
    onHasModelChanged: {
        // 当模型变为有效且当前没有选中项时，自动选择第一个项目
        if (hasModel && control.currentIndex === -1) {
            control.currentIndex = 0;
        }
    }
    
    // 自定义属性
    property color backgroundColor: DrTheme.Color.edit_bg
    property color backgroundHoverColor: DrTheme.Color.edit_bg_hover || DrTheme.Color.edit_bg
    property color backgroundPressedColor: DrTheme.Color.edit_bg_pressed || DrTheme.Color.edit_bg
    property color borderColor: DrTheme.Color.edit_border
    property color borderHoverColor: DrTheme.Color.edit_border_hover || DrTheme.Color.edit_border
    property int borderRadius: 4
    
    // 暴露信号
    signal activated(int index)
    signal highlighted(int index)
    signal pressed()
    signal released()
    signal accepted()
    
    // 监听主题变化
    onBackgroundColorChanged: container.color = backgroundColor
    onBorderColorChanged: container.border.color = borderColor
    onBorderRadiusChanged: container.radius = borderRadius
    
    ComboBox {
        id: control
        anchors.fill: container.autoHeight ? undefined : parent
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.margins: 4
        anchors.rightMargin: 4 // 为下拉箭头留出空间
        
        // 当autoHeight为true时，确保文本垂直居中
        anchors.verticalCenter: container.autoHeight ? parent.verticalCenter : undefined

        font {
            family: DrTheme.Font.base_family
            pixelSize: DrTheme.Font.base_size
        }
        
        // 确保文本显示正确
        // contentItem: Text {
        //     // 改进文本显示逻辑，确保即使在第一次下拉前也能显示内容
        //     text: {
        //         // 优先使用displayText
        //         if (control.displayText) return control.displayText;
                
        //         // 检查是否有有效索引和模型
        //         if (control.currentIndex >= 0 && container.hasModel) {
        //             // 根据是否有textRole来获取文本
        //             if (control.textRole) {
        //                 // 安全地访问对象属性
        //                 return control.model[control.currentIndex][control.textRole] || "";
        //             } else {
        //                 // 直接返回数组元素
        //                 return control.model[control.currentIndex] || "";
        //             }
        //         }
                
        //         // 如果没有选中项但有模型，尝试显示第一个项目
        //         if (container.hasModel && control.currentIndex === -1) {
        //             if (control.textRole) {
        //                 return control.model[0][control.textRole] || "";
        //             } else {
        //                 return control.model[0] || "";
        //             }
        //         }
                
        //         return "";
        //     }
        //     color: DrTheme.Color.edit_text
        //     font: control.font
        //     elide: Text.ElideRight
        //     verticalAlignment: Text.AlignVCenter
        // }
        
        // 自定义下拉弹出框样式
        popup: Popup {
            y: control.height
            width: control.width
            padding: 2
            
            contentItem: ListView {
                // 当没有数据模型时，显示空列表
                model: container.hasModel ? control.delegateModel : null
                currentIndex: control.highlightedIndex
                
                // 设置ListView高度，确保下拉框不会过高
                implicitHeight: Math.min(contentHeight + 4, 150)
                
                // 添加滚动指示器
                ScrollIndicator.vertical: ScrollIndicator {
                    width: 6
                    anchors.right: parent.right
                }
                
                highlight: Rectangle {
                    color: (DrTheme.Color.edit_bg_hover || "#f0f0f0")
                    radius: 2
                }
                
                // 定义委托项
                delegate: ItemDelegate {
                    width: parent.width
                    padding: 8
                    contentItem: Text {
                        text: control.textRole ? model[control.textRole] : modelData
                        color: DrTheme.Color.edit_text
                        font: control.font
                        elide: Text.ElideRight
                        verticalAlignment: Text.AlignVCenter
                    }
                    background: Rectangle {
                        color: control.highlightedIndex === index ? (DrTheme.Color.edit_bg_hover || "#f0f0f0") : "transparent"
                        radius: 2
                    }
                }
                
                clip: true
                boundsBehavior: Flickable.StopAtBounds
            }
            
            background: Rectangle {
                anchors.fill: parent
                color: (DrTheme.Color.edit_bg || "white")
                border.color: borderColor
                border.width: 1
                radius: 4
            }
        }
        
        // // 处理信号
        // onActivated: container.activated(index)
        // onHighlighted: container.highlighted(index)
        // onAccepted: container.accepted()
    }
    
    // // 处理鼠标悬停和按下状态
    // MouseArea {
    //     anchors.fill: parent
    //     hoverEnabled: true
    //     enabled: true
    //     propagateComposedEvents: true
        
    //     onClicked: {
    //         // 确保点击能够触发弹出框
    //         control.popup.open()
    //         mouse.accepted = false
    //     }
        
    //     onEntered: {
    //         container.border.color = borderHoverColor
    //         if (!control.down) {
    //             container.color = backgroundHoverColor
    //         }
    //     }
        
    //     onExited: {
    //         container.border.color = borderColor
    //         container.color = backgroundColor
    //     }
        
    //     onPressedChanged: {
    //         if (pressed) {
    //             container.color = backgroundPressedColor
    //         } else if (containsMouse) {
    //             container.color = backgroundHoverColor
    //         } else {
    //             container.color = backgroundColor
    //         }
    //     }
    // }
}
