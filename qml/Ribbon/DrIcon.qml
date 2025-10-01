import QtQuick
import QtQuick.Layouts
import DrGraph
import "../Ribbon/utils.js" as Utils

Item {
    id: control

    property string src: ""
    onSrcChanged: {

        if (Utils.isImageFile(src))
            iconUrl = src
        else 
            iconSource = Utils.getIcon(src)
    }
    
    readonly property bool isTextIcon: iconSource != 0 && iconUrl == ""
    property int iconSource: 0      // 图标序号 - 指在字体中的索引，本质上是对应一个字符
    property color colorIcon: DrTheme.HusIconText.colorText // 图标颜色 - 针对TextIcon有效
    onIconSourceChanged: {      // 设置图标序号时，将图标URL清空
        if (iconSource != 0) 
            iconUrl = ""
    }

    readonly property bool isImageIcon: iconUrl != "" && iconSource == 0
    property string iconUrl: ""     // 图标URL - 支持本地图片、资源图片、网络图片
    onIconUrlChanged: {     // 设置图标URL时，将图标序号清空
        if (iconUrl != "") {
            iconSource = 0
            var destUrl = Utils.getDestImageFileName(iconUrl)
            if (destUrl === "")
                Utils.logError("图标文件不存在：", iconUrl, "请检查图标URL... >>> 本次图标将被清空不赋值!!");
            // Utils.logInfo("更新为图标文件：", destUrl);
            if(iconUrl !== destUrl) 
                iconUrl = destUrl
        }
    }

    property int iconSize: 16       // 图标大小
    
    Loader {   
        active: control.isTextIcon   
        id: _iconText
        sourceComponent: DrText {               
            text: String.fromCharCode(control.iconSource)
            font.family: 'DrUI-Icons'
            font.pixelSize: control.iconSize
            color: control.colorIcon
        }        
    }
    Loader {
        active: control.isImageIcon
        id: _iconImage
        sourceComponent: Image {
            source: control.iconUrl
            sourceSize.width: control.iconSize
            sourceSize.height: control.iconSize
            fillMode: Image.PreserveAspectFit
        }
    }
}
