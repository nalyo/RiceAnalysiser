#ifndef RRECT_HPP
#define RRECT_HPP

#include <QRect>

class RRect : public QRect
{
public:
    explicit RRect();
    RRect(QRect r);
    RRect(int x, int y, int width, int height);
    RRect(const QPoint &topleft, const QSize &size);

    double GetRatio()const{return ratio;}
    void SetRatio(double ratio){this->ratio = ratio;}
    void SetRatio(const QSizeF& real){this->real = real;ratio = real.height()*1.0/height();}
    const QSizeF& GetReal(){return real;}

private:
    double ratio;
    QSizeF real;
};

#endif // RRECT_HPP
