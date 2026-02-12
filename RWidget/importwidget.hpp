#ifndef IMPORTWIDGET_HPP
#define IMPORTWIDGET_HPP

#include <QWidget>

#include "ui_importwidget.h"

class ImportWidget : public QWidget
{
    Q_OBJECT
public:
    explicit ImportWidget(QWidget *parent = nullptr);
    ~ImportWidget();
    void SetImage(QString rfn){ui->import_image_show->SetImage(rfn, ui->noise_slider->value()*1.0/100);}

private:

    Ui_ImportWidget *ui;
signals:
    void CutConfirm(QRect, float, bool);
    void CutCancel();
};

#endif // IMPORTWIDGET_HPP
