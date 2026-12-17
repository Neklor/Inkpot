#include "CanvasView.h"

#include <QFont>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QPainterPathStroker>
#include <QScrollBar>
#include <QWheelEvent>

#include "CanvasScene.h"
#include "ResizeHandle.h"
#include "ShapeItem.h"
#include "StrokeItem.h"
#include "TextItem.h"

namespace {
constexpr double kMinZoom = 0.05;
constexpr double kMaxZoom = 32.0;
constexpr double kZoomStep = 1.25;
}

CanvasView::CanvasView(CanvasScene *scene, QWidget *parent)
    : QGraphicsView(scene, parent)
    , m_canvas(scene)
{
    setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);
    setDragMode(QGraphicsView::RubberBandDrag);
    setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    setResizeAnchor(QGraphicsView::NoAnchor);

    // The canvas is pinned to the top left corner.
    setAlignment(Qt::AlignLeft | Qt::AlignTop);

    setViewportUpdateMode(QGraphicsView::SmartViewportUpdate);
    setFrameShape(QFrame::NoFrame);
    setMouseTracking(true);
    setFocusPolicy(Qt::StrongFocus);

    // Important: no background brush of our own on the view. As soon as one
    // is set, Qt stops calling CanvasScene::drawBackground() and the white
    // canvas would stay invisible.
    applyCursor();
}

void CanvasView::setTool(Tool tool)
{
    if (m_tool == tool)
        return;

    // A pending area belongs to the cut-out tool and leaves with it, so a
    // half-set cut never lingers behind another tool.
    if (m_tool == Tool::CutOut)
        m_canvas->clearCutRect();

    m_tool = tool;
    // Only the selection tool draws a rubber band.
    setDragMode(m_tool == Tool::Select ? QGraphicsView::RubberBandDrag : QGraphicsView::NoDrag);
    applyCursor();
}

void CanvasView::applyCursor()
{
    if (m_panning) {
        viewport()->setCursor(Qt::ClosedHandCursor);
        return;
    }

    switch (m_tool) {
    case Tool::Select:
        viewport()->setCursor(Qt::ArrowCursor);
        break;
    case Tool::Text:
        viewport()->setCursor(Qt::IBeamCursor);
        break;
    case Tool::Fill:
        viewport()->setCursor(Qt::PointingHandCursor);
        break;
    case Tool::Shape:
        viewport()->setCursor(Qt::CrossCursor);
        break;
    default:
        viewport()->setCursor(Qt::CrossCursor);
        break;
    }
}

void CanvasView::setToolColor(const QColor &color)
{
    if (color.isValid())
        m_toolColor = color;
}

void CanvasView::setToolSize(qreal size)
{
    m_toolSize = qBound(0.5, size, 200.0);
}

void CanvasView::setFontPointSize(qreal pointSize)
{
    m_fontPointSize = qBound(1.0, pointSize, 2000.0);
}

double CanvasView::zoomFactor() const
{
    return transform().m11();
}

void CanvasView::setZoomFactor(double factor)
{
    const double clamped = qBound(kMinZoom, factor, kMaxZoom);
    QTransform transform;
    transform.scale(clamped, clamped);
    setTransform(transform);
    emit zoomChanged(clamped);
}

void CanvasView::zoomIn()
{
    setZoomFactor(zoomFactor() * kZoomStep);
}

void CanvasView::zoomOut()
{
    setZoomFactor(zoomFactor() / kZoomStep);
}

void CanvasView::resetZoom()
{
    setZoomFactor(1.0);
}

void CanvasView::fitPageInView()
{
    const QRectF page = m_canvas->pageRect().adjusted(0.0, 0.0, 24.0, 24.0);
    fitInView(page, Qt::KeepAspectRatio);
    emit zoomChanged(zoomFactor());
}

void CanvasView::eraseFrom(const QPointF &fromScene, const QPointF &toScene)
{
    // The eraser acts as a round track between the two points.
    QPainterPath track;
    track.moveTo(fromScene);
    if (fromScene == toScene)
        track.lineTo(toScene + QPointF(0.01, 0.0));
    else
        track.lineTo(toScene);

    QPainterPathStroker stroker;
    stroker.setWidth(qMax<qreal>(m_toolSize, 1.0));
    stroker.setCapStyle(Qt::RoundCap);
    stroker.setJoinStyle(Qt::RoundJoin);

    m_canvas->eraseWithPath(stroker.createStroke(track));
}

