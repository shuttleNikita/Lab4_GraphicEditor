#include "rect.h"

Rect::Rect(const QPointF &TL, const QPointF &BR): topLeft(TL), bottomRight(BR)
{

}

ShapeType Rect::getType() const
{
    return ShapeType::RECTANGLE;
}

void Rect::draw(QPainter& painter)
{
    painter.setPen(QPen(lineColor, lineWidth));
    painter.setBrush(QBrush(fillColor));
    painter.drawRect(QRectF(topLeft, bottomRight).normalized());
}

bool Rect::containsPoint(const QPointF& point) const
{
    return QRectF(topLeft, bottomRight).normalized().contains(point);
}

Shape* Rect::clone() const
{
    Shape* copy = new Rect(this->topLeft, this->bottomRight);
    copy->setLineColor(lineColor);
    copy->setFillColor(fillColor);
    copy->setLineWidth(lineWidth);
    return copy;
}

void Rect::moveBy(double dx, double dy)
{
    topLeft += QPoint(dx, dy);
    bottomRight += QPoint(dx, dy);
}

QPointF Rect::getStartPoint() const
{
    return topLeft;
}

void Rect::setEndPoint(const QPointF& point)
{
    bottomRight = point;
}

void Rect::serialize(QDataStream& out) const
{
    Shape::serialize(out);
    out << topLeft << bottomRight;
}

void Rect::deserialize(QDataStream& in)
{
    Shape::deserialize(in);
    in >> topLeft >> bottomRight;
}

QRectF Rect::boundingRect() const
{
    return QRectF(topLeft, bottomRight).normalized();
}