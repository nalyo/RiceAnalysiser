#include "imagecontroller.hpp"

#include <QDebug>

ImageController::ImageController(int index, QString file_name, QWidget *parent) : QLabel(parent),
    exit_btn(new QPushButton(tr("×") ,this)),
    img_file_name(new QLabel(file_name ,this)),
    backgroud_color(Qt::gray)
{
    number = index;
    exit_btn->resize(30, 30);
    exit_btn->setMouseTracking(true);
    exit_btn->setStyleSheet("QPushButton{color:black;background:transparent;}QPushButton:hover{border-radius:15px;background:red;}");
    connect(exit_btn, &QPushButton::released, this, [=]{
        emit CloseImage(number);
    });
    img_file_name->resize(width()-30, height());
    setPalette(QPalette(Qt::gray));
    setAutoFillBackground(true);
}

void ImageController::MatchComponentSize()
{
    exit_btn->move(width()-30, 0);
    img_file_name->resize(width()-30, height());
}

void ImageController::SetActive(bool is_active)
{
    if(is_active)
    {
        backgroud_color = Qt::white;
    }else{
        backgroud_color = Qt::gray;
    }
    update();
}

void ImageController::mouseReleaseEvent(QMouseEvent *ev)
{
    Q_UNUSED(ev);
    if(ev->button() == Qt::LeftButton)
        emit MouseRelease(number);
}

void ImageController::paintEvent(QPaintEvent *e)
{
    Q_UNUSED(e);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setBrush(backgroud_color);
    painter.setPen(Qt::transparent);
    QRect rect = this->rect();
    rect.setWidth(rect.width() - 1);
    rect.setHeight(rect.height() - 1);
    // rect: 绘制区域  15：圆角弧度
    painter.drawRoundedRect(rect, 5, 5);

        //QWidget::paintEvent(event);
}
