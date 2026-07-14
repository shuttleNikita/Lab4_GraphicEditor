#include <QTest>
#include "../shape.h"
#include "../mainwindow.h"
#include "../drawingarea.h"
#include "../line.h"
#include "../rect.h"
#include "../ellipse.h"
#include "../circle.h"
#include "../freepaint.h"
// add necessary includes here

class ShapesTest : public QObject
{
    Q_OBJECT

public:
    ShapesTest();
    ~ShapesTest() override;

private slots:
    void test_case1();

    void testRectContainsPoint();
    void testCircleContainsPoint();
    void testFreePaintContainsPoint();

    void testMoveBy();


    void testClone();


    void testSerialization();
};

ShapesTest::ShapesTest() {}

ShapesTest::~ShapesTest() = default;

void ShapesTest::test_case1() {}

void ShapesTest::testRectContainsPoint() {
    Rect rect(QPointF(0, 0), QPointF(100, 100));

    QVERIFY(rect.containsPoint(QPointF(50, 50)) == true);
    QVERIFY(rect.containsPoint(QPointF(150, 150)) == false);
    QVERIFY(rect.containsPoint(QPointF(0, 0)) == true);
}

void ShapesTest::testCircleContainsPoint() {
    Circle circle(QPointF(50, 50), 50.0);

    QVERIFY(circle.containsPoint(QPointF(50, 50)) == true);
    QVERIFY(circle.containsPoint(QPointF(100, 50)) == true);
    QVERIFY(circle.containsPoint(QPointF(101, 50)) == false);
}

void ShapesTest::testFreePaintContainsPoint() {
    FreePaint freePaint(QPointF(0, 0));
    freePaint.setEndPoint(QPointF(100, 0));

    QVERIFY(freePaint.containsPoint(QPointF(50, -2)) == true);
    QVERIFY(freePaint.containsPoint(QPointF(50, 50)) == false);
}

void ShapesTest::testMoveBy() {
    Rect rect(QPointF(10, 10), QPointF(50, 50));
    rect.moveBy(20, 30);

    QVERIFY(rect.getStartPoint() == QPointF(30, 40));
    QVERIFY(rect.boundingRect().bottomRight() == QPointF(70, 80));
}

void ShapesTest::testClone() {
    Circle* original = new Circle(QPointF(10, 10), 20.0);
    original->setLineColor(Qt::red);
    original->setLineWidth(5);

    Shape* copy = original->clone();

    QVERIFY(copy != original);

    QVERIFY(copy->getLineColor() == Qt::red);
    QVERIFY(copy->getLineWidth() == 5);

    original->setLineWidth(10);
    QVERIFY(copy->getLineWidth() == 5);

    delete original;
    delete copy;
}

void ShapesTest::testSerialization() {
    Rect* original = new Rect(QPointF(10.5, 20.5), QPointF(100.5, 200.5));
    original->setLineColor(Qt::blue);
    original->setFillColor(Qt::green);
    original->setLineWidth(3);

    QByteArray buffer;
    QDataStream out(&buffer, QIODevice::WriteOnly);
    out.setVersion(QDataStream::Qt_DefaultCompiledVersion);

    out << static_cast<qint32>(original->getType());
    original->serialize(out);

    QDataStream in(&buffer, QIODevice::ReadOnly);
    in.setVersion(QDataStream::Qt_DefaultCompiledVersion);

    Shape* loaded = createShape(in);

    QVERIFY(loaded != nullptr);
    QVERIFY(loaded->getType() == ShapeType::RECTANGLE);
    QVERIFY(loaded->getLineColor() == Qt::blue);
    QVERIFY(loaded->getFillColor() == Qt::green);
    QVERIFY(loaded->getLineWidth() == 3);

    QVERIFY(loaded->boundingRect() == QRectF(QPointF(10.5, 20.5), QPointF(100.5, 200.5)));

    delete original;
    delete loaded;
}
QTEST_APPLESS_MAIN(ShapesTest)

#include "tst_shapestest.moc"
