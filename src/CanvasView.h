#pragma once

#include <QColor>
#include <QGraphicsView>
#include <QPoint>
#include <QPointF>

#include "ShapeItem.h"

class CanvasScene;
class StrokeItem;
class TextItem;

// View of the canvas, including the tool handling.
class CanvasView : public QGraphicsView
{
    Q_OBJECT

public:
    enum class Tool {
        Select,
        Brush,
        Line,
        Eraser,
        Fill,
        Shape,
        Text,
        CutOut
    };

    explicit CanvasView(CanvasScene *scene, QWidget *parent = nullptr);

    Tool tool() const { return m_tool; }
    void setTool(Tool tool);

    QColor toolColor() const { return m_toolColor; }
    void setToolColor(const QColor &color);

    // Stroke width of the brush and the line tool, and at the same time the
    // diameter of the eraser.
    qreal toolSize() const { return m_toolSize; }
    void setToolSize(qreal size);

    // Font size for newly created captions.
    qreal fontPointSize() const { return m_fontPointSize; }
    void setFontPointSize(qreal pointSize);

    // Which shape the shape tool draws, and whether it comes out solid.
    ShapeItem::Kind shapeKind() const { return m_shapeKind; }
    void setShapeKind(ShapeItem::Kind kind) { m_shapeKind = kind; }
    bool shapesFilled() const { return m_shapesFilled; }
    void setShapesFilled(bool filled) { m_shapesFilled = filled; }

    // What the bucket does with the area it finds: cover it with the colour,
    // or take it out of everything beneath it. The second is the fill that
    // looks erased.
    bool fillErases() const { return m_fillErases; }
    void setFillErases(bool erases) { m_fillErases = erases; }

    // Whether the cut-out tool leaves the drawing as it was and hands out
    // copies, instead of taking the piece out of it.
    bool cutCopies() const { return m_cutCopies; }
    void setCutCopies(bool copies) { m_cutCopies = copies; }

    double zoomFactor() const;
    void setZoomFactor(double factor);
    void zoomIn();
    void zoomOut();
    void resetZoom();
    void fitPageInView();

signals:
    void zoomChanged(double factor);

    // Raised when the bucket found nothing to work on at the clicked spot,
    // whichever of its two modes it is in.
    void fillRejected();

    // The cut-out area held nothing, so there was nothing to take.
    void cutRejected();

    // A cut was made and its pieces are selected. The window reaches for the
    // selection tool then: with the cut-out tool still in hand, the drag
    // that would move the pieces would draw a new area instead.
    void cutDone();

protected:
    void keyPressEvent(QKeyEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;

private:
    void applyCursor();
    void eraseFrom(const QPointF &fromScene, const QPointF &toScene);
    void placeTextAt(const QPointF &scenePos);

    CanvasScene *m_canvas;
    Tool m_tool = Tool::Select;
    QColor m_toolColor = Qt::black;
    qreal m_toolSize = 4.0;
    qreal m_fontPointSize = 24.0;

    StrokeItem *m_activeStroke = nullptr;
    ShapeItem *m_activeShape = nullptr;
    QPointF m_shapeOrigin;
    ShapeItem::Kind m_shapeKind = ShapeItem::Kind::Rectangle;
    bool m_shapesFilled = true;
    bool m_fillErases = false;
    bool m_erasing = false;
    QPointF m_lastErasePos;

    bool m_cutCopies = false;
    bool m_settingCut = false;     // dragging the area out
    bool m_movingCut = false;      // dragging the whole area about
    QPointF m_cutOrigin;
    QPointF m_lastCutPos;

    bool m_panning = false;
    QPoint m_lastPanPos;
    QPoint m_pressPos;
    bool m_dragMayMoveObjects = false;
};
