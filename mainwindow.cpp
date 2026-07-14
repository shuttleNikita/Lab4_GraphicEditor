#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QActionGroup>
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    drawingArea = new DrawingArea(this);
    // setCentralWidget(drawingArea);
    drawingArea->resize(this->width(), this->height()-30);
    drawingArea->move(0, 60);
    drawingArea->setLineColor(Qt::black);
    drawingArea->setFillColor(Qt::transparent);
    drawingArea->setLineWidth(ui->inputLineSize->value());

    QActionGroup* shapeTypes = new QActionGroup(this);
    shapeTypes->setExclusive(true);
    shapeTypes->addAction(ui->actionLine);
    shapeTypes->addAction(ui->actionRect);
    shapeTypes->addAction(ui->actionEllipse);
    shapeTypes->addAction(ui->actionCircle);
    shapeTypes->addAction(ui->actionFreeDraw);

    QActionGroup* modes = new QActionGroup(this);
    modes->setExclusive(true);
    modes->addAction(ui->actionAddMode);
    modes->addAction(ui->actionSelectMode);

}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_actionAddMode_triggered(bool checked)
{
    drawingArea->addMode = checked;
}


void MainWindow::on_actionSelectMode_triggered(bool checked)
{
    drawingArea->addMode = !checked;
}


void MainWindow::on_actionCircle_triggered()
{
    drawingArea->setCurrentShapeType(CIRCLE);
}


void MainWindow::on_actionEllipse_triggered()
{
    drawingArea->setCurrentShapeType(ELLIPSE);
}


void MainWindow::on_actionLine_triggered()
{
    drawingArea->setCurrentShapeType(LINE);
}


void MainWindow::on_actionRect_triggered()
{
    drawingArea->setCurrentShapeType(RECTANGLE);
}


void MainWindow::on_actionFreeDraw_triggered()
{
    drawingArea->setCurrentShapeType(FREEPAINT);
}


void MainWindow::on_actionBringToFront_triggered()
{
    drawingArea->bringToFront();
}


void MainWindow::on_actionSendToBack_triggered()
{
    drawingArea->sendToBack();
}


void MainWindow::on_actionDelete_triggered()
{
    drawingArea->deleteSelected();
}



void MainWindow::on_actionSave_triggered()
{
    QString filename = QFileDialog::getSaveFileName(this, "Сохранить изображенное", "", "Binary Files (*.bin)");
    if (!filename.isEmpty()) {
        drawingArea->saveToFile(filename);
    }
}


void MainWindow::on_actionLoad_triggered()
{
    QString filename = QFileDialog::getOpenFileName(this, "Загрузить сцену", "", "Binary Files (*.bin)");
    if (!filename.isEmpty()) {
        drawingArea->loadFromFile(filename);
    }
}


void MainWindow::on_inputLineSize_valueChanged(double arg1)
{
    drawingArea->setLineWidth(arg1);
}


void MainWindow::on_actionFillColor_triggered()
{
    QColor color = QColorDialog::getColor(Qt::black, this, "Выберите цвет линии");
    if (color.isValid()) {
        drawingArea->setFillColor(color);
    }
}


void MainWindow::on_actionLineColor_2_triggered()
{
    QColor color = QColorDialog::getColor(Qt::black, this, "Выберите цвет линии");
    if (color.isValid()) {
        drawingArea->setLineColor(color);
    }
}


void MainWindow::on_actionCopySelected_triggered()
{
    drawingArea->copySelected();
}


void MainWindow::on_actionFill_triggered()
{
    drawingArea->fillSelected();
}


void MainWindow::on_actionClear_triggered()
{
    drawingArea->clear();
}