void CanvasView::placeTextAt(const QPointF &scenePos)
{
    // Keep typing in existing text instead of creating another object.
    if (auto *existing = dynamic_cast<TextItem *>(itemAt(mapFromScene(scenePos)))) {
        existing->beginEditing();
        return;
    }

    auto *item = new TextItem;
    QFont font = item->font();
    font.setPointSizeF(m_fontPointSize);
    item->applyFont(font);
    item->setDefaultTextColor(m_toolColor);
    item->setPos(scenePos);

    m_canvas->addObject(item);
    item->beginEditing();
}

void CanvasView::keyPressEvent(QKeyEvent *event)
{
    // The cut is made on Enter rather than on releasing the mouse, so the
    // area can be looked at and put right first - which is the point of
    // having handles on it at all. Escape drops it again.
    if (m_tool == Tool::CutOut && m_canvas->hasCutRect()) {
        if (event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter) {
            if (m_canvas->cutOut(m_cutCopies))
                emit cutDone();
            else
                emit cutRejected();
            event->accept();
            return;
        }
        if (event->key() == Qt::Key_Escape) {
            m_canvas->clearCutRect();
            event->accept();
            return;
        }
    }

    QGraphicsView::keyPressEvent(event);
}

void CanvasView::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::MiddleButton) {
        // The middle mouse button pans the view.
        m_panning = true;
        m_lastPanPos = event->pos();
        applyCursor();
        event->accept();
        return;
    }

    if (event->button() == Qt::LeftButton) {
        const QPointF scenePos = mapToScene(event->pos());

        switch (m_tool) {
        case Tool::Brush:
            m_activeStroke = new StrokeItem(m_toolColor, m_toolSize);
            m_activeStroke->beginAt(scenePos);
            m_canvas->addObject(m_activeStroke);
            event->accept();
            return;

        case Tool::Line:
            m_activeStroke = new StrokeItem(m_toolColor, m_toolSize);
            m_activeStroke->beginAt(scenePos);
            m_activeStroke->setLineEnd(scenePos);
            m_canvas->addObject(m_activeStroke);
            event->accept();
            return;

        case Tool::Eraser:
            m_erasing = true;
            m_lastErasePos = scenePos;
            m_canvas->beginErase();
            eraseFrom(scenePos, scenePos);
            event->accept();
            return;

        case Tool::Fill: {
            const bool done = m_fillErases ? m_canvas->eraseAreaAt(scenePos)
                                           : m_canvas->fillAt(scenePos, m_toolColor);
            if (!done)
                emit fillRejected();
            event->accept();
            return;
        }

        case Tool::Shape:
            m_shapeOrigin = scenePos;
            m_activeShape = new ShapeItem(m_shapeKind, m_toolColor, m_shapesFilled, m_toolSize);
            m_activeShape->setGeometry(scenePos, scenePos,
                                       event->modifiers() & Qt::ShiftModifier);
            m_canvas->addObject(m_activeShape);
            event->accept();
            return;

        case Tool::Text:
            placeTextAt(scenePos);
            event->accept();
            return;

        case Tool::CutOut:
            // A handle is an item in its own right and wants the press for
            // itself. Taking every press here is what would keep the sides
            // of the area from being dragged at all: a side handle sits on
            // the edge, which counts as inside, so the area would move
            // instead of growing. The handles of the canvas likewise.
            if (dynamic_cast<ResizeHandle *>(itemAt(event->pos()))) {
                QGraphicsView::mousePressEvent(event);
                return;
            }

            // Inside the area that is already set, the drag moves it about;
            // anywhere else it starts a new one.
            if (m_canvas->hasCutRect() && m_canvas->cutRect().contains(scenePos)) {
                m_movingCut = true;
                m_lastCutPos = scenePos;
            } else {
                m_settingCut = true;
                m_cutOrigin = scenePos;
                m_canvas->setCutRect(QRectF(scenePos, scenePos));
            }
            event->accept();
            return;

        case Tool::Select:
            break;
        }
    }

    m_pressPos = event->pos();
    m_dragMayMoveObjects = event->button() == Qt::LeftButton && itemAt(event->pos()) != nullptr;

    QGraphicsView::mousePressEvent(event);

    // Record where the objects were, in case this turns into a move.
    if (m_dragMayMoveObjects)
        m_canvas->beginObjectMove();
}

