#include "myPainter.h"

// 静态成员变量初始化，实现自动注册
const int MyPainter::m_registration = MyPainter::registerMyPainterType();