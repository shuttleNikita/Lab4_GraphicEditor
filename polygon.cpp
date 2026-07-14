#include "polygon.h"

Polygon::Polygon(const QList<QPointF>& pnts)
{

}


// Polygon.cpp
ShapeType Polygon::getType() const
{

}

void Polygon::draw(QPainter& painter)
{

}

bool Polygon::containsPoint(const QPointF& point) const
{

}

Shape* Polygon::clone() const
{

}

void Polygon::moveBy(double dx, double dy)
{

}

QPointF Polygon::getStartPoint() const
{

}

void Polygon::setEndPoint(const QPointF& point)
{

}

void Polygon::serialize(QDataStream& out) const
{

}

void Polygon::deserialize(QDataStream& in)
{

}