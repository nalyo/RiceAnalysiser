#include "imageshow.hpp"

ImageShow::ImageShow(QWidget *parent) : QWidget(parent)
  , img_shower(new RImage(this))
  , img_controllers(new ImageControllers(this))
{
    img_shower->show();


    connect(img_controllers, SIGNAL(CurImageChange(int)), this, SLOT(CurImageChange(int)));
    connect(img_controllers, SIGNAL(CloseImage(int)), this, SLOT(CloseImage(int)));
}

void ImageShow::grabImage(QString path)
{
    double pre_rate = GetNowImage()->GetRate();
    double rate = 1.0/img_shower->width()*800;
    GetNowImage()->SetRate(rate);
    img_shower->resize(GetNowImage()->GetNowSize());
    GetNowImage()->SetRate(GetNowImage()->GetRate()*2.5);
    img_shower->resize(img_shower->size()*2.5);
    img_shower->SetTextSize(20);
    img_shower->update();
    QRect roi = ROpencvUtils::QRectScale(GetNowImage()->GetRiceAnalysis()->GetROI(), GetNowImage()->GetRate());
    int offset = roi.y() - 50*GetNowImage()->GetRate();
    if(offset < 0){
        roi.setY(0);
    }else{
        roi.setY(offset);
    }
    //QRect roi = GetNowImage()->GetRiceAnalysis()->GetROI();
    qDebug() << "export roi:" << roi;
    QPixmap pixmap = img_shower->grab(roi);
    pixmap.scaled(pixmap.size()/2.5);
    pixmap.save(path,"png");
    GetNowImage()->SetRate(pre_rate);
    img_shower->resize(GetNowImage()->GetNowSize());
    img_shower->SetTextSize(10);
    img_shower->update();
}

void ImageShow::AddImage(QFileInfo rice_pic, QRect div_rect, float noise_rate, bool is_optimize_endpoint)
{
    try {
        RImageBase *img = new RImageBase(rice_pic.filePath(), div_rect, noise_rate, is_optimize_endpoint, this);

        if(cur_img != -1){
            img->SetPixel(imgs[cur_img]->GetPixel());
            img->SetScaleLine(imgs[cur_img]->GetScaleLine());
            img->SetRealLength(imgs[cur_img]->GetRealLength());
        }

        //图片移动到窗口中心
        img->move(QPoint(width()-img->GetNowSize().width(),height()-img->GetNowSize().height())/2);
        imgs.append(img);
        int rice_num = img->GetRiceAnalysis()->GetRices().size();
        img_controllers->AddImageController(rice_pic);
        CurImageChange(imgs.size()-1);
        emit SendLogInfo("import success!", LOGINFO);// + QString::number(rice_num) + " rice grains were detected", LOGINFO);
    } catch (const char* e) {
        emit SendLogInfo(QString(e), LOGERROR);
    }
}

void ImageShow::FreshImageShow()    //刷新目标图片为当前选中的图片
{
    if(cur_img == -1) {
        img_shower->hide();
        return;
    }
    img_shower->SetNowAnalysis(imgs[cur_img]);
    img_shower->update();
}

void ImageShow::mousePressEvent(QMouseEvent *event)
{
    if(cur_img == -1) return;
    if(event->button() == Qt::RightButton)  //移动图片
    {
        right_mouse_press = true;
        mouse_offset_point = event->globalPos() - img_shower->pos();
    }
    if(event->button() == Qt::LeftButton)   //选中目标点
    {
        left_mouse_press = true;
        if(set_scale){
            img_shower->SetScaleLine(true);
            img_shower->SetScalePointFirst(event->pos());
            img_shower->SetScalePointSecond(event->pos());
        }else{
            img_shower->SetChosen(event->pos(), limit_point_index);
        }
        img_shower->update();
    }
}

