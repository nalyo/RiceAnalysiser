#ifndef IMAGECONTROLLER_HPP
#define IMAGECONTROLLER_HPP

#include <QLabel>
#include <QPushButton>
#include <QMouseEvent>
#include <QPainter>


class ImageController : public QLabel
{
    Q_OBJECT
public:
    explicit ImageController(int index, QString file_name, QWidget *parent = nullptr);

    void SetActive(bool);
    void MatchComponentSize();
    void ReSetNumber(int n){number = n;}

private:
    void mouseReleaseEvent(QMouseEvent *ev) override;
    void paintEvent(QPaintEvent *e) override;

    QPushButton* exit_btn;
    QLabel* img_file_name;
    QBrush backgroud_color;
    int number;
signals:
    void MouseRelease(int);
    void CloseImage(int);
};

#endif // IMAGECONTROLLER_HPP
