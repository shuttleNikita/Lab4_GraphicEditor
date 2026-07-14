#include "shape.h"

Shape::Shape() {}

Shape::~Shape()
{

}

void Shape::setLineColor(const QColor &color)
{
    lineColor = color;
}

void Shape::setFillColor(const QColor &color)
{
    fillColor = color;
}

void Shape::setLineWidth(const int &width)
{
    lineWidth = width;
}

void Shape::setSelected(bool selected)
{
    isSelected = selected;
}

bool Shape::getSelected() const
{
    return isSelected;
}

void Shape::serialize(QDataStream &out) const
{
    out << lineColor << fillColor << lineWidth << isSelected;
}

void Shape::deserialize(QDataStream &in)
{
    in >> lineColor >> fillColor >> lineWidth >> isSelected;
}


QDataStream& operator<<(QDataStream& out, const Shape& shape){
    out << (qint32)shape.getType();
    shape.serialize(out);
    return out;
}