void CanvasView::mouseMoveEvent(QMouseEvent *event)
{
    if (m_panning) {
        const QPoint delta = event->pos() - m_lastPanPos;
        m_lastPanPos = event->pos();
        horizontalScrollBar()->setValue(horizontalScrollBar()->value() - delta.x());
        verticalScrollBar()->setValue(verticalScrollBar()->value() - delta.y());
        event->accept();
        return;
    }

    if (m_activeStroke) {
        const QPointF scenePos = mapToScene(event->pos());
        if (m_tool == Tool::Line)
            m_activeStroke->setLineEnd(scenePos);
        else
            m_activeStroke->extendTo(scenePos);
        event->accept();
        return;
    }

    if (m_activeShape) {
        m_activeShape->setGeometry(m_shapeOrigin, mapToScene(event->pos()),
                                   event->modifiers() & Qt::ShiftModifier);
        event->accept();
        return;
    }

    if (m_erasing) {
        const QPointF scenePos = mapToScene(event->pos());
        eraseFrom(m_lastErasePos, scenePos);
        m_lastErasePos = scenePos;
        event->accept();
        return;
    }

    if (m_settingCut) {
        const QPointF scenePos = mapToScene(event->pos());
        QPointF corner = scenePos;
        if (event->modifiers() & Qt::ShiftModifier) {
            // Square: the longer of the two sides decides, so the area
            // follows the pointer rather than jumping away from it.
            const qreal side = qMax(qAbs(scenePos.x() - m_cutOrigin.x()),
                                    qAbs(scenePos.y() - m_cutOrigin.y()));
            corner = m_cutOrigin
                   + QPointF(scenePos.x() >= m_cutOrigin.x() ? side : -side,
                             scenePos.y() >= m_cutOrigin.y() ? side : -side);
        }
        m_canvas->setCutRect(QRectF(m_cutOrigin, corner));
        event->accept();
        return;
    }

    if (m_movingCut) {
        const QPointF scenePos = mapToScene(event->pos());
        m_canvas->moveCutRect(scenePos - m_lastCutPos);
        m_lastCutPos = scenePos;
        event->accept();
        return;
    }

    QGraphicsView::mouseMoveEvent(event);
}

void CanvasView::mouseReleaseEvent(QMouseEvent *event)
{
    if (m_panning && event->button() == Qt::MiddleButton) {
        m_panning = false;
        applyCursor();
        event->accept();
        return;
    }

    if (m_activeStroke && event->button() == Qt::LeftButton) {
        const QPointF scenePos = mapToScene(event->pos());
        bool keep = true;
        if (m_tool == Tool::Line) {
            m_activeStroke->setLineEnd(scenePos);
            // An accidental click without dragging leaves no line behind.
            if (m_activeStroke->length() < 2.0) {
                m_canvas->removeObjectLater(m_activeStroke);
                keep = false;
            }
        } else {
            m_activeStroke->extendTo(scenePos);
        }
        m_activeStroke->setSelected(false);
        if (keep) {
            m_canvas->commitAddedObject(m_activeStroke,
                                        m_tool == Tool::Line ? tr("Draw line")
                                                             : tr("Draw stroke"));
        }
        m_activeStroke = nullptr;
        event->accept();
        return;
    }

    if ((m_settingCut || m_movingCut) && event->button() == Qt::LeftButton) {
        m_settingCut = false;
        m_movingCut = false;
        // A click without a drag leaves nothing standing.
        const QRectF area = m_canvas->cutRect();
        if (area.width() < 3.0 || area.height() < 3.0)
            m_canvas->clearCutRect();
        event->accept();
        return;
    }

    if (m_activeShape && event->button() == Qt::LeftButton) {
        m_activeShape->setGeometry(m_shapeOrigin, mapToScene(event->pos()),
                                   event->modifiers() & Qt::ShiftModifier);
        // A click without dragging leaves nothing behind.
        if (m_activeShape->isTooSmall())
            m_canvas->removeObjectLater(m_activeShape);
        else
            m_canvas->commitAddedObject(m_activeShape, ShapeItem::nameFor(m_shapeKind));
        m_activeShape = nullptr;
        event->accept();
        return;
    }

    if (m_erasing && event->button() == Qt::LeftButton) {
        m_erasing = false;
        m_canvas->endErase();
        event->accept();
        return;
    }

    QGraphicsView::mouseReleaseEvent(event);

    // Moving objects counts as a change to the document.
    if (m_dragMayMoveObjects)
        m_canvas->endObjectMove();
    m_dragMayMoveObjects = false;
}

void CanvasView::wheelEvent(QWheelEvent *event)
{
    if (event->modifiers() & Qt::ControlModifier) {
        const int steps = event->angleDelta().y();
        if (steps > 0)
            zoomIn();
        else if (steps < 0)
            zoomOut();
        event->accept();
        return;
    }
    QGraphicsView::wheelEvent(event);
}
