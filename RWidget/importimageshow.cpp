#include "importimageshow.hpp"

ImportImageShow::ImportImageShow(QWidget *parent) : QWidget(parent),
    rimport_image(new RImportImage(this))
{
    QPalette pal(palette());
    pal.setColor(QPalette::Background, Qt::gray); //设置背景
    setAutoFillBackground(true);
    setPalette(pal);
    rimport_image->show();
}

void ImportImageShow::mousePressEvent(QMouseEvent *event)
{
    if(event->button() == Qt::RightButton)  //移动图片
    {
        right_mouse_press = true;
        mouse_offset_point = event->globalPos() - rimport_image->pos();
    }
    if(event->button() == Qt::LeftButton)   //开始选取范围
    {
        left_mouse_press = true;
        rimport_image->SetCheckPoint1(event->pos());
        rimport_image->SetCheckPoint2(event->pos());
        rimport_image->update();
    }
}

void ImportImageShow::mouseReleaseEvent(QMouseEvent *event)
{
    if(event->button() == Qt::RightButton)
    {
        right_mouse_press = false;
    }
    if(event->button() == Qt::LeftButton)   //结束选取范围
    {
        left_mouse_press = false;
        rimport_image->update();
    }
}

void ImportImageShow::mouseMoveEvent(QMouseEvent *event)
{
    if(right_mouse_press)
    {
        rimport_image->move(event->globalPos() - mouse_offset_point);
    }
    if(left_mouse_press)    //选取范围
    {
        rimport_image->SetCheckPoint2(event->pos());
        rimport_image->update();
    }
    //emit MouseMove((event->globalPos() - QWidget::mapToGlobal(imgs[cur_img]->pos()))/imgs[cur_img]->GetRate());
}

void ImportImageShow::wheelEvent(QWheelEvent *event)
{
    //缩放图片
    rimport_image->ScaleImg(event->delta(), event->pos());
    //img_shower->SetMousePos(mouse_pos);
    rimport_image->update();
//    emit MouseMove((event->globalPos() - QWidget::mapToGlobal(img->pos()))/img->GetRate());
}


void ImportImageShow::resizeEvent(QResizeEvent *event)
{
    Q_UNUSED(event);
    rimport_image->MatchSize(size());
}
