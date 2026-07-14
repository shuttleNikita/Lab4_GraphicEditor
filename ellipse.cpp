#include "ellipse.h"

Ellipse::Ellipse(const QPointF &_topLeft, const QPointF &_bottomRight): topLeft(_topLeft), bottomRight(_bottomRight)
{

}

ShapeType Ellipse::getType() const
{
    return ShapeType::ELLIPSE;
}

void Ellipse::draw(QPainter& painter)
{
    painter.setPen(QPen(lineColor, lineWidth));
    painter.setBrush(QBrush(fillColor));
    painter.drawEllipse(QRectF(topLeft, bottomRight).normalized());
}

bool Ellipse::containsPoint(const QPointF& point) const
{
    QRectF rect = QRectF(topLeft, bottomRight).normalized();
    if (rect.width() == 0 || rect.height() == 0)
        return false;
    double cx = rect.center().x();
    double cy = rect.center().y();
    double a = rect.width() / 2;
    double b = rect.height() / 2;
    return (point.x() - cx)*(point.x() - cx) / (a*a) + (point.y() - cy)*(point.y() - cy) / (b*b) <= 1.0;
}

Shape* Ellipse::clone() const
{
    Shape* copy = new Ellipse(this->topLeft, this->bottomRight);
    copy->setLineColor(lineColor);
    copy->setFillColor(fillColor);
    copy->setLineWidth(lineWidth);
    return copy;
}

void Ellipse::moveBy(double dx, double dy)
{
    topLeft += QPointF(dx, dy);
    bottomRight += QPointF(dx, dy);
}

QPointF Ellipse::getStartPoint() const
{
    return topLeft;
}

void Ellipse::setEndPoint(const QPointF& point)
{
    bottomRight = point;
}

void Ellipse::serialize(QDataStream& out) const
{
    Shape::serialize(out);
    out << topLeft << bottomRight;
}

void Ellipse::deserialize(QDataStream& in)
{
    Shape::deserialize(in);
    in >> topLeft >> bottomRight;
}

QRectF Ellipse::boundingRect() const
{
    return QRectF(topLeft, bottomRight);
}