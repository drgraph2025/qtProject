#include "DrGraphDefs.h"
#include "TTypeConvert.h"
#include "DrLog.h"
// #include <qvariant.h>
#include <qvectornd.h>

const char * TTypeConvert::String2char(const QString qStr, TOptions option) {
    CHECK_OPTION_RANGE(TOption::Convert_Std | TOption::Convert_UTF8 | TOption::Convert_Latin1);
    if(option & TOption::Convert_Std) {
        std::string str = qStr.toStdString();
        const char * result = str.c_str();
        return result;
    }
    if(option & TOption::Convert_UTF8) {
        QByteArray byteArray = qStr.toUtf8();
        char * result = byteArray.data();
        return result;
    }
    if(option & TOption::Convert_Latin1) {
        QByteArray byteArray = qStr.toLatin1();
        char * result = byteArray.data();
        return result;
    }
    drError("String2char时，未指定期望转换格式Option，返回空");
    return "";
}

long TTypeConvert::String2Int(QString str, QString callerInfo) {
    bool ok;
    long result = str.toInt(&ok);
    if(!ok) {
        if(callerInfo.length() == 0)
            drError(QString("字符串转化为整数 [String2Int('%1')] ").arg(str));
        else
            drError(QString("字符串转化为整数 [String2Int('%1')] 失败\n\t > 调用信息： %2").arg(str, callerInfo));
    }
    return result;
}

double TTypeConvert::String2Double(QString str, QString callerInfo) {
    bool ok;
    double result = str.toDouble(&ok);
    if(!ok) {
        if(callerInfo.length() == 0)
            drError(QString("字符串转化为浮点数 [String2Double('%1')] 失败").arg(str));
        else
            drError(QString("字符串转化为浮点数 [String2Double('%1')] 失败\n\t > 调用信息： %2").arg(str, callerInfo));
    }
    return result;
}
// Double转QString
QString TTypeConvert::Double2String(double value, int digitNumber) {
    QString fmt = FORMAT("%%%d.%df", digitNumber + 1, digitNumber);
    QString result = FORMAT(fmt, value);
    while(result.indexOf(".") != TOption::StringPos_NotFound && result.endsWith("0"))
        result.removeLast();
    return result;
}
// // 整数转颜色值
// QColor TTypeConvert::Int2Color(unsigned int value) {
//     int r = value % 256;
//     int g = (value >> 8) % 256;
//     int b = (value >> 16) % 256;
//     int a = (value >> 24) % 256;
//     if(a == 0)
//         a = 255;
//     QColor result(r, g, b, a);
//     return result;
// }
// // 颜色值转整数
// unsigned int TTypeConvert::Color2Int(QColor value) {
//     BYTE a = value.alpha();
//     BYTE g = value.green();
//     BYTE b = value.blue();
//     BYTE r = value.red();
//     unsigned int result = (a << 24) + (b << 16) + (g << 8) + r;
//     return result;
// }
// 颜色转字符串
QString TTypeConvert::Color2String(QColor color) {
    QString result = color.name();
    return result;
}
// 字符串转颜色
QColor TTypeConvert::String2Color(QString value) {
    return QColor();
}

QRectF TTypeConvert::Points2Rect(QPointF p0, QPointF p1)
{
    QRectF result;
    result.setLeft(std::min(p0.x(), p1.x()));
    result.setTop(std::min(p0.y(), p1.y()));
    result.setRight(std::max(p0.x(), p1.x()));
    result.setBottom(std::max(p0.y(), p1.y()));
    return result;
}

QRectF TTypeConvert::Points2Rect(QPoint p0, QPoint p1)
{
    QRectF result;
    result.setLeft(std::min(p0.x(), p1.x()));
    result.setTop(std::min(p0.y(), p1.y()));
    result.setRight(std::max(p0.x(), p1.x()));
    result.setBottom(std::max(p0.y(), p1.y()));
    return result;
}


