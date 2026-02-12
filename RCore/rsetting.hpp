#ifndef RSETTING_HPP
#define RSETTING_HPP

#include <QPoint>
#include <QSize>

#include "RUtils/ropencvutils.h"

class RSetting
{
//    Q_OBJECT
public:
    explicit RSetting();
    double GetRate()const{return rate;}
    void SetRate(double r){rate = r;}
    double GetRateLimit()const{return rate_limit;}
    void SetRateLimit(double rl){rate_limit = rl;}
    int GetAccuracy()const{return accuracy;}
    void SetAccuracy(int acc){accuracy = acc;}
    QPoint Pos()const{ return pos;}
    void Move(QPoint p){pos = p;}
    double GetEndPointRange()const{return endpoint_range;}
    void SetEndPointRange(double epr){endpoint_range = epr;}
    IMGTYPE GetImageType()const{return img_type;}
    void SetImageType(const IMGTYPE& it){img_type = it;}
    int GetPixel()const{return pixel;}
    void SetPixel(int p){pixel = p;}
    double GetRealLength()const{return real_length;}
    void SetRealLength(double rl){real_length = rl;}

private:

    double rate = 1.0, rate_limit, endpoint_range = 0.2, real_length = 1;
    QPoint pos;
    int accuracy = 10, pixel = 1;
    IMGTYPE img_type = CONTOUR;

};

#endif // RSETTING_HPP
