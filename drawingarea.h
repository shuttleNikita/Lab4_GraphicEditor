#ifndef DRAWINGAREA_H
#define DRAWINGAREA_H
#include "shape.h"
#include "line.h"
#include "circle.h"
#include "ellipse.h"
#include "rect.h"
#include "freepaint.h"
#include <QWidget>
#include <QMouseEvent>
namespace Ui {
class DrawingArea;
}

class DrawingArea : public QWidget
{
    Q_OBJECT

public:
    explicit DrawingArea(QWidget *parent = nullptr);
    ~DrawingArea();

    bool addMode;

private:
    Ui::DrawingArea *ui;

    QVector<Shape*> shapes;
    Shape* currentShape;
    Shape* selectedShape;
    ShapeType currentType;

    QColor lineColor;
    QColor fillColor;
    double lineWidth;

    QPointF lastDragPos;
    bool isDragging;


    bool isResizing;
    const double RESIZE_RECT_SIZE = 8;

    bool isPointInResizeRect(const QPointF& point, Shape* shape);

public:
    void setCurrentShapeType(ShapeType type);
    void setLineColor(const QColor& color);
    void setFillColor(const QColor& color);
    void setLineWidth(double width);

    void deleteSelected();
    void copySelected();
    void bringToFront();
    void sendToBack();
    void fillSelected();

    void deselectAll();
    void clear();

    void saveToFile(const QString& filename);
    void loadFromFile(const QString& filename);

protected:

    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void paintEvent(QPaintEvent *event) override;

};

Shape* createShape(QDataStream &in);

#endif // DRAWINGAREA_H
