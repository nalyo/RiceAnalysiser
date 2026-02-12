#ifndef RIMPORTIMAGE_HPP
#define RIMPORTIMAGE_HPP

#include <QLabel>
#include <QPainter>

#include "RUtils/ropencvutils.h"
#include "RUtils/riceutils.h"


class RImportImage : public QLabel
{
    Q_OBJECT
public:
    explicit RImportImage(QWidget *parent = nullptr);
    ~RImportImage();
    void ScaleImg(int, QPoint);
    QPoint PosTransform(QPoint mouse_point){return mouse_point - pos();}
    void SetImage(QString, float, const QSize&);
    void SetCheckPoint1(QPoint cp1){check_point1 = PosTransform(cp1)/rate/origin_rate;}
    void SetCheckPoint2(QPoint cp2){check_point2 = PosTransform(cp2)/rate/origin_rate;}
    void CheckChosen(QPoint &p1, QPoint& p2);
    void ReSetChosen(){check_point1 = check_point2 = QPoint(0, 0);}
    QRect GetChosenRect();
    void ReDenoise(float noise_rate);
    void ShowOriginImage(bool v){show_origin_img = v;update();}
    void MatchSize(const QSize& p_size);

private:
    void paintEvent(QPaintEvent *) override;

    double rate = 1.0, rate_limit = 0.5, origin_rate, img_rate;
    QImage* origin_img = nullptr, *denoise_img = nullptr;
    IMGTYPE img_type;
    cv::Mat rice_mat;
    bool show_origin_img = false;
    QPoint check_point1, check_point2;
signals:

private slots:

};

#endif // RIMPORTIMAGE_HPP
