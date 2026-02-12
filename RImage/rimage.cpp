#include "rimage.hpp"

RImage::RImage(QWidget *parent) : QLabel(parent)
{
    setMouseTracking(true);
}

void RImage::SetNowAnalysis(RImageBase* now_image)  //设置目标图片
{
    this->now_image = now_image;
    resize(now_image->GetNowSize());
    move(now_image->NowPos());
    show();
    is_image_active = true;
}

void RImage::ScaleImg(int delta, QPoint mouse_pos)  //缩放图片（以鼠标为中心）
{
    //坐标转换（父窗口坐标转化为this窗口坐标）
    QPoint relative_pos = PosTransform(mouse_pos);
    if(!frameRect().contains(relative_pos)) return;

    //设置单步步长
    double single_step = 0.1;
    if(now_image->GetRate() > 2.5) single_step = 0.3;

    if(delta > 0){  //放大
        now_image->SetRate(now_image->GetRate()+single_step);
        resize(size()/(now_image->GetRate()-single_step)*now_image->GetRate());
        relative_pos = relative_pos/(now_image->GetRate()-single_step)*now_image->GetRate();
    }else{  //缩小
        if(now_image->GetRate() > now_image->GetRateLimit()){   //缩小的限制范围
            now_image->SetRate(now_image->GetRate()-single_step);
            resize(size()/(now_image->GetRate()+single_step)*now_image->GetRate());
            relative_pos = relative_pos/(now_image->GetRate()+single_step)*now_image->GetRate();
        }
    }
    //移动图片实现以鼠标为中心的缩放
    move(mouse_pos - relative_pos);
    update();

}

void RImage::SetChosen(QPoint mouse_point, QVector<int>& limit_index)  //设置选中点
{
    //坐标转换（父窗口坐标转化为this窗口坐标）
    QPoint relative_pos = PosTransform(mouse_point);
    QVector<Rice*>& rices = now_image->GetRices();
    for(int i=0;i<rices.size();i++){
        for(int j=0;j<2;j++){
            if(RiceUtils::Distance(rices[i]->GetEndPoint()[j], relative_pos/now_image->GetRate()) < 5){ //循环判定鼠标点击处半径范围为5的圆内最近点
                //若判定有该点，记录第i粒米的第j个端点
                is_point_chosen = true;
                chosen_point = QPoint(i, j);
                //记录被修改的点
                if(!limit_index.contains(chosen_point.rx()))
                    limit_index.append(chosen_point.rx());
            }
        }
    }

}

void RImage::SetEnableRice(QPoint mouse_point)
{
    QPoint relative_pos = PosTransform(mouse_point);
    QVector<Rice*>& rices = now_image->GetRices();
    for(int i=0;i<rices.size();i++){
        for(int j=0;j<2;j++){
            if(RiceUtils::Distance(rices[i]->GetEndPoint()[j]*now_image->GetRate() - QPoint(20, 0)*log(now_image->GetRate()+2), relative_pos) < 15){ //循环判定鼠标点击处半径范围为5的圆内最近点
                //若有该标签，则使该米粒不可见
                now_image->GetRicesEnable()[i] = !now_image->GetRicesEnable()[i];
            }
        }
    }
}

void RImage::MoveChosen(QPoint mouse_point){    //移动选中点
    if(!is_point_chosen) return;
    //坐标转换（父窗口坐标转化为this窗口坐标）
    QPoint relative_pos = PosTransform(mouse_point);
    Rice* rice = now_image->GetRices()[chosen_point.rx()];
    QPoint short_point;
    double dis = INT_MAX;
    for(int i=0;i<rice->GetContours().size();i++)
    {
        //循环判定鼠标到轮廓点集的最近距离点
        double dis_t = RiceUtils::Distance(relative_pos/now_image->GetRate(), rice->GetContours()[i]);
        if(dis_t < dis)
        {
            short_point = QPoint(chosen_point.rx(), i);
            dis = dis_t;
        }
    }
    //记录修改后的端点
    rice->GetEndPoint()[chosen_point.ry()] = rice->GetContours()[short_point.ry()];
    rice->GetEndPointIndex()[chosen_point.ry()] = short_point.ry();
}

