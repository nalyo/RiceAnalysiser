#include "mainwindow.hpp"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    this->setWindowTitle(QStringLiteral(" LWanalysiser"));

    import_widget = new ImportWidget(this);
    import_widget->raise();
    import_widget->hide();


    //菜单-导入图片触发
    connect(ui->import_img, &QAction::triggered, this, [=](){
        fileName = QFileDialog::getOpenFileName(this, "Select Directory", "", tr("PictureFile(*png *jpg)"));
        if(!fileName.isEmpty())
        {
            import_widget->resize(size());
            import_widget->SetImage(fileName);
            import_widget->show();
        }
    });

    //菜单-导出数据触发
    connect(ui->export_data, &QAction::triggered, this, [=](){
        QFileDialog file_dialog(this);
        file_dialog.setWindowTitle(tr("Select Directory"));
        file_dialog.setNameFilter(tr("ExcelFile(*xlsx)"));
        file_dialog.setDefaultSuffix(".xlsx");
        if(file_dialog.exec() == QDialog::Accepted){
            QString ex_fileName = file_dialog.selectedFiles()[0];
            if (!ex_fileName.isNull())
            {
                if(ui->image_show->IsImageActive()){
                    if(ui->radio_curve_acc->isChecked()){
                        RExcelUtils::ExportDataAsExcel(ui->image_show->GetNowImage()->ExportLength(), ui->image_show->GetNowImage()->ExportWidth(),ui->image_show->GetNowImage()->GetRicesEnable(), ui->decimal_number->value(), ex_fileName.replace("/","\\"),
                                                       ui->image_show->GetNowImage()->GetMMeterPerPixel());
                        LogInfo("export curve accumulation data success!", LOGINFO);
                    }else{
                        RExcelUtils::ExportDataAsExcel(ui->image_show->GetNowImage()->ExportLengthLine(), ui->image_show->GetNowImage()->ExportWidthLine(),ui->image_show->GetNowImage()->GetRicesEnable(), ui->decimal_number->value(), ex_fileName.replace("/","\\"),
                                                       ui->image_show->GetNowImage()->GetMMeterPerPixel());
                        LogInfo("export straight line data success!", LOGINFO);
                    }
                }else{
                    LogInfo("you haven't imported image", LOGERROR);
                }
            }
        }
    });

    //菜单-导出图片触发
    connect(ui->export_img, &QAction::triggered, this, [=](){
        QFileDialog file_dialog(this);
        file_dialog.setWindowTitle(tr("Select Directory"));
        file_dialog.setNameFilter(tr("ExcelFile(*png)"));
        file_dialog.setDefaultSuffix(".png");
        if(file_dialog.exec() == QDialog::Accepted){
            QString ex_fileName = file_dialog.selectedFiles()[0];
            if (!ex_fileName.isNull())
            {
                if(ui->image_show->IsImageActive()){
                    ui->image_show->grabImage(ex_fileName);
                    LogInfo("export image success!", LOGINFO);
                }else{
                    LogInfo("you haven't imported image", LOGERROR);
                }
            }
        }
    });

    //修改显示的底图
    connect(ui->img_type, SIGNAL(currentIndexChanged(int)), ui->image_show, SLOT(ChangeImgType(int)));
    //分析图片界面传递Log信息
    connect(ui->image_show, SIGNAL(SendLogInfo(QString, INFOTYPE)), this, SLOT(LogInfo(QString, INFOTYPE)));
    //图片改变同步修改设置
    connect(ui->image_show, SIGNAL(SettingChange(RSetting)), this, SLOT(SetSetting(RSetting)));
    //重新计算长宽度
    connect(ui->re_cal_length, SIGNAL(pressed()), ui->image_show, SLOT(ReCalLengthAndWidth()));
    //导入图片界面确认截取
    connect(import_widget, SIGNAL(CutConfirm(QRect, float, bool)), this, SLOT(CutConfirm(QRect, float, bool)));
    //导入图片界面取消截取
    connect(import_widget, SIGNAL(CutCancel()), this, SLOT(CutCancel()));
    //计算精度
    connect(ui->accuracy_spinBox, SIGNAL(valueChanged(int)), ui->image_show, SLOT(ChangeAccuracy(int)));
    //端点选取范围
    //connect(ui->endpoint_range, SIGNAL(valueChanged(int)), ui->image_show, SLOT(EndpointRangeChange(int)));
//    connect(ui->endpoint_range, &QSlider::valueChanged, this, [=](int value){
//        ui->endpoint_range_rate->setText(" " + QString::number(value) + "% ");
//    });
    //重新计算端点
    //connect(ui->re_cal_ep, SIGNAL(pressed()), ui->image_show, SLOT(ReCalEndpoint()));
    connect(ui->radio_curve_acc, &QRadioButton::toggled, this, [=](bool checked){
        if(ui->image_show->IsImageActive()){
            ui->image_show->MethodChange(checked);
        }
    });

    connect(ui->btn_set_scale, &QPushButton::released, this, [=](){
        ui->image_show->SetScale();
        ui->img_type->setCurrentIndex(IMGTYPE::ORI);
    });

    connect(ui->image_show, SIGNAL(ImageTypeChange(IMGTYPE)), this, SLOT(SetNowImageType(IMGTYPE)));

    connect(ui->sb_real_length, SIGNAL(valueChanged(double)), this, SLOT(SetRealLength(double)));

}

void MainWindow::SetRealLength(double rl)
{
    ui->image_show->GetNowImage()->SetRealLength(rl);
    ui->image_show->ImageUpdate();
}

void MainWindow::SetNowImageType(IMGTYPE img_type)
{
    ui->img_type->setCurrentIndex(img_type);
}

void MainWindow::CutConfirm(QRect rect, float noise_rate, bool is_optimize_endpoint)//导入图片界面确认截取
{
    import_widget->hide();
    ui->image_show->AddImage(QFileInfo(fileName), rect, noise_rate, is_optimize_endpoint);
}

void MainWindow::CutCancel()//导入图片界面取消截取
{
    import_widget->hide();
}

void MainWindow::RecardMousePos(QPoint mouse_pos)//记录鼠标在被分析图片上坐标
{
    ui->mouse_pos->setText("x:" + QString::number(mouse_pos.rx()) + " y:" + QString::number(mouse_pos.ry()));
}

void MainWindow::LogInfo(QString info, INFOTYPE info_type)//在控制台上打印Log信息
{
    ui->rconsole->Log(info, info_type);
}

void MainWindow::SetSetting(RSetting rs)
{
    ui->img_type->setCurrentIndex(rs.GetImageType());
    ui->accuracy_spinBox->setValue(rs.GetAccuracy());
    ui->sb_real_length->setValue(rs.GetRealLength());
    //ui->endpoint_range->setValue(rs.GetEndPointRange()*100);
}

void MainWindow::resizeEvent(QResizeEvent *e)
{
    Q_UNUSED(e);
    import_widget->resize(size());
}

MainWindow::~MainWindow()
{
    delete ui;
}

