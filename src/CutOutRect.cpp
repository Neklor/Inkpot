#include "CutOutRect.h"

#include <QPainter>
#include <QPen>

namespace {
// Above the drawing, below the handles that sit on the corners of the area.
constexpr qreal kOverlayZ = 8.5e5;
}

CutOutRect::CutOutRect()
{
    setZValue(kOverlayZ);
    setAcceptedMouseButtons(Qt::NoButton);   // the view reads the drags
    setVisible(false);
}

void CutOutRect::setArea(const QRectF &sceneArea)
{
    if (sceneArea == m_area)
        return;
    prepareGeometryChange();
    m_area = sceneArea;
    update();
}

QRectF CutOutRect::boundingRect() const
{
    return m_area.adjusted(-2.0, -2.0, 2.0, 2.0);
}

void CutOutRect::paint(QPainter *painter, const QStyleOptionGraphicsItem *, QWidget *)
{
    if (m_area.isEmpty())
        return;

    painter->setRenderHint(QPainter::Antialiasing, false);
    painter->setBrush(Qt::NoBrush);

    // Light underneath, dark dashes over it. One colour alone would sink
    // into a drawing of that colour; the pair reads on a white page and on
    // a black stroke alike. Both pens are cosmetic, so the outline stays a
    // hairline however far the view is zoomed in.
    QPen under(QColor(255, 255, 255, 220), 0.0);
    painter->setPen(under);
    painter->drawRect(m_area);

    QPen over(QColor(0x1c, 0x1d, 0x21), 0.0);
    over.setStyle(Qt::CustomDashLine);
    over.setDashPattern({ 4.0, 4.0 });
    painter->setPen(over);
    painter->drawRect(m_area);
}
