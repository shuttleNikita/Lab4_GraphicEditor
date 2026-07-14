#ifndef CIRCLE_H
#define CIRCLE_H
#include "shape.h"
#include "line.h"
class Circle : public Shape
{
private:
    QPointF center;
    double radius;
public:
    Circle(const QPointF& center, double radius);

    ShapeType getType() const override;

    void draw(QPainter& painter) override;
    bool containsPoint(const QPointF& point) const override;
    Shape* clone() const override;
    void moveBy(double dx, double dy) override;

    QPointF getStartPoint() const override;
    void setEndPoint(const QPointF& point) override;

    void serialize(QDataStream& out) const override;
    void deserialize (QDataStream& in) override;

    QRectF boundingRect() const override;
};

#endif // CIRCLE_H
