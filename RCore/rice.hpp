#ifndef RICE_HPP
#define RICE_HPP

#include "RUtils/riceutils.h"

#include <QObject>
#include <QPoint>
#include <QVector>
#include <QQueue>

using namespace std;

class Rice : public QObject
{
    Q_OBJECT
public:
    explicit Rice(vector<cv::Point>& contour, bool op_endpoint, int accuracy, QObject *parent = nullptr);
    ~Rice();

    QPoint* GetEndPoint(){return endpoint;}
    QPoint* GetWidthPoint(){return width_points;}
    QPoint* GetWidthLineP(){return vertical_line;}
    QPoint* GetWidthLinePoint(){return vertical_point;}
    QVector<QPoint>& GetContours(){return contour_points;}
    QVector<QPoint>& GetLengthP(){return length_points;}
    int* GetEndPointIndex(){return endpoint_index;}
    double GetLength(){return length;}
    double GetWidth(){return width;}
    double GetLengthLine(){return length_line;}
    double GetWidthLine(){return width_line;}
    void CalLength(int accuracy);
    void CalLengthLine();
    void CalWidth();
    void CalWidthLine();

    QVector<QPoint>& GetCP1(){return cp1;}
    QVector<QPoint>& GetCP2(){return cp2;}
    QVector<QPoint*>& GetLengthVerticalLine(){return length_vertical_lines;}
    QVector<QPoint*>& GetWidthVerticalLine(){return width_vertical_lines;}

private:
    QVector<QPoint> contour_points, length_points;
    QVector<QPoint> cp1, cp2, length_vertical_points;
    QVector<QPoint*> length_vertical_lines, width_vertical_lines;
    QPoint width_points[2], endpoint[2], vertical_line[2], vertical_point[2];
    int endpoint_index[2];
    double length, width, length_line, width_line;
signals:

};

#endif // RICE_HPP
