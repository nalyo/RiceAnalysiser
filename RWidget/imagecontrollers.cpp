#include "imagecontrollers.hpp"

#include <QDebug>

ImageControllers::ImageControllers(QWidget *parent) : QWidget(parent)
{
    setPalette(QPalette(Qt::gray));
    setAutoFillBackground(true);
}

void ImageControllers::AddImageController(QFileInfo file_name)//添加一个图片控制栏
{
    img_controllers.append(new ImageController(img_controllers.size(), file_name.fileName(), this));
    img_controllers[img_controllers.size()-1]->show();
    connect(img_controllers[img_controllers.size()-1], SIGNAL(MouseRelease(int)), this, SLOT(ChangeImageControllerActive(int)));
    connect(img_controllers[img_controllers.size()-1], SIGNAL(CloseImage(int)), this, SLOT(CloseImageController(int)));
    cur_img_index = img_controllers.size()-1;
    UpdateImageController();
}

void ImageControllers::UpdateImageController()//更新控制栏
{
    if(cur_img_index == -1) return;
    int img_size = img_controllers.size(), avg_length = width()/img_size;
    if(avg_length > max_length) avg_length = max_length;
    for(int i=0;i<img_size;i++)
    {
        if(cur_img_index == i)img_controllers[i]->SetActive(true);
        else img_controllers[i]->SetActive(false);
        img_controllers[i]->ReSetNumber(i);
        img_controllers[i]->resize(avg_length, height());
        img_controllers[i]->move(avg_length*i, 0);
        img_controllers[i]->MatchComponentSize();
    }
}

void ImageControllers::ChangeImageControllerActive(int index)
{
    cur_img_index = index;
    UpdateImageController();
    emit CurImageChange(index);
}

void ImageControllers::CloseImageController(int index)
{
    delete img_controllers[index];
    img_controllers.remove(index);
    if(cur_img_index >= index){
        cur_img_index--;
        if(cur_img_index == -1 && img_controllers.size() != 0){
            cur_img_index = 0;
        }
    }
    UpdateImageController();
    emit CloseImage(index);
    emit CurImageChange(cur_img_index);
}
