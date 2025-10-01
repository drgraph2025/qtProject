import QtQuick
import QtQuick.Layouts
import DrGraph

Text {
    id: control

    objectName: '__DrText__'
    renderType: DrTheme.textRenderType
    color: DrTheme.Primary.colorTextBase
    font {
        family: DrTheme.Primary.fontPrimaryFamily
        pixelSize: DrTheme.Primary.fontPrimarySize
    }
}
