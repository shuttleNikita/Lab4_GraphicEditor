#ifndef ELLIPSE_H
#define ELLIPSE_H
#include "shape.h"

class Ellipse : public Shape
{
private:
    QPointF topLeft;
    QPointF bottomRight;

public:
    Ellipse(const QPointF& topLeft, const QPointF& bottomRight);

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

#endif // ELLIPSE_H
