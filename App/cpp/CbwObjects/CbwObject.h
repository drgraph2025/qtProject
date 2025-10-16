#ifndef CBW_OBJECT_H
#define CBW_OBJECT_H
#include <QObject>

class TCbwObject : public QObject { 
    Q_OBJECT
public:
    TCbwObject();
    ~TCbwObject();
};

#endif