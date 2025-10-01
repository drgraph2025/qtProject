import QtQuick
import QtQuick.Layouts
import DrGraph
import "../Ribbon/utils.js" as Utils

MouseArea {
    id: sideBorder
    property int side: Qt.AlignTop
    property var destWindow: null

    onPositionChanged: function(mouse) {
        if (!pressed)
            return     
        var globalPos = mapToGlobal(mouseX, mouseY)  
        Qt.callLater(function() {
            mouse.accepted = true
            if(side === Qt.AlignTop) {
                var deltaY = globalPos.y - destWindow.y
                destWindow.height = destWindow.height - deltaY
                destWindow.y = globalPos.y
            }
            if(side === Qt.AlignBottom)
                destWindow.height = globalPos.y - destWindow.y
            if(side === Qt.AlignLeft) {
                var deltaX = globalPos.x - destWindow.x
                destWindow.width = destWindow.width - deltaX
                destWindow.x = globalPos.x
            }
            if(side === Qt.AlignRight)
                destWindow.width = globalPos.x - destWindow.x
        })             
    }

    Component.onCompleted: {
        if(destWindow) {
            var hoverHandler = Utils.createObject('HoverHandler', this);
            if(side === Qt.AlignTop || side === Qt.AlignBottom) {
                anchors.left = parent.left
                anchors.right = parent.right
                height = 3
                hoverHandler.cursorShape = Qt.SizeVerCursor;
            } else {
                anchors.top = parent.top
                anchors.bottom = parent.bottom
                width = 3
                hoverHandler.cursorShape = Qt.SizeHorCursor;
            }
            if(side === Qt.AlignTop)
                anchors.top = parent.top
            if(side === Qt.AlignBottom)
                anchors.bottom = parent.bottom
            if(side === Qt.AlignLeft)
                anchors.left = parent.left
            if(side === Qt.AlignRight)
                anchors.right = parent.right            
        }
    }  
}