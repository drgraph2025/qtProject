import QtQuick
import QtQuick.Layouts
import QtQuick.Controls
import DrGraph
import "../Ribbon/utils.js" as Utils

Rectangle { // DockSite
    id: __dockSite
    anchors.fill: parent
    color: '#FAFBFC'
    property string __kind: 'horz'

    property var panels: ({})
    property var __panels: []
    property var __children: []

    onPanelsChanged: { // 监听 panels 属性变化
        __children = []
        __panels = []

        if (typeof panels === 'undefined' || panels === null || Object.keys(panels).length === 0) 
            return
        if (panels.hasOwnProperty('kind')) 
            __kind = panels.kind
        
        panels.panels.forEach(function(item) {
            item.type = item.hasOwnProperty('panels') ? 'DockSite' : 'DockPanel'
            __panels.push(item)
        })

        if (__panels.length === 0)
            return

        var layoutType = __kind === 'horz' ? 'RowLayout' : 'ColumnLayout'
        var layout = Utils.createObject(layoutType, __dockSite)
        layout.objectName = "panelLayout"
        layout.anchors.fill = layout.parent;
        layout.spacing = 0;
        
        for (var i = 0; i < __panels.length; i++) {
            var config = __panels[i]            
            var item = Utils.createObject("Item", layout)
            item.objectName = "itemForPanel"
            if(__kind === 'horz') {
                item.Layout.preferredWidth = config.width
                item.Layout.fillWidth = config.width === 0
                item.Layout.fillHeight = true
            } else if(__kind === 'vert') {
                item.Layout.preferredHeight = config.height
                item.Layout.fillWidth = true
                item.Layout.fillHeight = config.height === 0
            }
            var child = Utils.createObject(config.type, item)
            child.anchors.fill = item;

            if(config.type === 'DockPanel') { 
                child.showAddButton = false  
                child.tabType = DockPanel.Type_Default
                // 支持从配置中设置showTabs属性，默认为true
                if (config.hasOwnProperty('showTabs')) {
                    child.showTabs = config.showTabs;
                }
                child.append({ title: config.title, name: config.name });
                child.positionViewAtEnd(); 
            } else {
                var sitePanels = {"kind" : "horz", "panels" : config.panels}
                if(config.hasOwnProperty('kind'))
                    sitePanels.kind = config.kind
                child.panels = sitePanels
            }

            if (i < __panels.length - 1) {
                let separator = Utils.createObject("Rectangle", layout)
                separator.objectName = "splitter"
                separator.color = "#CCCCCC"
                if (__kind === 'horz') {
                    separator.width = 2
                    separator.Layout.fillHeight = true
                } else {
                    separator.height = 2
                    separator.Layout.fillWidth = true
                }
                let indexOfSeparator = -1
                for (let j = 0; j < layout.children.length; j++) {
                    if (layout.children[j] === separator) {
                        indexOfSeparator = j
                        break
                    }
                }
                let prevFlag = false
                if( (__kind === 'horz' && config.width === 0) || 
                    (__kind === 'vert' && config.height === 0)) 
                    indexOfSeparator++
                else {
                    indexOfSeparator--
                    prevFlag = true
                }

                // 添加 MouseArea 来设置光标形状
                var qmlString = `import QtQuick; import QtQuick.Controls; MouseArea{}`
                let separatorMouseArea = Qt.createQmlObject(qmlString, separator)
                separatorMouseArea.anchors.fill = separator
                separatorMouseArea.hoverEnabled = true
                separatorMouseArea.cursorShape = __kind === 'horz' ? Qt.SplitHCursor : Qt.SplitVCursor
                
                // 可选：添加悬停效果
                separatorMouseArea.entered.connect(function() {
                    separator.color = "#999999"  // 悬停时颜色变深
                    if (__kind === 'horz')
                        separator.width = 4
                    else
                        separator.height = 4
                })
                separatorMouseArea.exited.connect(function() {
                    separator.color = "#CCCCCC"  // 恢复原色
                    if (__kind === 'horz')
                        separator.width = 2
                    else
                        separator.height = 2
                })
                separatorMouseArea.drag.target = undefined  // 禁用默认拖拽

                separatorMouseArea.positionChanged.connect(function(mouse) {
                    if (!separatorMouseArea.pressed)
                        return    
                    var globalPos = separatorMouseArea.mapToGlobal(mouse.x, mouse.y);
                    let destContainerItem = layout.children[indexOfSeparator]
                    var localPos = destContainerItem.mapFromGlobal(globalPos.x, globalPos.y);
                    
                    if (__kind === 'horz') {
                        if(prevFlag)
                            destContainerItem.Layout.preferredWidth = localPos.x
                        else {
                            destContainerItem.x += localPos.x
                            destContainerItem.Layout.preferredWidth = destContainerItem.Layout.preferredWidth - localPos.x                            
                        }
                    }
                    else if(__kind === 'vert') {
                        if(prevFlag)
                            destContainerItem.Layout.preferredHeight = localPos.y
                        else {
                            destContainerItem.y += localPos.y
                            destContainerItem.Layout.preferredHeight = destContainerItem.Layout.preferredHeight - localPos.y
                        }
                    }                
                })
            }
        }
    }

    function resizeDockPanel(dockPanel, newWidth) {
        if(dockPanel.parent) {
            dockPanel.parent.Layout.fillWidth = false;
            dockPanel.parent.Layout.preferredWidth = newWidth;
        }        
    }

    function setParent(child, dockPanelName) {
        var dockPanel = Utils.findObjectByName(__dockSite, dockPanelName);
        if(dockPanel) {
            child.parent = dockPanel;
            child.anchors.fill = dockPanel;
            dockPanel.clip = true
            Utils.logInfo("设置", child, "的父对象为", dockPanelName)
        }
        else
            Utils.logError("未找到目标DockPanel [", dockPanelName, "], 请检查...")
    }
}
