import QtQuick
import QtQuick.Layouts
import QtQuick.Controls
import DrGraph
import "../Ribbon/utils.js" as Utils

Popup {
    id: popup
    property int __layoutWidth: contentLayout.implicitWidth + contentLayout.leftPadding + contentLayout.rightPadding + 10
    width: Math.max(__layoutWidth, 250) // 300 // Math.max(__contentLayout.implicitWidth + __contentLayout.leftPadding + __contentLayout.rightPadding + 10, 250)
    height: __contentLayout.implicitHeight + 40
    modal: false
    focus: true
    closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside

    objectName: '__DrPopup__'

    property var menus: []
    onMenusChanged: {
        for (var i = 0; i < menus.length; i++) {
            var json = menus[i]
            if (!json.hasOwnProperty('type') || json.type === 'DrButton') {
                json.type = 'DrButton'
                if(!json.hasOwnProperty('iconSize')) 
                    json.iconSize = 24
                if(!json.hasOwnProperty('iconPosition'))
                    json.iconPosition = DrButton.Icon_Left
            }
            var button = Utils.createObject(json.type, __contentLayout)
            if(button) {
                Utils.refreshObject(button, json)
                button.Layout.fillWidth = true
                button.Layout.leftMargin = 5
                button.clicked.connect(function () {
                    popup.close()
                });
            }
        }
    }    
    
    background: Rectangle {
        color: '#FAFBFC'
        border.width: 2
        border.color: '#EEEEEE'
    }

    contentItem: Item {
        ColumnLayout {
            id: __contentLayout
            anchors.fill: parent
            spacing: 10 
        }
    }
}
