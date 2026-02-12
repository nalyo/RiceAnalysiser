#include "rrect.hpp"

RRect::RRect() : QRect()
{
    this->real = QSizeF(1, 1);
    this->ratio = 1.0/height();
}

RRect::RRect(QRect r) : QRect(r)
{
    this->real = QSizeF(1, 1);
    this->ratio = 1.0/height();
}

RRect::RRect(int x, int y, int width, int height) : QRect(x, y, width, height)
{
    this->real = QSizeF(1, 1);
    this->ratio = 1.0/this->height();
}
RRect::RRect(const QPoint &topleft, const QSize &size) : QRect(topleft, size)
{
    this->real = QSizeF(1, 1);
    this->ratio = 1.0/height();
}
