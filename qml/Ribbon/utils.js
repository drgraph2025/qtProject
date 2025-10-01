// .pragma library
// 在 .pragma library 模式的 JavaScript 文件中无法直接访问 QML 全局对象

var iconMaps = null;

function initializeIconMap() {
    try {
        iconMaps = DrTextIcon.allIconNames();
        // console.log("Icon map initialized, count:", Object.keys(iconMaps).length);
    } catch (error) {
        logError("Failed to initialize icon map:", error);
        iconMaps = null;
    }
}


// 根据图标名称获取图标
function getIcon(iconName, ) {
    if (!iconMaps)
        initializeIconMap();

    if (iconName && iconMaps && iconMaps.hasOwnProperty(iconName))
        return iconMaps[iconName];

    // 使用parseInt转换并检查结果
    const parsed = parseInt(iconName, 10);
    // 检查是否成功转换且没有剩余字符
    if (!isNaN(parsed) && parsed.toString() === iconName)
        return parsed;

    logError("Icon not found:", iconName);
    return undefined;
}

function createObject(typeName, parent) {
    var qmlString = `
        import QtQuick
        import QtQuick.Controls 
        import QtQuick.Layouts
        import DrGraph
        ${typeName}{}
    `
    try {
        var component = Qt.createQmlObject(qmlString, parent)
        if (component.hasOwnProperty("clicked")) {
            component.clicked.connect(function () {
                mainWindow.onControlClicked(component)
            });
        }
        return component;
    } catch (error) {
        logError(`Failed to create object[${typeName}]:`, error);
    }
    return undefined;
}

function refreshObject(obj, modelData) {
    if (typeof modelData === 'undefined' || modelData === null)
        return -1;
    Object.keys(modelData).forEach(function (key) {
        // logInfo('key:', key, 'value:', modelData[key])
        if (key in obj) {
            var v = modelData[key];
            if (key === 'iconSource' && typeof v === 'string')
                v = getIcon(v);
            if (key === 'text')
                v = qsTr(v);
            // console.info("try to set obj[", key, "] = ", v);
            obj[key] = v;
        }
    });
    return 0;
}

function createDynamicComponent(modelData) {
    var component = null;
    if (modelData) {
        if (modelData.type === "rectangle")
            component = Qt.createComponent("Rectangle {}");
        else if (modelData.type === "DockSite" || modelData.type === "DockPanel")
            component = Qt.createComponent("DockPanel {}");
    }
    if (!component)
        component = Qt.createComponent("DrButton {}");
    if (modelData.hwsOwnProperty('type'))
        delete modelData.type;

    if (component.status === Component.Ready) {
        var obj = component.createObject(parent, modelData);
        Utils.refreshObject(obj, modelData);
    }
}

function delayCall(delayMs, func) {
    var timer = Qt.createQmlObject("import QtQuick; Timer {}", mainWindow)
    timer.interval = delayMs
    timer.repeat = false
    timer.triggered.connect(function () {
        func()
        timer.destroy() // 清理定时器
    })
    timer.start()
}

function findObjectByName(parent, name) {
    // print("findObjectByName:", destObject.objectName)
    if (parent.objectName === name || parent.id === name)
        return parent;

    if (parent.children) {
        for (var i = 0; i < parent.children.length; i++) {
            var child = parent.children[i];
            var result = findObjectByName(child, name);
            if (result)
                return result;
        }
    }

    return null;
}

function getQmlTypeName(obj) {
    // 方法1：通过toString方法检查对象类型（适用于某些QML对象）
    if (obj.toString && obj.toString !== Object.prototype.toString) {
        var str = obj.toString();
        if (str.indexOf("_QML") !== 0)
            str = str.split("_QML")[0];
        if (str.indexOf("(0x") !== 0)
            str = str.split("(0x")[0];
        return str;
    }

    // 方法2：检查是否有特定的QML属性
    if (obj.metaObject && obj.metaObject.className) {
        return obj.metaObject.className;
    }

    // 方法3：通过对象的属性特征判断类型
    if (typeof obj === 'object') {
        // 根据QML对象特有的属性判断类型
        if ('width' in obj && 'height' in obj && !('text' in obj) && !('source' in obj)) {
            return 'Item';
        }
        if ('text' in obj && typeof obj.text === 'string') {
            return 'Text';
        }
        if ('color' in obj && 'border' in obj) {
            return 'Rectangle';
        }
        if ('clicked' in obj && typeof obj.clicked === 'object') {
            return 'Button';
        }
    }

    // 默认返回
    return 'QML Object';
}

function printObject(obj, level) {
    var indent = "  ".repeat(level || 0);
    var className = getQmlTypeName(obj)

    var str = indent + className + " ";
    if (obj.objectName)
        str += "name: " + obj.objectName + " ";
    if (obj.id)
        str += "id: " + vs + " ";

    if (obj.children && obj.children.length > 0)
        str += ", children number: " + obj.children.length;
    print(str)
    if (obj.children)
        for (var i = 0; i < obj.children.length; i++) {
            printObject(obj.children[i], level + 1);
        }
}

function getCallerInfo() {
    try {
        throw new Error();
    } catch (e) {
        const stack = e.stack || e.stacktrace || '';
        const stackLines = stack.split('\n');

        // 第0行是 Error，第1行是 getCallerInfo，第2行是实际调用者
        if (stackLines.length > 2) {
            let callerLine = stackLines[2].trim();
            if (callerLine.indexOf('@') > 0) {
                if (callerLine.startsWith('expression for '))
                    callerLine = callerLine.substring(15);
                callerLine = callerLine.split('@')[1] + " (" + callerLine.split('@')[0] + ")";
            } else if (callerLine.indexOf('@') === 0)
                callerLine = callerLine.substring(1);
            else
                console.log(`非期望的callerLine，请检查处理... >>> ${callerLine}`)
            return callerLine;
        }
        return 'Unknown location';
    }
}