void RImage::paintEvent(QPaintEvent *event)
{
    //若当前无图片，不执行paint
    if(!is_image_active) return;
    Q_UNUSED(event);
    QPainter painter(this);
    //绘制要求类型的图片
    painter.drawPixmap(frameRect(),QPixmap::fromImage(*now_image->GetImg(now_image->GetImageType())));
    painter.setRenderHint(QPainter::Antialiasing,true);

    QFont font("宋体", 10*log(now_image->GetRate()+2), QFont::Bold, true);
    painter.setFont(font);
    //红笔
    QPen red_pen(Qt::red,5*log(now_image->GetRate()+2),Qt::DashDotDotLine,Qt::RoundCap);
    //蓝笔
    QPen blue_pen(Qt::blue,2*log(now_image->GetRate()+2),Qt::SolidLine,Qt::RoundCap);
    //绿笔
    QPen green_pen(Qt::green,2*log(now_image->GetRate()+1),Qt::SolidLine,Qt::RoundCap);

    QPen text_red_pen(Qt::red,3*log(now_image->GetRate()+2),Qt::SolidLine,Qt::RoundCap);
    QPen text_green_pen(Qt::green,3*log(now_image->GetRate()+2),Qt::SolidLine,Qt::RoundCap);

    QVector<Rice*>& rices = now_image->GetRices();

    QVector<bool>& rices_enable = now_image->GetRicesEnable();

    painter.setPen(green_pen);

    if(set_scale) {
        painter.drawLine(scale_line[0], scale_line[1]);
    }

    painter.drawLine(now_image->GetScaleLine()[0]*now_image->GetRate(), now_image->GetScaleLine()[1]*now_image->GetRate());
    QPoint text_offset = now_image->GetScaleLine()[0];
    text_offset.setY(text_offset.y() + font.pixelSize());
    painter.drawText(text_offset * now_image->GetRate(), "10mm");

    for(int i=0;i<rices.size();i++){
        if(!rices_enable[i]) continue;
        QPoint* endpoint = rices[i]->GetEndPoint(), *width_points = rices[i]->GetWidthPoint();
        QVector<QPoint>& length_points = rices[i]->GetLengthP();
//        QVector<QPoint*>& width_vertical_line = rices[i]->GetWidthVerticalLine();

        if(straight_line_show){
            painter.setPen(blue_pen);
            painter.drawLine(endpoint[0]*now_image->GetRate(), endpoint[1]*now_image->GetRate());
            painter.drawLine(rices[i]->GetWidthLineP()[0]*now_image->GetRate(), rices[i]->GetWidthLineP()[1]*now_image->GetRate());
            painter.setPen(green_pen);
        }

        if(curve_acc_show){
            //绘制长度线，宽度线
            painter.setPen(green_pen);
            painter.drawLine(endpoint[0]*now_image->GetRate(), length_points[0]*now_image->GetRate());
            for(int j=0;j<length_points.size()-1;j++)
            {
                painter.drawLine(length_points[j]*now_image->GetRate(), length_points[j+1]*now_image->GetRate());
            }
            painter.drawLine(length_points[length_points.size()-1]*now_image->GetRate(), endpoint[1]*now_image->GetRate());
//            painter.setPen(green_pen);
//            for(int j=0;j<width_vertical_line.size();j++)
//            {
//                painter.drawLine(width_vertical_line[j][0]*now_image->GetRate(), width_vertical_line[j][1]*now_image->GetRate());
//            }
//            painter.setPen(QPen(Qt::red,2*log(now_image->GetRate()+1),Qt::SolidLine,Qt::RoundCap));
            //painter.drawLine(endpoint[0]*now_image->GetRate(), endpoint[1]*now_image->GetRate());
            painter.drawLine(width_points[0]*now_image->GetRate(), width_points[1]*now_image->GetRate());
        }
    }

//    painter.setPen(green_pen);
//    //长度垂直线
//    for(int i=0;i<rices.size();i++){
//        QVector<QPoint*>& length_vertical_line = rices[i]->GetLengthVerticalLine();
//        for(int i=0;i<length_vertical_line.size();i++){
//            painter.drawLine(length_vertical_line[i][0]*now_image->GetRate(), length_vertical_line[i][1]*now_image->GetRate());
//        }
//    }

//    //长度点
//    painter.setPen(red_pen);
//    for(int i=0;i<rices.size();i++){

//        QVector<QPoint>& length_points = rices[i]->GetLengthP();
//        for(int j=0;j<length_points.size();j++)
//        {
//            painter.drawPoint(length_points[j]*now_image->GetRate());
//        }
//    }

//    for(int i=0;i<rices.size();i++)
//    {
//        QPoint center(0, 0);
//        QVector<QPoint>& rc = rices[i]->GetContours();
//        for(int i=0;i<rc.size();i++)
//        {
//            //painter.setPen(QPen(QColor(255, 0, 255*(i*1.0/rc.size())), 3*log(now_image->GetRate()+2),Qt::SolidLine,Qt::RoundCap));
//            //painter.drawPoint(rc[i]*now_image->GetRate());
//            if(i%10 == 0)
//                painter.drawText(rc[i]*now_image->GetRate(), QString::number(i));
//            center += rc[i];
//        }
//        painter.drawPoint(center/rc.size()*now_image->GetRate());
//    }



    //绘制端点与标签
    for(int i=0;i<rices.size();i++)
    {
        painter.setFont(QFont("宋体", text_size*log(now_image->GetRate()+2), QFont::Bold, true));
        QPoint* endpoint = rices[i]->GetEndPoint();
        //显示该粒则标签为绿色，否则为红色
        if(!rices_enable[i]){
            painter.setPen(text_red_pen);
        }else{
            painter.setPen(text_green_pen);
        }
        if(endpoint[0].x() < endpoint[1].x()){
            painter.drawText(endpoint[0]*now_image->GetRate() - QPoint(20*(text_size*1.0/10), 0)*log(now_image->GetRate()+2), tr(QString::number(i+1).toUtf8()));
//            painter.drawText(endpoint[0]*now_image->GetRate() - QPoint(20*(text_size*1.0/10), 0)*log(now_image->GetRate()+2), "A");
//            painter.drawText(endpoint[1]*now_image->GetRate() + QPoint(20*(text_size*1.0/10), 0)*log(now_image->GetRate()+2), "B");
        }else{
            painter.drawText(endpoint[1]*now_image->GetRate() - QPoint(20*(text_size*1.0/10), 0)*log(now_image->GetRate()+2), tr(QString::number(i+1).toUtf8()));
//            painter.drawText(endpoint[1]*now_image->GetRate() - QPoint(20*(text_size*1.0/10), 0)*log(now_image->GetRate()+2), "A");
//            painter.drawText(endpoint[0]*now_image->GetRate() + QPoint(20*(text_size*1.0/10), 0)*log(now_image->GetRate()+2), "B");
        }
            //若不显示该粒，则仅显示标号
        if(!rices_enable[i]) continue;

        painter.setFont(QFont("宋体", 5*log(now_image->GetRate()+2), QFont::Bold, true));
//        painter.setFont(font);
        for(int j=0;j<2;j++){
            if(is_point_chosen && chosen_point == QPoint(i, j)){    //若为选中点，设置笔刷为蓝色
                painter.setPen(blue_pen);
            }else{  //否则为红色
                painter.setPen(red_pen);
            }
            painter.drawPoint(endpoint[j]*now_image->GetRate());
        }
        painter.setPen(red_pen);

        if(straight_line_show){
            QPoint* vertical_point = rices[i]->GetWidthLinePoint();
            for(int j=0;j<2;j++)
                painter.drawPoint(vertical_point[j]*now_image->GetRate());
        }

        if(curve_acc_show){
            QPoint* width_points = rices[i]->GetWidthPoint();
            QVector<QPoint>& length_points = rices[i]->GetLengthP();
            for(int j=0;j<2;j++)
                painter.drawPoint(width_points[j]*now_image->GetRate());
//            for(int j=0;j<length_points.size();j++){
//                painter.drawPoint(length_points[j]*now_image->GetRate());
//            }
        }

    }


}
