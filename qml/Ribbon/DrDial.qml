import QtQuick
import QtQuick.Layouts
import QtQuick.Controls
import DrGraph
import "../Ribbon/utils.js" as Utils

Item {
    id: control
    objectName: '__DrDial__'
    
    // 公共属性
    property real value: 0
    property real minimumValue: 0
    property real maximumValue: 100
    property real stepSize: 1
    property bool enabled: true
    property bool wrapping: false
    property bool snapMode: false
    
    // 尺寸属性
    property int dialSize: 150
    
    // 刻度相关属性
    property int mainTickCount: 12              // 主刻度数量
    property int subTickCount: 4                // 每个主刻度之间的子刻度数量
    property double startAngle: -140            // 起始角度
    property double endAngle: 140               // 结束角度
    property bool showTicks: true               // 是否显示刻度
    property bool showLabels: true              // 是否显示标签
    property bool showValueAtCenter: false      // 是否在中心显示当前值
    
    // 颜色属性
    property color dialBackgroundColor: "#f0f0f0"
    property color dialHandleColor: "#0078d4"
    property color dialGrooveColor: "#c8c8c8"
    property color dialTextColor: "#333333"
    property color mainTickColor: "#333333"
    property color subTickColor: Qt.darker("#333333", 0.7)
    property color activeTickColor: "#0078d4"
    
    // 内部组件引用
    readonly property Dial __dial: __internalDial
    
    // 信号
    // 移除重复的 valueChanged 信号，避免与内部 Dial 组件的内置信号冲突
    signal pressedChanged(bool pressed)
    signal moved(real value)
    
    // 计算总角度范围
    readonly property real totalAngleRange: endAngle - startAngle
    
    // 内部Dial组件
    Dial {
        id: __internalDial
        anchors.centerIn: parent
        width: control.dialSize
        height: control.dialSize
        focus: control.focus
        
        // 绑定公共属性
        // 使用单向绑定避免循环引用
        stepSize: control.stepSize
        enabled: control.enabled
        snapMode: control.snapMode ? Dial.SnapAlways : Dial.NoSnap
        
        handle: null
        
        // 使用Canvas自定义绘制背景、刻度和指示器
        background: PaintBox {
            id: dialCanvas
            anchors.fill: parent
            rotation: 0  // 移除旋转，直接在代码中处理坐标系
            
            // 绘制函数
            onPaint: {
                var ctx = getContext("2d")
                ctx.reset()
                const centerX = width / 2
                const centerY = height / 2
                const outerRadius = width / 2 - 15
                const innerRadius = outerRadius - 15
                const subInnerRadius = outerRadius - 8
                const handleRadius = width * 0.15
                const valueRadius = outerRadius - 25
                
                // 1. 绘制背景圆圈
                ctx.beginPath()
                ctx.arc(centerX, centerY, outerRadius + 5, 0, Math.PI * 2)
                ctx.fillStyle = control.dialBackgroundColor
                ctx.fill()
                
                // 绘制外圈边框
                ctx.beginPath()
                ctx.arc(centerX, centerY, outerRadius + 5, 0, Math.PI * 2)
                ctx.strokeStyle = control.dialGrooveColor
                ctx.lineWidth = 1
                ctx.stroke()
                
                if (control.showTicks) {
                    // 2. 绘制子刻度
                    if (control.subTickCount > 0) {
                        ctx.strokeStyle = control.subTickColor
                        ctx.lineWidth = 1
                        const totalSubTicks = control.mainTickCount * control.subTickCount
                        
                        for (let i = 0; i <= totalSubTicks; i++) {
                            // 跳过主刻度位置
                            if (i % control.subTickCount === 0) continue
                            
                            const progress = i / totalSubTicks
                            const dialAngleDegrees = control.startAngle + control.totalAngleRange * progress
                            // 将控件角度映射到360度范围中的等效角度
                            const mappedTo360 = (dialAngleDegrees - control.startAngle) / control.totalAngleRange * 360
                            // 转换为弧度，确保与activeAngle计算方式一致
                            const angle = (mappedTo360 + 270) * Math.PI / 180
                            
                            ctx.beginPath()
                            ctx.moveTo(
                                centerX + subInnerRadius * Math.cos(angle),
                                centerY + subInnerRadius * Math.sin(angle)
                            )
                            ctx.lineTo(
                                centerX + outerRadius * Math.cos(angle),
                                centerY + outerRadius * Math.sin(angle)
                            )
                            ctx.stroke()
                        }
                    }
                    
                    // 3. 绘制主刻度和标签
                    ctx.strokeStyle = control.mainTickColor
                    ctx.lineWidth = 2
                    ctx.fillStyle = control.dialTextColor
                    ctx.font = Math.round(width * 0.05) + 'px Arial'
                    ctx.textAlign = "center"
                    ctx.textBaseline = "middle"
                    
                    for (let i = 0; i <= control.mainTickCount; i++) {
                        const progress = i / control.mainTickCount
                        const dialAngleDegrees = control.startAngle + control.totalAngleRange * progress
                        // 将控件角度映射到360度范围中的等效角度
                        const mappedTo360 = (dialAngleDegrees - control.startAngle) / control.totalAngleRange * 360
                        // 转换为弧度，确保与activeAngle计算方式一致
                        const angle = (mappedTo360 + 270) * Math.PI / 180
                        const labelValue = control.minimumValue + (control.maximumValue - control.minimumValue) * progress
                        
                        // 绘制主刻度线
                        ctx.beginPath()
                        ctx.moveTo(
                            centerX + innerRadius * Math.cos(angle),
                            centerY + innerRadius * Math.sin(angle)
                        )
                        ctx.lineTo(
                            centerX + outerRadius * Math.cos(angle),
                            centerY + outerRadius * Math.sin(angle)
                        )
                        ctx.stroke()
                        
                        // 绘制标签
                        if (control.showLabels) {
                            ctx.save()
                            ctx.translate(
                                centerX + valueRadius * Math.cos(angle),
                                centerY + valueRadius * Math.sin(angle)
                            )
                            ctx.rotate(angle + Math.PI/2)
                            ctx.fillText(Math.round(labelValue).toString(), 0, 0)
                            ctx.restore()
                        }
                    }
                }
                
                // 4. 绘制当前值指示器（更细的指示线）
                const valueProgress = (control.value - control.minimumValue) / (control.maximumValue - control.minimumValue)
                // 计算在控件角度范围内的角度值（度数）
                const dialAngleDegrees = control.startAngle + control.totalAngleRange * valueProgress
                
                // 将控件角度范围转换为360度坐标系中的角度
                // 控件的角度范围通常是从-140度到140度
                // 我们需要将其映射到时钟式坐标系（0度向上，顺时针增加）
                // 首先，将控件角度映射到360度范围中的等效角度
                // 控件的总角度范围是280度，我们需要将其映射到360度
                const mappedTo360 = (dialAngleDegrees - control.startAngle) / control.totalAngleRange * 360
                
                // 现在转换为弧度，注意Math.cos和Math.sin使用的是数学坐标系（0度向右，逆时针增加）
                // 我们需要转换为合适的角度以确保刻度起点正确且与鼠标操作一致
                const activeAngle = (mappedTo360 + 270) * Math.PI / 180
                
                ctx.strokeStyle = control.activeTickColor
                ctx.lineWidth = 3
                ctx.beginPath()
                ctx.moveTo(
                    centerX + innerRadius * 0.8 * Math.cos(activeAngle),
                    centerY + innerRadius * 0.8 * Math.sin(activeAngle)
                )
                ctx.lineTo(
                    centerX + outerRadius * 1.1 * Math.cos(activeAngle),
                    centerY + outerRadius * 1.1 * Math.sin(activeAngle)
                )
                ctx.stroke()
                
                // 5. 绘制手柄
                ctx.beginPath()
                ctx.arc(
                    centerX + outerRadius * 0.6 * Math.cos(activeAngle),
                    centerY + outerRadius * 0.6 * Math.sin(activeAngle),
                    handleRadius,
                    0,
                    Math.PI * 2
                )
                ctx.fillStyle = control.dialHandleColor
                ctx.fill()
                
                // 手柄边框
                ctx.strokeStyle = Qt.lighter(control.dialHandleColor, 0.8)
                ctx.lineWidth = 2
                ctx.stroke()
                
                // 6. 在中心显示当前值
                if (control.showValueAtCenter) {
                    ctx.fillStyle = control.dialTextColor
                    ctx.font = Math.round(width * 0.12) + 'px Arial'
                    ctx.textAlign = "center"
                    ctx.textBaseline = "middle"
                    ctx.fillText(Math.round(__internalDial.value).toString(), centerX, centerY)
                }
            }
            
            // 当值变化时重新绘制
            // Connections {
            //     target: __internalDial
            //     function onValueChanged() {
            //         dialCanvas.requestPaint()
            //     }
            // }
        }
        
        // // 事件处理
        // onValueChanged: {
        //     // 只有当值真正发生变化时才更新control.value，避免循环引用
        //     if(Math.abs(control.value - value) > 0.001) {
        //         control.value = value
        //     }
        //     // 移除对已删除信号的调用
        // }
        
        // 在组件加载时设置初始值
        Component.onCompleted: {
            __internalDial.value = control.value
        }
        
        // 监控control.value的变化，同步更新内部值
        Connections {
            target: control
            function onValueChanged() {
                // 只有当值真正不同时才更新，避免循环引用
                if(Math.abs(__internalDial.value - control.value) > 0.001) {
                    __internalDial.value = control.value
                    dialCanvas.requestPaint()
                }
            }
        }
        
        
        onPressedChanged: {
            control.pressedChanged(pressed)
        }
        
        
        onMoved: {
            control.moved(value)
        }
        
        // 键盘事件处理
        Keys.onPressed: {
            const step = event.modifiers & Qt.ShiftModifier ? 10 : control.stepSize
            let newValue = __internalDial.value
            switch(event.key) {
            case Qt.Key_Up:
            case Qt.Key_Right:
                newValue = Math.min(newValue + step, control.maximumValue)
                break
            case Qt.Key_Down:
            case Qt.Key_Left:
                newValue = Math.max(newValue - step, control.minimumValue)
                break
            case Qt.Key_Home:
                newValue = control.minimumValue
                break
            case Qt.Key_End:
                newValue = control.maximumValue
                break
            }
            // 确保值在范围内
            __internalDial.value = Math.max(Math.min(newValue, control.maximumValue), control.minimumValue)
        }
    }
    
    // 鼠标交互处理 - 添加完整的鼠标点击和拖动支持
    MouseArea {
        anchors.fill: parent
        acceptedButtons: Qt.AllButtons  // 接受所有按钮事件
        hoverEnabled: true
        drag.target: null  // 不需要拖动目标，我们会手动计算值
        z: 10  // 确保MouseArea在最上层，能够捕获所有鼠标事件
        
        // 计算点击位置对应的dial值
        function calculateValueFromPosition(mouseX, mouseY) {
            // 使用MouseArea自己的位置计算，不依赖__internalDial的位置
            const centerX = width / 2
            const centerY = height / 2
            
            // 计算相对于中心的坐标
            const relX = mouseX - centerX
            const relY = mouseY - centerY
            
            // 计算角度（弧度）
            // Math.atan2返回的是弧度值，范围是[-π, π]
            // 注意：在计算机图形学中，Y轴通常向下为正，这会影响角度计算
            let angleRad = Math.atan2(relY, relX)
            
            // 转换为度数，范围变为[-180, 180]
            let angleDeg = angleRad * 180 / Math.PI
            
            // 将角度转换为时钟式坐标系（0度向上，顺时针增加）
            // 首先将-180到180的范围转换为0到360
            if (angleDeg < 0) angleDeg += 360
            
            // 然后将0度向右转换为0度向上，调整方向以确保鼠标移动与手柄方向一致
            // 添加180度偏移以解决手柄位置与鼠标位置相差180度的问题
            angleDeg = (angleDeg + 90) % 360
            
            // 现在我们有了0度向上，顺时针增加的角度（0-360度）
            
            // 计算控件的角度范围映射
            // 通常control.startAngle为-140，control.totalAngleRange为280
            // 这表示控件的有效角度范围是从-140度到140度
            
            // 将360度映射到控件的角度范围
            // 首先将0-360度映射到0-1的归一化值
            const normalizedAngle = angleDeg / 360
            
            // 计算在控件角度范围内的角度值
            let dialAngle = control.startAngle + normalizedAngle * control.totalAngleRange
            
            // 计算对应的值
            const valueRange = control.maximumValue - control.minimumValue
            // 计算进度值（0-1）
            const progress = Math.max(0, Math.min(1, (dialAngle - control.startAngle) / control.totalAngleRange))
            
            // 计算基础值
            let value = control.minimumValue + progress * valueRange
            
            // 应用步进模式
            if (control.snapMode && control.stepSize > 0) {
                value = Math.round(value / control.stepSize) * control.stepSize
            }
            
            // 最后确保值在有效范围内
            return Math.max(control.minimumValue, Math.min(control.maximumValue, value))
        }
        
        // 鼠标按下事件
        onPressed: {
            if (!control.enabled) return
            // 直接更新control的值，让它内部的绑定处理更新__internalDial
            control.value = calculateValueFromPosition(mouseX, mouseY)
        }
        
        // 鼠标拖动事件
        onPositionChanged: {
            if (!pressed || !control.enabled) return
            // 直接更新control的值
            control.value = calculateValueFromPosition(mouseX, mouseY)
        }
        
        // 鼠标滚轮事件
        onWheel: {
            if (!control.enabled) return
            
            // 根据修饰键调整步长
            let step = control.stepSize
            if (wheel.modifiers & Qt.ControlModifier) {
                step = control.stepSize * 0.1  // 精细调节
            } else if (wheel.modifiers & Qt.ShiftModifier) {
                step = control.stepSize * 5    // 快速调节
            }
            
            // 计算新值并确保在范围内
            let newValue = control.value + (wheel.angleDelta.y > 0 ? step : -step)
            control.value = Math.max(Math.min(newValue, control.maximumValue), control.minimumValue)
            wheel.accepted = true  // 阻止事件继续传递
        }
    }
    
    // 外部值显示文本（底部显示）
    Text {
        id: bottomValueText
        anchors.top: __internalDial.bottom
        anchors.topMargin: 10
        anchors.horizontalCenter: __internalDial.horizontalCenter
        text: Math.round(control.value).toString()
        color: control.dialTextColor
        font.family: "Arial"
        font.pixelSize: 14
        visible: !control.showValueAtCenter  // 不与中心显示冲突
    }
    
    // 焦点指示器
    Rectangle {
        anchors.fill: __internalDial
        border.color: __internalDial.activeFocus ? control.dialHandleColor : "transparent"
        border.width: 2
        radius: width / 2
        color: "transparent"
    }
    
    // 组件大小调整
    implicitWidth: dialSize
    implicitHeight: (!control.showValueAtCenter) ? dialSize + 40 : dialSize
}