function log(...args) {
    var location = getCallerInfo();
    mainWindow.addLog(args.join(" ") + " @" + location, "info")
    if (typeof DrApp !== 'undefined' && DrApp.logInQml)
        DrApp.logInQml(args.join(" "), location, "info");
}

function logInfo(...args) {
    var location = getCallerInfo();
    mainWindow.addLog(args.join(" ") + " @" + location, "info")
    if (typeof DrApp !== 'undefined' && DrApp.logInQml)
        DrApp.logInQml(args.join(" "), location, "info");
}

function logError(...args) {
    var location = getCallerInfo();
    mainWindow.addLog(args.join(" ") + " @" + location, "error")
    if (typeof DrApp !== 'undefined' && DrApp.logInQml)
        DrApp.logInQml(args.join(" "), location, "error");
}

function logWarning(...args) {
    var location = getCallerInfo();
    mainWindow.addLog(args.join(" ") + " @" + location, "warning")
    if (typeof DrApp !== 'undefined' && DrApp.logInQml)
        DrApp.logInQml(args.join(" "), location, "warning");
}

function logDebug(...args) {
    var location = getCallerInfo();
    mainWindow.addLog(args.join(" ") + " @" + location, "debug")
    if (typeof DrApp !== 'undefined' && DrApp.logInQml)
        DrApp.logInQml(args.join(" "), location, "debug");
}

function logCritical(...args) {
    var location = getCallerInfo();
    mainWindow.addLog(args.join(" ") + " @" + location, "critical")
    if (typeof DrApp !== 'undefined' && DrApp.logInQml)
        DrApp.logInQml(args.join(" "), location, "critical");
}

function logFatal(...args) {
    var location = getCallerInfo();
    mainWindow.addLog(args.join(" ") + " @" + location, "fatal")
    if (typeof DrApp !== 'undefined' && DrApp.logInQml)
        DrApp.logInQml(args.join(" "), location, "fatal");
}

function isImageFile(filePath) {
    var imageExtensions = ['.png', '.jpg', '.jpeg', '.gif', '.bmp', '.svg'];
    var lowerPath = filePath.toLowerCase();
    for (var i = 0; i < imageExtensions.length; i++) {
        if (lowerPath.endsWith(imageExtensions[i])) {
            return true;
        }
    }
    return false;
}

function imageFileExists(imagePath) {
    try {
        var testImage = Qt.createQmlObject("import QtQuick 2.0; Image {}", mainWindow);
        testImage.visible = false;
        testImage.source = imagePath;
        var exists = (testImage.status === Image.Ready || testImage.status === Image.Loading);
        testImage.destroy();
        return exists;
    } catch (e) {
        return false;
    }
}

function getDestImageFileName(fileName) {
    var fileNames = []
    if(fileName.indexOf("$") >= 0) {
        fileName = fileName.replace("${RES}", DrApp.getPath("app") + "res/");
    }
    if (fileName.indexOf(":") <= 0) {
        var destFileName = Qt.resolvedUrl(fileName)
        fileNames.push(destFileName)
        if (imageFileExists(destFileName))
            return destFileName

        var segs = destFileName.toString().split('/')
        if (segs.length >= 2)
            segs = segs.slice(0, 2)
        destFileName = segs.join('/') + "/resources/" + fileName;
        fileNames.push(destFileName)
        if (imageFileExists(destFileName))
            return destFileName

        if (DrApp !== undefined && DrApp.getPath) {
            destFileName = DrApp.getPath("app") + fileName;
            fileNames.push(destFileName)
            if (imageFileExists(destFileName))
                return destFileName
        }
    } else if (imageFileExists(fileName))
        return fileName
    logError("获取图片文件[", fileName, "]失败，以下图片文件均不存在：\n\t", fileNames.join("\n\t"));
    return ""
}

function parseConfigToTreeItems(configStr) {
    const lines = configStr.trim().split('\n').filter(line => line.trim() !== '');
    
    if (lines.length === 0) {
        return { "text": "", "items": [] };
    }
    
    // 解析所有行并记录缩进级别
    const parsedLines = lines.map(line => {
        const text = line.trim();
        const indent = line.search(/\S/);
        return { text, indent };
    });
    
    const root = { "text": parsedLines[0].text, "items": [] };
    const nodeStack = [{ node: root, indent: -1 }]; // 根节点缩进设为-1
    
    for (let i = 1; i < parsedLines.length; i++) {
        const { text, indent } = parsedLines[i];
        
        // 找到合适的父节点
        while (nodeStack.length > 1 && nodeStack[nodeStack.length - 1].indent >= indent) {
            nodeStack.pop();
        }
        
        const parent = nodeStack[nodeStack.length - 1].node;
        
        // 创建新节点
        const newNode = { "text": text };
        
        // 如果父节点没有 items 数组，则创建一个
        if (!parent.items) {
            parent.items = [];
        }
        
        parent.items.push(newNode);
        
        // 如果不是文件（根据扩展名判断），则推入栈中
        if (!text.includes('.')) {
            nodeStack.push({ node: newNode, indent: indent });
        }
    }
    
    return root;
}