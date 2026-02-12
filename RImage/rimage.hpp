#ifndef RIMAGE_HPP
#define RIMAGE_HPP

#include <QLabel>
#include <QPainter>

#include "RImage/rimagebase.hpp"

class RImage : public QLabel
{
    Q_OBJECT
public:
    explicit RImage(QWidget *parent = nullptr);
    void SetNowAnalysis(RImageBase* now_image);
    //void SetMousePos(QPoint mp){mouse_pos = mp-pos();}
    void ScaleImg(int, QPoint);
    void SetChosen(QPoint mouse_point, QVector<int>& limit_index);
    void SetEnableRice(QPoint mouse_point);
    void SetUnChosen(){is_point_chosen = false;}
    void MoveChosen(QPoint mouse_point);
    QPoint PosTransform(const QPoint& mouse_point){return mouse_point - pos();}
    void hide(){QLabel::hide();is_image_active = false;}
    void move(const QPoint& p){QLabel::move(p);now_image->move(p);}
    void SetTextSize(int ts){text_size = ts;}
    void MethodChange(bool cas){curve_acc_show = cas;straight_line_show = !cas;update();}
    void SetScaleLine(bool ss){set_scale = ss;}
    void SetScalePointFirst(const QPoint& sp1){scale_line[0] = PosTransform(sp1);}
    void SetScalePointSecond(const QPoint& sp2){scale_line[1] = PosTransform(sp2);}
    void SetImgPixelByScaleLine(){now_image->SetPixel(scale_line[0]/now_image->GetRate(), scale_line[1]/now_image->GetRate());}


private:

    void paintEvent(QPaintEvent *event)override;

    RImageBase* now_image = nullptr;
    bool is_point_chosen = false, is_image_active = false, curve_acc_show = true, straight_line_show = false, set_scale = false;
    QPoint chosen_point, scale_line[2];
    int text_size = 10;
signals:

};

#endif // RIMAGE_HPP
