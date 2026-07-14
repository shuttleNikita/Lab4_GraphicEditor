#ifndef FREEPAINT_H
#define FREEPAINT_H
#include "shape.h"


class FreePaint : public Shape
{
private:
    QList<QPointF> points;
public:
    FreePaint(const QPointF& point);
    FreePaint(const QList<QPointF> points);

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

#endif // FREEPAINT_H