void ImageShow::mouseReleaseEvent(QMouseEvent *event)
{
    if(cur_img == -1) return;
    if(event->button() == Qt::RightButton)
    {
        right_mouse_press = false;
    }
    if(event->button() == Qt::LeftButton)   //取消选中目标点
    {
        left_mouse_press = false;
        if(set_scale){
            set_scale = false;
            img_shower->SetScaleLine(false);
            img_shower->SetImgPixelByScaleLine();
        }else{
            img_shower->SetUnChosen();
            img_shower->SetEnableRice(event->pos());
        }
        img_shower->update();
    }
}

void ImageShow::mouseMoveEvent(QMouseEvent *event)
{
    if(cur_img == -1) return;
    if(right_mouse_press)
    {
        imgs[cur_img]->move(event->globalPos() - mouse_offset_point);
        img_shower->move(imgs[cur_img]->NowPos());
    }
    if(left_mouse_press)    //移动选中点
    {
        if(set_scale){
            img_shower->SetScalePointSecond(event->pos());
        }else{
            img_shower->MoveChosen(event->pos());
        }
        img_shower->update();
    }
    //emit MouseMove((event->globalPos() - QWidget::mapToGlobal(imgs[cur_img]->pos()))/imgs[cur_img]->GetRate());
}

void ImageShow::resizeEvent(QResizeEvent *event)
{
    Q_UNUSED(event);
    img_controllers->resize(width(), 30);
}

void ImageShow::wheelEvent(QWheelEvent *event)
{
    if(cur_img == -1) return;
    //缩放图片
    img_shower->ScaleImg(event->delta(), event->pos());
    //img_shower->SetMousePos(mouse_pos);
    img_shower->update();
//    emit MouseMove((event->globalPos() - QWidget::mapToGlobal(img->pos()))/img->GetRate());
}

void ImageShow::ChangeImgType(int img_type)
{
    if(cur_img == -1) return;
    imgs[cur_img]->SetImageType((IMGTYPE)img_type);
    img_shower->update();
}

void ImageShow::CurImageChange(int index)
{
    cur_img = index;
    if(cur_img != -1)
        emit SettingChange(imgs[cur_img]->GetSetting());
    FreshImageShow();
}

void ImageShow::CloseImage(int index)
{
    delete imgs[index];
    imgs.remove(index);
}

void ImageShow::EndpointRangeChange(int value)
{
    if(cur_img == -1) return;
    imgs[cur_img]->GetRiceAnalysis()->SetEndpointRange(value*1.0/100);
}

void ImageShow::ReCalEndpoint()
{
//    if(cur_img == -1){
//        emit SendLogInfo("you haven't imported any images!", LOGERROR);
//        return;
//    }
//    QVector<Rice*>& rs = imgs[cur_img]->GetRiceAnalysis()->GetRices();
//    for(int i=0;i<rs.size();i++){
//        Utils::CalEndPointerByDis(rs[i]->GetContours(), rs[i]->GetEndPoint(), rs[i]->GetEndPointIndex(), imgs[cur_img]->GetRiceAnalysis()->GetEndpointRange());
//    }
//    ReCalLength();
//    imgs[cur_img]->update();
}

void ImageShow::ChangeAccuracy(int acc)
{
    if(cur_img == -1) return;
    imgs[cur_img]->GetRiceAnalysis()->SetAccuracy(acc);
}

void ImageShow::ReCalLengthAndWidth()
{
    if(cur_img == -1){
        emit SendLogInfo("you haven't imported any images!", LOGERROR);
        return;
    }

    if(imgs[cur_img]->GetRiceAnalysis()->AccuracyChange())
    {
        emit SendLogInfo("The length and width of all rice grains was changed!", LOGINFO);
    }
    imgs[cur_img]->ReCalLengthAndWidth(limit_point_index);
    if(!limit_point_index.isEmpty())
    {
        QString ps = "";
        for(int i=0;i<limit_point_index.size()-1;i++){
            ps += QString::number(limit_point_index[i]+1) + "、";
        }
        ps += QString::number(limit_point_index[limit_point_index.size()-1]+1);
        emit SendLogInfo("The length and width of rice grain " + ps + " was changed!", LOGINFO);
        limit_point_index.clear();
    }
    update();
}
