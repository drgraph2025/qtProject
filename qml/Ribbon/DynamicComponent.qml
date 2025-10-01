pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts
import DrGraph
import "../Ribbon/utils.js" as Utils

Loader {    // 菜单动态项
    Layout.fillWidth: true
    Layout.alignment: Qt.AlignVCenter
    // Layout.leftMargin: (index === index / __ribbonGallery.colCount * __ribbonGallery.colCount) ? 10 : 0
    Layout.topMargin: (index === 0) ? 10 : 0
    property var modelJson: null
    onModelJsonChanged: sourceComponent = getSourceComponent();

    function getSourceComponent() {
        var t = "DrButton"
        if (modelJson && modelJson.hasOwnProperty('type')) {
            t = modelJson.type;
            delete modelJson.type;
        }
        switch(t) {
            case "Rectangle":
                return rectangleComponent;
            // case "RibbonGallery":
                // return galleryComponent;
            case "DrButton":
            default:
                return ribbonButtonComponent;
        }
    }
    
    onLoaded: {
        // 判断并绑定 onClicked 事件
        if (item && item.hasOwnProperty("clicked")) {
            Utils.logInfo(item.title, "绑定clicked")
            item.clicked.connect(function() {
                if (typeof mainWindow !== 'undefined' && mainWindow.onControlClicked) {
                    mainWindow.onControlClicked(item)
                }
            });
        }
        if (item && modelJson) 
            Utils.refreshObject(item, modelJson);        
    }

    // Define the component templates
    Component {
        id: ribbonButtonComponent
        DrButton { 
            
        }
    }

    Component {
        id: rectangleComponent
        Rectangle { }
    }

}
