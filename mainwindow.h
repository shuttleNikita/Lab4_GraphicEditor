#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include "drawingarea.h"
#include "shape.h"
#include <QMainWindow>
#include <QFileDialog>
#include <QColorDialog>
QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void on_actionAddMode_triggered(bool checked);

    void on_actionSelectMode_triggered(bool checked);

    void on_actionCircle_triggered();

    void on_actionEllipse_triggered();

    void on_actionLine_triggered();

    void on_actionRect_triggered();

    void on_actionFreeDraw_triggered();

    void on_actionBringToFront_triggered();

    void on_actionSendToBack_triggered();

    void on_actionDelete_triggered();

    void on_actionSave_triggered();

    void on_actionLoad_triggered();

    void on_inputLineSize_valueChanged(double arg1);

    void on_actionFillColor_triggered();

    void on_actionLineColor_2_triggered();

    void on_actionCopySelected_triggered();

    void on_actionFill_triggered();

    void on_actionClear_triggered();

private:
    Ui::MainWindow *ui;

    DrawingArea* drawingArea;
};
#endif // MAINWINDOW_H
