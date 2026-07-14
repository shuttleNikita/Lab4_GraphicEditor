#include "drawingarea.h"
#include "../ui_drawingarea.h"



DrawingArea::DrawingArea(QWidget *parent)
    : QWidget(parent)
    , addMode(true), ui(new Ui::DrawingArea), shapes({}), currentShape(nullptr), selectedShape(nullptr),
    lineColor(Qt::black), fillColor(Qt::transparent), lineWidth(3), lastDragPos(0,0),
    isDragging(false), isResizing(false)
{
    setMouseTracking(true);
    ui->setupUi(this);
}

DrawingArea::~DrawingArea()
{
    delete ui;
}

bool DrawingArea::isPointInResizeRect(const QPointF &point, Shape *shape)
{
    QRectF boundingRect = shape->boundingRect();

    QRectF resizeRect(boundingRect.bottomRight().x() - RESIZE_RECT_SIZE/2,
                      boundingRect.bottomRight().y() - RESIZE_RECT_SIZE/2,
                      RESIZE_RECT_SIZE, RESIZE_RECT_SIZE);
    return resizeRect.contains(point);
}

void DrawingArea::setCurrentShapeType(ShapeType type) {
    currentType = type;
}

void DrawingArea::setLineColor(const QColor &color) {
    lineColor = color;
}

void DrawingArea::setFillColor(const QColor &color) {
    fillColor = color;
}

void DrawingArea::setLineWidth(double width) {
    lineWidth = width;
}

void DrawingArea::deleteSelected()
{
    for (int i = 0; i < shapes.size(); ++i) {
        if (shapes[i]->getSelected()) {
            delete shapes[i];
            shapes.remove(i);
            --i;
        }
    }
    selectedShape = nullptr;
    update();
}

void DrawingArea::copySelected()
{
    for (Shape* shape: shapes){
        if (shape->getSelected()){
            Shape* newShape = shape->clone();
            newShape->moveBy(20, 20);
            newShape->setSelected(false);
            shapes.push_back(newShape);
        }
    }
    update();
}



void DrawingArea::bringToFront()
{
    for (int i = 0; i < shapes.size(); ++i) {
        if (shapes[i]->getSelected()) {
            Shape* sh = shapes.takeAt(i);
            shapes.push_back(sh);
            break;
        }
    }
    update();
}

void DrawingArea::sendToBack()
{
    for (int i = 0; i < shapes.size(); ++i) {
        if (shapes[i]->getSelected()) {
            Shape* sh = shapes.takeAt(i);
            shapes.prepend(sh);
            break;
        }
    }
    update();
}

void DrawingArea::fillSelected()
{
    for (Shape* shape : shapes){
        if (shape->getSelected()){
            shape->setFillColor(fillColor);
        }
    }
    update();
}

void DrawingArea::deselectAll()
{
    for (Shape* shape : shapes){
        shape->setSelected(false);
    }
}

void DrawingArea::clear()
{
    qDeleteAll(shapes);
    shapes.clear();
    selectedShape = nullptr;
    currentShape = nullptr;
    update();
}

void DrawingArea::saveToFile(const QString &filename)
{
    QFile file(filename);
    if (file.open(QIODevice::WriteOnly)) {
        QDataStream out(&file);
        out.setVersion(QDataStream::Qt_DefaultCompiledVersion);
        out << static_cast<qint32>(shapes.size());
        for (Shape* shape : shapes) {
            out << static_cast<qint32>(shape->getType());
            shape->serialize(out);
        }
        file.close();
    }
}

void DrawingArea::loadFromFile(const QString &filename)
{
    QFile file(filename);
    if (file.open(QIODevice::ReadOnly)) {
        QDataStream in(&file);
        in.setVersion(QDataStream::Qt_DefaultCompiledVersion);
        qint32 size;
        in >> size;

        clear();
        for (int i = 0; i < size; ++i) {
            Shape* shape = createShape(in);
            if (shape) {
                shapes.push_back(shape);
            }
        }
        file.close();
        update();
    }
}

