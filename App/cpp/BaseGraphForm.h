#ifndef BASE_GRAPH_FORM_H
#define BASE_GRAPH_FORM_H
#include <QObject>
#include "DrMacros.h"
#include "PaintBox.h"

class TBaseGraphForm : public QObject
{
    Q_OBJECT

    PROPERTY_M_rw(QObject *, TabButton);
    PROPERTY_M_rw(PaintBox *, Paintbox);
public:
    TBaseGraphForm(QObject *parent = nullptr);
    ~TBaseGraphForm();
};

#endif
