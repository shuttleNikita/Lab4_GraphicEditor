#ifndef POLYGON_H
#define POLYGON_H
#include "shape.h"


class Polygon : public Shape
{
private:
    QList <QPointF> points;
public:
    Polygon(const QList<QPointF>& points);

    ShapeType getType() const override;

    void draw(QPainter& painter) override;
    bool containsPoint(const QPointF& point) const override;
    Shape* clone() const override;
    void moveBy(double dx, double dy) override;
    QPointF getStartPoint() const override;
    void setEndPoint(const QPointF& point) override;

    void serialize(QDataStream& out) const override;
    void deserialize (QDataStream& in) override;
};

#endif // POLYGON_H