void DrawingArea::mousePressEvent(QMouseEvent *event)
{

    QPoint mousePos =  event->pos();
    if (event->button() == Qt::LeftButton){
        if (addMode){
            deselectAll();
            selectedShape = nullptr;
            // Shape* shape;
            if (currentType == ShapeType::LINE){
                currentShape = new Line(mousePos, mousePos);
            }
            else if (currentType == ShapeType::CIRCLE){
                currentShape = new Circle(mousePos, 0);
            }
            else if (currentType == ShapeType::ELLIPSE){
                currentShape = new Ellipse(mousePos, mousePos);
            }
            else if (currentType == ShapeType::RECTANGLE){
                currentShape = new Rect(mousePos, mousePos);
            }
            else if (currentType == ShapeType::FREEPAINT){
                currentShape = new FreePaint(mousePos);
            }
            // else {
            //     QMessageBox::warning(this, "Ошибка", "Выберите тип фигуры");
            // }
            else{
                // ничего не создается, не указан тип
            }
            if (currentShape) {
                currentShape->setLineColor(lineColor);
                currentShape->setFillColor(fillColor);
                currentShape->setLineWidth(lineWidth);
            }
        }
        else {

            if (selectedShape && isPointInResizeRect(mousePos, selectedShape)) {
                isResizing = true;
                lastDragPos = mousePos;
                return;
            }

            Shape* clickedShape = nullptr;
            for (int i = shapes.size() - 1; i >= 0; --i) {
                if (shapes[i]->containsPoint(mousePos)) {
                    clickedShape = shapes[i];
                    break;
                }
            }

            if (clickedShape) {
                deselectAll();
                clickedShape->setSelected(true);
                selectedShape = clickedShape;
                isDragging = true;
                lastDragPos = mousePos;
                update();
            }
            else {
                deselectAll();
                selectedShape = nullptr;
                update();
            }
        }


    }
}

void DrawingArea::mouseMoveEvent(QMouseEvent *event)
{
    if (currentShape != nullptr){
        currentShape->setEndPoint(event->pos());
        update();
    }
    else if (selectedShape && isDragging){
        QPointF delta = event->position() - QPointF(lastDragPos);
        selectedShape->moveBy(delta.x(), delta.y());
        lastDragPos = event->position();
        update();
    }
    else if (selectedShape != nullptr && isResizing){
        selectedShape->setEndPoint(event->pos());
        update();
    }
}


void DrawingArea::mouseReleaseEvent(QMouseEvent *event)
{
    isDragging = false;
    isResizing = false;

    if (currentShape){
        shapes.append(currentShape);
        currentShape = nullptr;
        update();
    }
}

void DrawingArea::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.fillRect(rect(), Qt::white);


    for (Shape* shape : shapes){
        shape->draw(painter);

        if (shape->getSelected()){
            QPen pen(Qt::DashLine);
            pen.setColor(Qt::blue);
            painter.setPen(pen);
            painter.setBrush(Qt::NoBrush);

            QRectF boundingRect = shape->boundingRect();
            painter.drawRect(boundingRect);

            painter.setBrush(Qt::blue);
            painter.setPen(Qt::black);

            QRectF resizeRect(boundingRect.bottomRight().x() - RESIZE_RECT_SIZE/2,
                              boundingRect.bottomRight().y() - RESIZE_RECT_SIZE/2,
                              RESIZE_RECT_SIZE, RESIZE_RECT_SIZE);

            painter.drawRect(resizeRect);
        }
    }
    if (currentShape) {
        currentShape->draw(painter);
    }


}

Shape *createShape(QDataStream &in)
{
    qint32 type;
    in >> type;
    Shape* shape = nullptr;

    QPoint temp(0,0);

    if (type == LINE) {
        shape = new Line(temp, temp);
    }
    else if (type == RECTANGLE) {
        shape = new Rect(temp, temp);
    }
    else if (type == ELLIPSE) {
        shape = new Ellipse(temp, temp);
    }
    else if (type == CIRCLE) {
        shape = new Circle(temp, 0);
    }
    else if (type == FREEPAINT) {
        shape = new FreePaint(temp);
    }
    else {
        return nullptr;
    }

    shape->deserialize(in);
    return shape;
}
