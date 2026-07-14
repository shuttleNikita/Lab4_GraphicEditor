#ifndef SHAPE_H
#define SHAPE_H

#include <QColor>
#include <QPainter>
#include <QLine>
#include <QMessageBox>
#include <QFile>

enum ShapeType { LINE, RECTANGLE, ELLIPSE, CIRCLE, FREEPAINT};

class Shape
{

protected:
    QColor lineColor;
    QColor fillColor;
    int lineWidth;
    bool isSelected;
public:
    Shape();
    virtual ~Shape();

    void setLineColor(const QColor& color);
    void setFillColor(const QColor& color);
    void setLineWidth(const int& width);
    void setSelected(bool selected);

    QColor getLineColor() const;
    QColor getFillColor() const;
    int getLineWidth() const;
    bool getSelected() const;

    virtual ShapeType getType() const = 0;
    virtual void draw(QPainter& painter) = 0;
    virtual bool containsPoint(const QPointF& point) const = 0;

    virtual Shape* clone() const = 0;
    virtual void moveBy(double dx, double dy) = 0;
    virtual QPointF getStartPoint() const = 0;
    virtual void setEndPoint(const QPointF& point) = 0;

    virtual void serialize(QDataStream& out) const;
    virtual void deserialize(QDataStream& in);

    virtual QRectF boundingRect() const = 0;
    friend QDataStream& operator<<(QDataStream& out, const Shape& shape);
};


Shape* createShape(QDataStream& in);












#endif // SHAPE_H
