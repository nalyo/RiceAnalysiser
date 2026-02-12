#ifndef IMPORTIMAGESHOW_HPP
#define IMPORTIMAGESHOW_HPP

#include <QWidget>
#include <QMouseEvent>

#include "RImage/rimportimage.hpp"

class ImportImageShow : public QWidget
{
    Q_OBJECT
public:
    explicit ImportImageShow(QWidget *parent = nullptr);
    void SetImage(QString rfn, float noise){rimport_image->SetImage(rfn, noise, size());}
    QRect GetChosenRect(){return rimport_image->GetChosenRect();}
    void ReDenoise(float denoise_rate){rimport_image->ReDenoise(denoise_rate);}
    void ShowOriginImage(bool v){rimport_image->ShowOriginImage(v);}

private:
    void wheelEvent(QWheelEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

    bool left_mouse_press = false, right_mouse_press = false;
    QPoint mouse_offset_point;

    RImportImage* rimport_image;

signals:

};

#endif // IMPORTIMAGESHOW_HPP
