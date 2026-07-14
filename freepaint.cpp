#include "freepaint.h"


FreePaint::FreePaint(const QPointF &point)
{
    points.append(point);
}

FreePaint::FreePaint(const QList<QPointF> _points): points(_points)
{

}

ShapeType FreePaint::getType() const
{
    return ShapeType::FREEPAINT;
}

void FreePaint::draw(QPainter& painter)
{
    painter.setPen(QPen(lineColor, lineWidth));
    painter.setBrush(fillColor);
    painter.drawPolyline(points);
}

bool FreePaint::containsPoint(const QPointF& point) const
{
    double validGap = lineWidth / 2 + 5;
    for (int i = 0; i < points.size() - 1; ++i) {
        double AP = QLineF(points[i], point).length();
        double BP = QLineF(points[i + 1], point).length();
        double distanceToSegment = (AP+BP) - QLineF(points[i], points[i + 1]).length();
        if (distanceToSegment <= validGap)
            return true;
    }
    return false;
}

Shape* FreePaint::clone() const
{
    Shape* copy = new FreePaint(this->points);
    copy->setLineColor(lineColor);
    copy->setFillColor(fillColor);
    copy->setLineWidth(lineWidth);
    return copy;
}

void FreePaint::moveBy(double dx, double dy)
{
    for (QPointF& point: points){
        point += QPoint(dx, dy);
    }
}

QPointF FreePaint::getStartPoint() const
{
    if (points.empty()){
        return QPoint(0,0);
    }
    else {
        return points.first();
    }
}

void FreePaint::setEndPoint(const QPointF& point)
{
    points.append(point);
}

void FreePaint::serialize(QDataStream& out) const
{
    Shape::serialize(out);
    out << points;
}

void FreePaint::deserialize(QDataStream& in)
{
    Shape::deserialize(in);
    in >> points;
}

QRectF FreePaint::boundingRect() const
{
    if (points.isEmpty())
        return QRectF();
    double minX = points[0].x();
    double maxX = points[0].x();
    double minY = points[0].y();
    double maxY = points[0].y();
    for (const QPointF& p : points) {
        if (p.x() < minX)
            minX = p.x();
        if (p.x() > maxX)
            maxX = p.x();
        if (p.y() < minY)
            minY = p.y();
        if (p.y() > maxY)
            maxY = p.y();
    }
    return QRectF(minX, minY, maxX - minX, maxY - minY);
}