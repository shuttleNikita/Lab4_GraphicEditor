#ifndef LINE_H
#define LINE_H
#include "shape.h"


class Line : public Shape
{
private:
    QPointF p1;
    QPointF p2;
public:
    Line (const QPointF& p1, const QPointF& p2);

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

#endif // LINE_H
