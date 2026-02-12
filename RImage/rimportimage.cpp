#include "rimportimage.hpp"

RImportImage::RImportImage(QWidget *parent) : QLabel(parent)
{
}

QRect RImportImage::GetChosenRect()
{
    CheckChosen(check_point1, check_point2);
    if(check_point1 == check_point2) return QRect(0, 0, origin_img->size().width()/img_rate, origin_img->size().height()/img_rate);
    return QRect(check_point1/img_rate, check_point2/img_rate);
}

void RImportImage::MatchSize(const QSize &p_size)
{
    origin_rate = 0.8/origin_img->width()*p_size.width();
    resize(origin_img->size()*origin_rate);
    move(QPoint(p_size.width()-width(), p_size.height()-height())/2);
    rate = 1;
}

void RImportImage::SetImage(QString rice_file_name, float noise_rate, const QSize& p_size)
{
    rice_mat = cv::imread(rice_file_name.toStdString(), 1);//读取图片
    img_rate = 1600.0/rice_mat.cols;
    cv::resize(rice_mat, rice_mat, cv::Size(rice_mat.cols*img_rate, rice_mat.rows*img_rate), 0, 0, cv::INTER_LINEAR);//图片限制大小
    if(origin_img != nullptr) delete origin_img;
    origin_img = ROpencvUtils::MatToQImage(rice_mat);
    origin_rate = 0.8/origin_img->width()*p_size.width();
    rate = 1;
    resize(origin_img->size()*origin_rate);
    move(QPoint(p_size.width()-width(), p_size.height()-height())/2);
    ROpencvUtils::DeNoise(rice_mat, noise_rate, denoise_img);
    ReSetChosen();
    update();
}

void RImportImage::ReDenoise(float noise_rate)
{
    ROpencvUtils::DeNoise(rice_mat, noise_rate, denoise_img);
    update();
}

void RImportImage::ScaleImg(int delta, QPoint mouse_pos)
{
    //坐标转换
    QPoint relative_pos = PosTransform(mouse_pos);
    if(!frameRect().contains(relative_pos)) return;

    //设置单步步长
    double single_step = 0.1;
    if(rate > 2.5) single_step = 0.3;

    if(delta > 0){  //放大
        rate += single_step;
        resize(size()/(rate-single_step)*rate);
        relative_pos = relative_pos/(rate-single_step)*rate;
    }else{  //缩小
        if(rate > rate_limit){   //缩小的限制范围
            rate -= single_step;
            resize(size()/(rate+single_step)*rate);
            relative_pos = relative_pos/(rate+single_step)*rate;
        }
    }
    //移动图片实现以鼠标为中心的缩放
    move(mouse_pos - relative_pos);
    update();

}

void RImportImage::CheckChosen(QPoint &p1, QPoint &p2)
{
    //p1左上，p2右下
    if(p1.x() < p2.x() && p1.y() < p2.y()) return;
    //p1左下，p2右上
    if(p1.x() < p2.x() && p1.y() > p2.y()) {
        int t = p1.y();
        p1.setY(p2.y());
        p2.setY(t);
        return;
    }
    //p2左上，p1右下
    if(p1.x() > p2.x() && p1.y() > p2.y()) {
        std::swap(p1, p2);
        return;
    }
    //p2左下，p1右上
    if(p1.x() > p2.x() && p1.y() < p2.y()) {
        int t = p1.y();
        p1.setY(p2.y());
        p2.setY(t);
        std::swap(p1, p2);
        return;
    }
}

void RImportImage::paintEvent(QPaintEvent *event)
{
    if(origin_img == nullptr || denoise_img == nullptr) return;
    Q_UNUSED(event);
    QPainter painter(this);



    if(show_origin_img)
        painter.drawPixmap(frameRect(),QPixmap::fromImage(origin_img->rgbSwapped()));
    else
        painter.drawPixmap(frameRect(),QPixmap::fromImage(denoise_img->rgbSwapped()));
    QColor shadowColor = QColor(0, 0, 0, 100);
    painter.fillRect(rect(), shadowColor);

    if(check_point1 != check_point2){

        QPoint p1 = check_point1, p2 = check_point2;
        CheckChosen(p1, p2);

        QRect select_rect(p1*rate*origin_rate, p2*rate*origin_rate);
        QRect select_rect_ori(p1, p2);

        select_rect &= frameRect();
        select_rect_ori &= origin_img->rect();

        if(show_origin_img)
            painter.drawPixmap(select_rect,QPixmap::fromImage(origin_img->rgbSwapped()).copy(select_rect_ori));
        else
            painter.drawPixmap(select_rect,QPixmap::fromImage(denoise_img->rgbSwapped()).copy(select_rect_ori));
    }

}

RImportImage::~RImportImage()
{
    delete origin_img;
    delete denoise_img;
}
