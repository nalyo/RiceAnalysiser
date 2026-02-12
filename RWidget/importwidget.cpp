#include "importwidget.hpp"

ImportWidget::ImportWidget(QWidget *parent) : QWidget(parent),
    ui(new Ui_ImportWidget)
{
    ui->setupUi(this);

    QPalette pal(palette());
    pal.setColor(QPalette::Background, Qt::white); //设置背景
    setAutoFillBackground(true);
    setPalette(pal);

    //ui->cb_rect_detect->hide();

    connect(ui->confirm, &QPushButton::released, this, [=](){
        emit CutConfirm(ui->import_image_show->GetChosenRect(), ui->noise_slider->value()*1.0/100, ui->is_optimize_endpoint->isChecked());
    });
    connect(ui->cancel, &QPushButton::released, this, [=](){
        emit CutCancel();
    });
    connect(ui->noise_slider, &QSlider::valueChanged, this, [=](){
        ui->noise_lab->setText(' ' + QString::number(ui->noise_slider->value()) + "% ");
        ui->import_image_show->ReDenoise(ui->noise_slider->value()*1.0/100);
    });
    connect(ui->noise_img_vis, &QCheckBox::clicked, this, [=](){
       ui->import_image_show->ShowOriginImage(!ui->noise_img_vis->isChecked());
    });
}

ImportWidget::~ImportWidget()
{
    delete ui;
}
