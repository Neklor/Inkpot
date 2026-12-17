#pragma once

#include <QGraphicsItem>
#include <QRectF>

// The area the cut-out tool is about to take, while it is still being set.
//
// This is not part of the drawing: it carries no InkObject, so the object
// list, the project file and every rendered picture pass it by. It lives
// only while the tool is in hand and goes when the cut is made or dropped.
class CutOutRect : public QGraphicsItem
{
public:
    CutOutRect();

    QRectF area() const { return m_area; }
    void setArea(const QRectF &sceneArea);

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

private:
    QRectF m_area;   // in scene coordinates, which are this item's own
};
