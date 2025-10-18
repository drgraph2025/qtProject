#ifndef TTYPECONVERT_H
#define TTYPECONVERT_H

#include <QString>
#include "THelper.h"
class TTypeConvert
{
public:
    /** @brief QString转char *
     * @param str - 待转换的字符串
     * @param option - 选项范围[TOption::Convert_Std | TOption::Convert_UTF8 | TOption::Convert_Latin1]
     * @return 转换结果
     */
    static const char * String2char(const QString str, TOptions option = TOption::Convert_UTF8);
    /** @brief QString转int
     * @param str - 待转换的字符串
     * @param callerInfo - 调用处信息，一般在调用处使用 SOURCE_POS 宏
     * @note 如果转换失败，会输出错误处理，如果 callerInfo 不为空，则错误信息会包括 callerInfo
     * @return 转换结果
     */
    static long     String2Int(QString str, QString callerInfo = "");
    /** @brief QString转double
     * @param str - 待转换的字符串
     * @param callerInfo - 调用处信息，一般在调用处使用 SOURCE_POS 宏
     * @note 如果转换失败，会输出错误处理，如果 callerInfo 不为空，则错误信息会包括 callerInfo
     * @return 转换结果
     */
    static double   String2Double(QString str, QString callerInfo = "");
    /** @brief Double转QString
     * @param value - 待转换的浮点数
     * @param digitNumber - 结果中包括的最多小数位数
     * @return 转换得到的字符串
     */
    static QString  Double2String(double value, int digitNumber = 2);
    // /** @brief 整数转颜色值
    //  * @param value - 待转换的整数
    //  * @return 转换得到的颜色值
    //  */
    // static QColor Int2Color(unsigned int value);
    // /** @brief 颜色值转整数
    //  * @param value - 待转换的颜色值
    //  * @return 转换得到的整数
    //  */
    // static unsigned int Color2Int(QColor value);
    /** @brief 颜色转字符串
     * @param color - 待转换的颜色值
     * @return 转换得到的字符串
     */
    static QString Color2String(QColor color);
    /** @brief 字符串转颜色
     * @param value - 待转换的字符串
     * @return 转换得到的颜色值
     */
    static QColor String2Color(QString value);

    static QRectF Points2Rect(QPointF p0, QPointF p1);
    static QRectF Points2Rect(QPoint p0, QPoint p1);
};



#endif // TTYPECONVERT_H
