#ifndef META_UNIT_H
#define META_UNIT_H
#include <QObject>
#include <QVector>
#include "cpp/DrGraphDefs.h"
#include "App/Cpp/CbwObjects/CbwObject.h"

class TTwoPointMeta : public TCbwObject {
    Q_OBJECT
public:
    TTwoPointMeta();
    ~TTwoPointMeta();
};

class TLine : public TTwoPointMeta {
    Q_OBJECT
public:
    TLine();
    ~TLine();

    virtual void DoPaint(QPainter *painter);
};

#endif