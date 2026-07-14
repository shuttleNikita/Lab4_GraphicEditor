#include "line.h"

Line::Line(const QPointF &point1, const QPointF &point2): p1(point1), p2(point2)
{

}


// Line.cpp
ShapeType Line::getType() const
{
    return ShapeType::LINE;
}

void Line::draw(QPainter& painter)
{
    QPen pen(lineColor, lineWidth);
    painter.setPen(pen);
    painter.drawLine(p1, p2);
}

bool Line::containsPoint(const QPointF& point) const
{
    QLineF line(p1, p2);
    double dist = QLineF(p1, point).length() + QLineF(point, p2).length();
    return qAbs(dist - line.length()) < (lineWidth / 2.0 + 5.0);
}

Shape* Line::clone() const
{
    Shape* copy = new Line(this->p1, this->p2);
    copy->setLineColor(lineColor);
    copy->setFillColor(fillColor);
    copy->setLineWidth(lineWidth);
    return copy;
}

void Line::moveBy(double dx, double dy)
{
    QPoint point(dx,dy);
    p1 += point;
    p2 += point;
}

QPointF Line::getStartPoint() const
{
    return p1;
}

void Line::setEndPoint(const QPointF& point)
{
    p2 = point;
}

void Line::serialize(QDataStream& out) const
{
    Shape::serialize(out);
    out << p1 << p2;
}

void Line::deserialize(QDataStream& in)
{
    Shape::deserialize(in);
    in >> p1 >> p2;

}

QRectF Line::boundingRect() const
{
    return QRectF(p1, p2).normalized();
}


