#ifndef MAINWINDOW_HPP
#define MAINWINDOW_HPP

#include <QMainWindow>
#include <QFileDialog>

#include "RWidget/importwidget.hpp"
#include "RUtils/rexcelutils.h"
#include "RCore/rsetting.hpp"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    void resizeEvent(QResizeEvent * e)override;

    Ui::MainWindow *ui;
    ImportWidget* import_widget;
    QString fileName;

private slots:
    void RecardMousePos(QPoint);
    void CutConfirm(QRect, float, bool);
    void CutCancel();
    void SetRealLength(double);
    void LogInfo(QString, INFOTYPE);
    void SetSetting(RSetting);
    void SetNowImageType(IMGTYPE);
};
#endif // MAINWINDOW_HPP
