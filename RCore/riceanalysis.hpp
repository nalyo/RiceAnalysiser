#ifndef RICEANALYSIS_HPP
#define RICEANALYSIS_HPP

#include <QObject>
#include <QImage>

#include "rice.hpp"
#include "RUtils/ropencvutils.h"

class RiceAnalysis : public QObject
{
    Q_OBJECT
public:
    explicit RiceAnalysis(QString rice_file_name, QRect div_rect, float noise_rate, bool is_optimize_endpoint, QImage** imgs, QObject *parent = nullptr);
    ~RiceAnalysis();
    QVector<Rice*> &GetRices(){return rices;}
    QVector<bool> &GetRicesEnable(){return rices_enable;}
    int GetAccuracy(){return accuracy;}
    void SetAccuracy(int acc){accuracy = acc; acc_changed = true;}
    double GetEndpointRange(){return endpoint_range;}
    void SetEndpointRange(double er){endpoint_range = er;}
    void ReCalLengthAndWidth(const QVector<int>& limit_index);
    const QVector<double>& ExportLength(){return length;}
    const  QVector<double>& ExportWidth(){return width;}
    const QVector<double>& ExportLengthLine(){return length_line;}
    const QVector<double>& ExportWidthLine(){return width_line;}
    bool AccuracyChange(){return acc_changed;}
    const QRect& GetROI()const{return roi;}

private:
    QVector<Rice*> rices;
    QVector<bool> rices_enable;
    QVector<double> length, width, length_line, width_line;
    int avg_contour_points = 0, accuracy = 10;
    double endpoint_range = 0.2;
    bool acc_changed = false;
    QRect roi;

signals:

};

#endif // RICEANALYSIS_HPP
