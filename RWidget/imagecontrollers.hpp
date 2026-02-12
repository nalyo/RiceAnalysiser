#ifndef IMAGECONTROLLERS_HPP
#define IMAGECONTROLLERS_HPP

#include <QWidget>
#include <QFileInfo>

#include "imagecontroller.hpp"

class ImageControllers : public QWidget
{
    Q_OBJECT
public:
    explicit ImageControllers(QWidget *parent = nullptr);

    void AddImageController(QFileInfo file_name);
    void UpdateImageController();

private:
    QVector<ImageController*> img_controllers;

    int cur_img_index, max_length = 200;
signals:
    void CurImageChange(int);
    void CloseImage(int);
private slots:
    void ChangeImageControllerActive(int);
    void CloseImageController(int);
};

#endif // IMAGECONTROLLERS_HPP
