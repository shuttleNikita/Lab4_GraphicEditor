#include "circle.h"

Circle::Circle(const QPointF &cntr, double r): center(cntr), radius(r)
{

}

// Circle.cpp
ShapeType Circle::getType() const
{
    return ShapeType::CIRCLE;
}

void Circle::draw(QPainter& painter)
{
    painter.setPen(QPen(lineColor, lineWidth));
    painter.setBrush(QBrush(fillColor));
    // painter.drawEllipse(center, radius, radius);
    QPointF topLeft(center.x() - radius, center.y() - radius);
    QPointF bottomRight(center.x() + radius, center.y() + radius);
    QRectF rect(topLeft, bottomRight);
    painter.drawEllipse(rect);
}

bool Circle::containsPoint(const QPointF& point) const
{
    if (QLineF(center, point).length() <= radius){
        return true;
    }
    return false;
}

Shape* Circle::clone() const
{
    Shape* copy = new Circle(this->center, this->radius);
    copy->setLineColor(lineColor);
    copy->setFillColor(fillColor);
    copy->setLineWidth(lineWidth);
    return copy;
}

void Circle::moveBy(double dx, double dy)
{
    center += QPoint(dx, dy);
}

QPointF Circle::getStartPoint() const
{
    return center;
}

void Circle::setEndPoint(const QPointF& point)
{
    radius = QLineF(center, point).length();
}

void Circle::serialize(QDataStream& out) const
{
    Shape::serialize(out);
    out << center << radius;
}

void Circle::deserialize(QDataStream& in)
{
    Shape::deserialize(in);
    in >> center >> radius;
}

QRectF Circle::boundingRect() const
{
    return QRectF(QPoint(center.x() - radius, center.y() - radius),
                  QPoint(center.x() + radius, center.y() + radius));
}