import QtQuick
import QtQuick.Layouts
import QtQuick.Controls
import DrGraph
import "../Ribbon/utils.js" as Utils

Rectangle { // RibbonGallery
    id: __ribbonGallery
    Layout.alignment: Qt.AlignTop   // RibbonGallery始终在Ribbon工具栏内，固定AlignTop
    implicitWidth: colCount * 52
    width: __rowLayout.implicitWidth
    height: expanded ? __content.implicitHeight : 68
    border.width: 1
    border.color: '#E0E0E0'
    color: DrTheme.Color.ribbon_gallery_bg

    property int rowIndex: 0        // 当前行索引 - 在Gallery内显示的行的索引
    property int colCount: 5        // 在Gallery内每行显示的按钮数量
    property bool expanded: false   // 展开标志

    property var __galleryBottons: []   // Gallery内所用按钮
    property var buttons: []    // 由外部配置的按钮列表内容
    onButtonsChanged: {
        // var gButtons = []
        __galleryBottons = []
        buttons.forEach(buttonData => {
            buttonData.iconSize = 32
            buttonData.iconPosition = DrButton.Icon_Top
            var button = Utils.createObject('DrButton', __gridLayout)
            if(button) {
                Utils.refreshObject(button, buttonData)
                button.z = 10000
                __galleryBottons.push(button)
            }
        })
        Qt.callLater(() => rowIndexChanged())
    }

    property var __menuButtons: []
    property var menus: []  // 由外部配置的菜单列表内容
    onMenusChanged: {
        var menuControls = []
        for (var i = 0; i < menus.length; i++) {
            var json = menus[i]
            if (!json.hasOwnProperty('type') || json.type === 'DrButton') {
                json.type = 'DrButton'
                // json.icorSrc = Utils.getIcon(json.icorSrc)
                if(!json.hasOwnProperty('iconSize')) 
                    json.iconSize = 32
                if(!json.hasOwnProperty('iconPosition'))
                    json.iconPosition = DrButton.Icon_Left
            }
            var button = Utils.createObject(json.type, __columnLayout)
            if(button) {
                Utils.refreshObject(button, json)
                // button.z = 10000
                button.visible = false
                button.Layout.fillWidth = true
                button.Layout.leftMargin = 10
                // button.clicked.connect(function () {
                //     popup.close()
                // });
                menuControls.push(button)
            }
        }
        __menuButtons = menuControls
    }
    
    Rectangle { // __content
        border.width: __ribbonGallery.border.width
        border.color: __ribbonGallery.border.color
        height: 70
        color: __ribbonGallery.color
        id: __content

        Popup {
            id: __popup
            visible: __ribbonGallery.expanded
            width: 1
            height: 1
        
            closePolicy: Popup.CloseOnEscape | Popup.CloseOnReleaseOutside // Popup.CloseOnPressOutside
            onClosed: Utils.delayCall(100, () => __ribbonGallery.expanded = false)
        }

        RowLayout { // __rowLayout
            id: __rowLayout
            Rectangle { 
                Layout.alignment: Qt.AlignTop
                implicitWidth: __ribbonGallery.expanded ? __columnLayout.implicitWidth + 20 : __columnLayout.implicitWidth
                implicitHeight: __columnLayout.implicitHeight
                color: DrTheme.Color.ribbon_gallery_bg
                z: 10
                ColumnLayout { // __columnLayout
                    id: __columnLayout
                    anchors.fill: parent
                    
                    GridLayout { 
                        Layout.topMargin: 10
                        columns: __ribbonGallery.colCount
                        columnSpacing: 20
                        rowSpacing: 10
                        id: __gridLayout
                    }
                    DrButton { 
                        visible: __ribbonGallery.expanded
                        Layout.fillWidth: true
                        text: '-'
                    }                   
                }
            }
            Rectangle { // __toolBar - 右侧竖栏工具条
                id: __toolBar
                visible: !__ribbonGallery.expanded
                width: 15
                y: 0
                height: __ribbonGallery.height
                Layout.fillHeight: true
                color: '#F5F6F7'
                border.width: 1
                border.color: __ribbonGallery.border.color
                ColumnLayout {  // 工具条中有三个按钮：向上、向下、弹出
                    anchors.fill: parent
                    DrButton {  // 向上
                        id: __ribbonButtonUp
                        Layout.alignment: Qt.AlignCenter
                        Layout.fillHeight: true
                        Layout.preferredHeight: parent.height / 3
                        showTitle: false
                        iconSrc: DrTextIcon.CaretUpOutlined
                        iconSize: 8
                        onClicked: __ribbonGallery.rowIndex--
                    }
                    DrButton {  // 向下
                        id: __ribbonButtonDown
                        Layout.alignment: Qt.AlignCenter
                        Layout.fillHeight: true
                        Layout.preferredHeight: parent.height / 3
                        showTitle: false
                        iconSrc: DrTextIcon.CaretDownOutlined
                        iconSize: 8
                        onClicked: __ribbonGallery.rowIndex++
                    }
                    DrButton {  // 弹出
                        Layout.alignment: Qt.AlignCenter
                        Layout.fillHeight: true
                        Layout.preferredHeight: parent.height / 3
                        showTitle: false
                        iconSrc: DrTextIcon.VerticalAlignBottomOutlined
                        iconSize: 8
                        onClicked: __ribbonGallery.expanded = true
                    }
                }
            }        
        }
    }
    onRowIndexChanged: {
        for (var i = 0; i < __galleryBottons.length; i++) {
            var button = __galleryBottons[i]
            if(button) {
                button.visible = __ribbonGallery.expanded || (i >= rowIndex * __ribbonGallery.colCount && i < (rowIndex + 1) * __ribbonGallery.colCount)
                button.Layout.leftMargin = (i % __ribbonGallery.colCount === 0) ? 10 : 0
            }
        }
        __ribbonButtonUp.enabled = rowIndex > 0
        __ribbonButtonDown.enabled = colCount < __galleryBottons.length
    }

    onExpandedChanged: {
        for (var i = 0; i < __menuButtons.length; i++) {
            __menuButtons[i].visible = expanded
        }
        rowIndexChanged()
    }
}
