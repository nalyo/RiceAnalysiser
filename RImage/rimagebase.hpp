#ifndef RIMAGEBASE_HPP
#define RIMAGEBASE_HPP

#include <QWidget>

#include "RCore/riceanalysis.hpp"
#include "RCore/rsetting.hpp"

class RImageBase : public QObject
{
    Q_OBJECT
public:
    explicit RImageBase(QString rice_file_name, QRect div_rect, float noise_rate, bool is_optimize_endpoint, QWidget *parent = nullptr);
    ~RImageBase();
    RiceAnalysis* GetRiceAnalysis(){return riceanalysis;}
    QVector<Rice*>& GetRices(){return riceanalysis->GetRices();}
    QVector<bool> &GetRicesEnable(){return riceanalysis->GetRicesEnable();}
    double GetRate(){return rate;}
    void SetRate(double r){rate = r;}
    double GetRateLimit(){return rate_limit;}
    QSize GetNowSize(){return imgs[ORI]->size()*rate;}
    QImage* GetImg(IMGTYPE imgtype){return imgs[imgtype];}
    QPoint NowPos(){return pos;}
    void move(QPoint pos){this->pos = pos;}
    QVector<double> ExportLength(){return riceanalysis->ExportLength();}
    QVector<double> ExportWidth(){return riceanalysis->ExportWidth();}
    QVector<double> ExportLengthLine(){return riceanalysis->ExportLengthLine();}
    QVector<double> ExportWidthLine(){return riceanalysis->ExportWidthLine();}
    void ReCalLengthAndWidth(const QVector<int>& limit_index){riceanalysis->ReCalLengthAndWidth(limit_index);}
    RSetting GetSetting();
    void SetSetting(const RSetting&);
    IMGTYPE GetImageType(){return img_type;}
    void SetImageType(IMGTYPE it){img_type = it;}
    void SetPixel(const QPoint& sp1, const QPoint& sp2);
    void SetPixel(int p){pixel = p;}
    int GetPixel()const{return pixel;}
    const QPoint* GetScaleLine()const{return scale_line;}
    void SetScaleLine(const QPoint* sl){scale_line[0] = sl[0];scale_line[1] = sl[1];}
    void SetRealLength(double rl);
    double GetRealLength()const{return real_length;}
    double GetMMeterPerPixel(){return real_length / pixel;}

private:
    RiceAnalysis* riceanalysis;
    QImage* imgs[4];
    double rate = 1.0, rate_limit, real_length = 10;
    QPoint pos, scale_line[2];
    IMGTYPE img_type = CONTOUR;
    int pixel = 1;

signals:

};

#endif // RIMAGEBASE_HPP
