#include "ResizeHandle.h"

#include <QCursor>
#include <QGraphicsSceneMouseEvent>
#include <QPainter>

#include "CanvasScene.h"
#include "Icons.h"

namespace {
constexpr qreal kHandleSize = 9.0;    // screen pixels, independent of zoom
constexpr qreal kRotateSize = 20.0;   // the turning handle is a round button
}

ResizeHandle::ResizeHandle(Position position, Role role, CanvasScene *canvas)
    : m_position(position)
    , m_role(role)
    , m_canvas(canvas)
{
    setFlag(QGraphicsItem::ItemIgnoresTransformations, true);
    // Object handles sit above the objects, canvas handles above those.
    setZValue(m_role == Role::Canvas ? 1.0e6 : 9.0e5);
    setAcceptedMouseButtons(Qt::LeftButton);

    if (m_role == Role::Rotate) {
        setCursor(Icons::rotationCursor());
        setToolTip(QObject::tr("Drag to turn the object, hold Shift for 15 degree steps"));
        return;
    }

    switch (m_position) {
    case TopLeft:
    case BottomRight:
        setCursor(Qt::SizeFDiagCursor);
        break;
    case TopRight:
    case BottomLeft:
        setCursor(Qt::SizeBDiagCursor);
        break;
    case Top:
    case Bottom:
        setCursor(Qt::SizeVerCursor);
        break;
    case Left:
    case Right:
        setCursor(Qt::SizeHorCursor);
        break;
    }

    switch (m_role) {
    case Role::Canvas:
        setToolTip(QObject::tr("Drag to resize the canvas"));
        break;
    case Role::CutOut:
        setToolTip(QObject::tr("Drag to change the area, hold Shift to keep it square"));
        break;
    default:
        setToolTip(QObject::tr("Drag to scale the object"));
        break;
    }
}

QPointF ResizeHandle::anchorPoint(Position position, const QRectF &rect)
{
    switch (position) {
    case TopLeft:     return rect.topLeft();
    case Top:         return QPointF(rect.center().x(), rect.top());
    case TopRight:    return rect.topRight();
    case Right:       return QPointF(rect.right(), rect.center().y());
    case BottomRight: return rect.bottomRight();
    case Bottom:      return QPointF(rect.center().x(), rect.bottom());
    case BottomLeft:  return rect.bottomLeft();
    case Left:        return QPointF(rect.left(), rect.center().y());
    }
    return rect.center();
}

ResizeHandle::Position ResizeHandle::opposite(Position position)
{
    switch (position) {
    case TopLeft:     return BottomRight;
    case Top:         return Bottom;
    case TopRight:    return BottomLeft;
    case Right:       return Left;
    case BottomRight: return TopLeft;
    case Bottom:      return Top;
    case BottomLeft:  return TopRight;
    case Left:        return Right;
    }
    return TopLeft;
}

QRectF ResizeHandle::boundingRect() const
{
    const qreal half = (m_role == Role::Rotate ? kRotateSize : kHandleSize) / 2.0 + 1.0;
    return QRectF(-half, -half, half * 2.0, half * 2.0);
}

void ResizeHandle::paint(QPainter *painter, const QStyleOptionGraphicsItem *, QWidget *)
{
    if (m_role == Role::Rotate) {
        painter->setRenderHint(QPainter::Antialiasing, true);
        painter->setPen(QPen(QColor(0x10, 0x3a, 0x6b), 1.0));
        painter->setBrush(QColor(0x4d, 0xa3, 0xff));
        painter->drawEllipse(QPointF(0.0, 0.0), kRotateSize / 2.0, kRotateSize / 2.0);
        Icons::drawRotationArrow(*painter, 5.6, QColor(255, 255, 255), 1.8);
        return;
    }

    const qreal half = kHandleSize / 2.0;
    const QRectF square(-half, -half, kHandleSize, kHandleSize);

    painter->setRenderHint(QPainter::Antialiasing, false);
    if (m_role == Role::Canvas) {
        painter->setPen(QPen(QColor(0x1c, 0x1d, 0x21), 1.0));
        painter->setBrush(QColor(0xf2, 0xf3, 0xf5));
        painter->drawRect(square);
    } else if (m_role == Role::CutOut) {
        // A third colour: an object may well be selected while the area is
        // being set, and two sets of blue squares would be read as one.
        painter->setPen(QPen(QColor(0x6b, 0x3d, 0x10), 1.0));
        painter->setBrush(QColor(0xff, 0xa8, 0x3d));
        painter->drawRect(square);
    } else {
        // Object handles are set apart from the canvas handles by colour.
        painter->setPen(QPen(QColor(0x10, 0x3a, 0x6b), 1.0));
        painter->setBrush(QColor(0x4d, 0xa3, 0xff));
        painter->drawRect(square);
    }
}

void ResizeHandle::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    switch (m_role) {
    case Role::Canvas: m_canvas->beginCanvasResize();                break;
    case Role::Object: m_canvas->beginObjectScale();                 break;
    case Role::Rotate: m_canvas->beginObjectRotate(event->scenePos()); break;
    case Role::CutOut: break;   // nothing to remember: the area is not yet a change
    }
    event->accept();
}

void ResizeHandle::mouseMoveEvent(QGraphicsSceneMouseEvent *event)
{
    switch (m_role) {
    case Role::Canvas:
        m_canvas->resizeCanvasFromHandle(m_position, event->scenePos());
        break;
    case Role::Object:
        m_canvas->scaleObjectFromHandle(m_position, event->scenePos());
        break;
    case Role::Rotate:
        m_canvas->rotateObjectFromHandle(event->scenePos(), event->modifiers());
        break;
    case Role::CutOut:
        m_canvas->resizeCutFromHandle(m_position, event->scenePos(), event->modifiers());
        break;
    }
    event->accept();
}

void ResizeHandle::mouseReleaseEvent(QGraphicsSceneMouseEvent *event)
{
    switch (m_role) {
    case Role::Canvas: m_canvas->endCanvasResize(); break;
    case Role::Object: m_canvas->endObjectScale();  break;
    case Role::Rotate: m_canvas->endObjectRotate(); break;
    case Role::CutOut: break;
    }
    event->accept();
}
