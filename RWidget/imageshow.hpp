#ifndef IMAGESHOW_HPP
#define IMAGESHOW_HPP

#include <QWidget>
#include <QFileInfo>
#include <QMouseEvent>

#include "RImage/rimage.hpp"
#include "RWidget/imagecontrollers.hpp"

class ImageShow : public QWidget
{
    Q_OBJECT
public:
    explicit ImageShow(QWidget *parent = nullptr);

    void AddImage(QFileInfo rice_pic, QRect div_rect, float noise_rate, bool is_optimize_endpoint);
    void FreshImageShow();
    bool IsImageActive(){return cur_img != -1;}
    RImageBase* GetNowImage(){return imgs[cur_img];}
    void grabImage(QString);
    void MethodChange(bool cas){img_shower->MethodChange(cas);}
    void SetScale(){set_scale = true;}
    void ImageUpdate(){img_shower->update();}

private:
    void wheelEvent(QWheelEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

    bool left_mouse_press = false, right_mouse_press = false, set_scale = false;
    QPoint mouse_offset_point;

    QVector<RImageBase*> imgs;
    QVector<int> limit_point_index;
    RImage* img_shower;
    int cur_img = -1;
    ImageControllers* img_controllers;

signals:
    void SendLogInfo(QString, INFOTYPE);
    void SettingChange(RSetting);
    void ImageTypeChange(IMGTYPE);
private slots:
    void ChangeImgType(int);
    void ReCalLengthAndWidth();
    void ChangeAccuracy(int);
    void CurImageChange(int);
    void CloseImage(int);
    void EndpointRangeChange(int);
    void ReCalEndpoint();
};

#endif // IMAGESHOW_HPP
