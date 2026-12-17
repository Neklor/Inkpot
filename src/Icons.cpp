#include "Icons.h"

#include <QColor>
#include <QPainter>
#include <QPainterPath>
#include <QPixmap>
#include <QPolygonF>

namespace {

// Every icon is designed on a 64x64 grid and scaled down by QIcon to
// whatever size is needed.
constexpr int kGrid = 64;

QPixmap createPixmap()
{
    QPixmap pixmap(kGrid, kGrid);
    pixmap.fill(Qt::transparent);
    return pixmap;
}

// The two squares of the chequer that stands for nothing being there. One
// definition for the colour button, the tool icons and the canvas, so a
// transparent area looks the same wherever it is shown.
const QColor kChequerDark(0xBD, 0xBD, 0xC2);
const QColor kChequerLight(0xEC, 0xEC, 0xF0);

// The chequer filling a square icon. The squares are sized from the icon so
// a small one still shows a few of them rather than one grey field.
void fillChequer(QPainter &painter, int size)
{
    const int square = qMax(3, size / 4);
    for (int y = 0; y < size; y += square) {
        for (int x = 0; x < size; x += square) {
            const bool dark = ((x / square) + (y / square)) % 2 == 0;
            painter.fillRect(x, y, square, square, dark ? kChequerDark : kChequerLight);
        }
    }
}

// Dark enough to read on the chequer, which is light whatever the theme is.
const QColor kSwatchEdge(0x40, 0x40, 0x44);

QPen outlinePen(const QColor &color, qreal width = 5.0)
{
    QPen pen(color, width);
    pen.setCapStyle(Qt::RoundCap);
    pen.setJoinStyle(Qt::RoundJoin);
    return pen;
}

}   // namespace

namespace Icons {

void drawRotationArrow(QPainter &painter, qreal radius, const QColor &color, qreal width)
{
    QPen pen(color, width);
    pen.setCapStyle(Qt::RoundCap);
    painter.setPen(pen);
    painter.setBrush(Qt::NoBrush);

    // Three quarters of a circle, leaving a gap for the arrow head.
    const QRectF circle(-radius, -radius, radius * 2.0, radius * 2.0);
    painter.drawArc(circle, 30 * 16, 280 * 16);

    // Head at the open end of the arc.
    const qreal head = radius * 0.85;
    QPainterPath tip;
    tip.moveTo(radius, 0.0);
    tip.lineTo(radius - head * 0.6, -head * 0.55);
    tip.lineTo(radius + head * 0.6, -head * 0.55);
    tip.closeSubpath();

    painter.setPen(Qt::NoPen);
    painter.setBrush(color);
    painter.drawPath(tip.translated(0.0, radius * 0.5));
}

QCursor rotationCursor()
{
    QPixmap pixmap(28, 28);
    pixmap.fill(Qt::transparent);
    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.translate(14.0, 14.0);
    // White underneath so the cursor stays visible on dark drawings.
    drawRotationArrow(painter, 9.0, QColor(255, 255, 255), 5.0);
    drawRotationArrow(painter, 9.0, QColor(20, 20, 24), 2.4);
    painter.end();
    return QCursor(pixmap, 14, 14);
}

QIcon pointer(const QColor &color)
{
    QPixmap pixmap = createPixmap();
    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing, true);

    // The classic mouse pointer.
    QPainterPath arrow;
    arrow.moveTo(16.0, 8.0);
    arrow.lineTo(16.0, 50.0);
    arrow.lineTo(26.5, 39.5);
    arrow.lineTo(34.0, 54.0);
    arrow.lineTo(41.0, 50.5);
    arrow.lineTo(34.0, 36.5);
    arrow.lineTo(47.0, 36.5);
    arrow.closeSubpath();

    painter.setPen(outlinePen(color, 3.0));
    painter.setBrush(color);
    painter.drawPath(arrow);

    painter.end();
    return QIcon(pixmap);
}

QIcon brush(const QColor &accent, const QColor &outline)
{
    QPixmap pixmap = createPixmap();
    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing, true);

    // A brush held at an angle: wooden handle, metal ferrule, coloured bristles.
    painter.translate(33.0, 32.0);
    painter.rotate(-45.0);

    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(0xB4, 0x7E, 0x48));
    painter.drawRoundedRect(QRectF(-6.5, -28.0, 13.0, 29.0), 6.0, 6.0);

    // Highlight along the handle
    painter.setBrush(QColor(0xD6, 0xA5, 0x70));
    painter.drawRoundedRect(QRectF(-4.5, -26.0, 4.0, 24.0), 2.0, 2.0);

    painter.setBrush(QColor(0xC2, 0xC7, 0xCE));
    painter.drawRoundedRect(QRectF(-8.5, -4.0, 17.0, 12.0), 2.5, 2.5);
    painter.setPen(QPen(QColor(0x8B, 0x90, 0x99), 1.4));
    painter.drawLine(QPointF(-8.5, 2.0), QPointF(8.5, 2.0));

    QPainterPath bristles;
    bristles.moveTo(-8.5, 8.0);
    bristles.lineTo(8.5, 8.0);
    bristles.lineTo(5.5, 21.0);
    bristles.quadTo(0.0, 27.5, -5.5, 21.0);
    bristles.closeSubpath();

    painter.setPen(QPen(outline, 1.3));
    painter.setBrush(accent);
    painter.drawPath(bristles);

    painter.end();
    return QIcon(pixmap);
}

QIcon line(const QColor &color)
{
    QPixmap pixmap = createPixmap();
    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing, true);

    painter.setPen(outlinePen(color, 5.0));
    painter.drawLine(QPointF(14.0, 50.0), QPointF(50.0, 14.0));

    // Hint at the end points
    painter.setPen(Qt::NoPen);
    painter.setBrush(color);
    painter.drawEllipse(QPointF(14.0, 50.0), 7.0, 7.0);
    painter.drawEllipse(QPointF(50.0, 14.0), 7.0, 7.0);

    painter.end();
    return QIcon(pixmap);
}

QIcon eraser(const QColor &outline)
{
    QPixmap pixmap = createPixmap();
    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing, true);

    // Two-tone block in the style of a classic Pelikan eraser: the end that
    // meets the paper is a pale red, the other end a pale blue.
    const QColor red(0xE4, 0xA3, 0xA3);
    const QColor blue(0xA8, 0xC0, 0xE5);

    painter.save();
    painter.translate(33.0, 27.0);
    painter.rotate(-40.0);

    QPainterPath block;
    block.addRoundedRect(QRectF(-24.0, -12.5, 48.0, 25.0), 5.0, 5.0);

    painter.setPen(Qt::NoPen);
    painter.setClipPath(block);
    painter.setBrush(red);
    painter.drawRect(QRectF(-24.0, -12.5, 24.0, 25.0));
    painter.setBrush(blue);
    painter.drawRect(QRectF(0.0, -12.5, 24.0, 25.0));
    painter.setClipping(false);

    // Seam between the halves, then the outline around the whole block.
    painter.setPen(QPen(outline, 1.8));
    painter.drawLine(QPointF(0.0, -12.5), QPointF(0.0, 12.5));
    painter.setPen(QPen(outline, 2.8));
    painter.setBrush(Qt::NoBrush);
    painter.drawPath(block);
    painter.restore();

    // The surface being erased.
    painter.setPen(outlinePen(outline, 4.0));
    painter.drawLine(QPointF(11.0, 56.0), QPointF(55.0, 56.0));

    painter.end();
    return QIcon(pixmap);
}

QIcon text(const QColor &color)
{
    QPixmap pixmap = createPixmap();
    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing, true);

    painter.setPen(Qt::NoPen);
    painter.setBrush(color);

    // A capital T
    painter.drawRoundedRect(QRectF(12.0, 12.0, 40.0, 9.0), 2.0, 2.0);
    painter.drawRoundedRect(QRectF(27.5, 12.0, 9.0, 42.0), 2.0, 2.0);

    painter.end();
    return QIcon(pixmap);
}

namespace {

// The bucket and what it pours. poured fills the puddle and the stream,
// standing fills what sits in its mouth. The two are separate because the
// mouth is drawn in a turned coordinate system, where a patterned brush would
// come out crooked. outlinePoured draws a line around the puddle as well,
// which a pale pattern needs to keep its shape at the size of a toolbar.
void paintBucket(QPainter &painter, const QBrush &poured, const QBrush &standing,
                 const QColor &outline, bool outlinePoured)
{
    // Puddle and the stream feeding it, as one outline so no seam shows
    // between them. They are drawn first so the bucket covers where the
    // stream leaves its mouth.
    QPainterPath puddle;
    puddle.addEllipse(QPointF(32.0, 55.0), 21.0, 6.5);

    QPainterPath stream;
    stream.moveTo(26.0, 33.0);
    stream.quadTo(21.0, 46.0, 24.0, 55.0);
    stream.lineTo(40.0, 55.0);
    stream.quadTo(37.0, 44.0, 40.0, 32.0);
    stream.closeSubpath();

    painter.setPen(outlinePoured ? QPen(outline, 2.5) : QPen(Qt::NoPen));
    painter.setBrush(poured);
    painter.drawPath(puddle.united(stream));

    // The bucket, tipped over so its mouth points down to the left, right
    // above where the stream starts. Turning it the other way would put the
    // mouth on the far side and the paint would seem to leave the body.
    painter.save();
    painter.translate(42.0, 24.0);
    painter.rotate(-140.0);

    QPainterPath body;
    body.moveTo(-17.0, -14.0);
    body.lineTo(17.0, -14.0);
    body.lineTo(12.0, 16.0);
    body.quadTo(11.0, 20.0, 7.0, 20.0);
    body.lineTo(-7.0, 20.0);
    body.quadTo(-11.0, 20.0, -12.0, 16.0);
    body.closeSubpath();

    painter.setPen(QPen(outline, 3.0));
    painter.setBrush(QColor(0xC6, 0xCC, 0xD6));
    painter.drawPath(body);

    // Paint standing in the mouth.
    const QRectF mouth(-17.5, -20.0, 35.0, 12.0);
    painter.setPen(Qt::NoPen);
    painter.setBrush(standing);
    painter.drawEllipse(mouth);
    painter.setPen(QPen(outline, 3.0));
    painter.setBrush(Qt::NoBrush);
    painter.drawEllipse(mouth);
    painter.restore();
}

}   // namespace

QIcon bucket(const QColor &accent, const QColor &outline)
{
    QPixmap pixmap = createPixmap();
    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing, true);
    paintBucket(painter, accent, accent, outline, false);
    painter.end();
    return QIcon(pixmap);
}

QIcon eraseBucket(const QColor &outline)
{
    QPixmap pixmap = createPixmap();
    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing, true);

    // What runs out of this bucket is the chequer: the puddle shows it, while
    // the mouth, which is drawn turned, gets the plain lighter square of the
    // same pattern rather than a crooked one.
    paintBucket(painter, chequer(7), kChequerLight, outline, true);
    painter.end();
    return QIcon(pixmap);
}

namespace {

// The two angles that mark a crop on paper, drawn around rect. They overlap
// the way they do on a printer's sheet: each one is a corner that reaches
// past the other, which is what makes the pair read as a frame rather than
// as a plain rectangle.
void paintCropMarks(QPainter &painter, const QRectF &rect, const QColor &color,
                    qreal width, qreal over)
{
    QPen pen(color, width);
    pen.setCapStyle(Qt::SquareCap);
    pen.setJoinStyle(Qt::MiterJoin);
    painter.setPen(pen);
    painter.setBrush(Qt::NoBrush);

    QPainterPath upper;               // from above left, down and to the right
    upper.moveTo(rect.left(), rect.top() - over);
    upper.lineTo(rect.left(), rect.bottom());
    upper.lineTo(rect.right() + over, rect.bottom());
    painter.drawPath(upper);

    QPainterPath lower;               // from the left, right and downwards
    lower.moveTo(rect.left() - over, rect.top());
    lower.lineTo(rect.right(), rect.top());
    lower.lineTo(rect.right(), rect.bottom() + over);
    painter.drawPath(lower);
}

}   // namespace

QIcon cutOut(const QColor &color)
{
    QPixmap pixmap = createPixmap();
    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing, true);
    paintCropMarks(painter, QRectF(19.0, 19.0, 26.0, 26.0), color, 6.5, 13.0);
    painter.end();
    return QIcon(pixmap);
}

QIcon copyOut(const QColor &color)
{
    QPixmap pixmap = createPixmap();
    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing, true);

    // The piece that stays, held back, and the one taken out over it.
    QColor faded = color;
    faded.setAlpha(150);
    QPen thin(faded, 5.0);
    thin.setJoinStyle(Qt::MiterJoin);
    painter.setPen(thin);
    painter.setBrush(Qt::NoBrush);
    painter.drawRect(QRectF(13.0, 27.0, 23.0, 23.0));

    paintCropMarks(painter, QRectF(27.0, 17.0, 23.0, 23.0), color, 6.5, 10.0);
    painter.end();
    return QIcon(pixmap);
}

QIcon plus(const QColor &color)
{
    QPixmap pixmap = createPixmap();
    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing, true);

    painter.setPen(Qt::NoPen);
    painter.setBrush(color);
    painter.drawRoundedRect(QRectF(12.0, 28.0, 40.0, 9.0), 4.0, 4.0);
    painter.drawRoundedRect(QRectF(27.5, 12.5, 9.0, 40.0), 4.0, 4.0);

    painter.end();
    return QIcon(pixmap);
}

QIcon folder(const QColor &color)
{
    QPixmap pixmap = createPixmap();
    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing, true);

    QColor fill = color;
    fill.setAlpha(55);

    // Back panel with tab
    QPainterPath body;
    body.moveTo(9.0, 50.0);
    body.lineTo(9.0, 17.0);
    body.lineTo(25.0, 17.0);
    body.lineTo(31.0, 24.0);
    body.lineTo(55.0, 24.0);
    body.lineTo(55.0, 50.0);
    body.closeSubpath();

    painter.setPen(outlinePen(color, 4.5));
    painter.setBrush(fill);
    painter.drawPath(body);

    // Front flap
    painter.setBrush(Qt::NoBrush);
    painter.drawLine(QPointF(9.0, 32.0), QPointF(55.0, 32.0));

    painter.end();
    return QIcon(pixmap);
}

namespace {

// Body shared by both padlock icons.
void drawLockBody(QPainter &painter, const QColor &color)
{
    painter.setPen(Qt::NoPen);
    painter.setBrush(color);
    painter.drawRoundedRect(QRectF(16.0, 30.0, 32.0, 24.0), 4.5, 4.5);

    // The keyhole is a real cut-out so it looks right on any background.
    painter.save();
    painter.setCompositionMode(QPainter::CompositionMode_Clear);
    painter.setBrush(Qt::black);
    painter.drawEllipse(QPointF(32.0, 40.0), 3.6, 3.6);
    painter.drawRoundedRect(QRectF(30.4, 40.0, 3.2, 8.0), 1.6, 1.6);
    painter.restore();
}

QPen shacklePen(const QColor &color)
{
    QPen pen(color, 5.0);
    pen.setCapStyle(Qt::RoundCap);
    pen.setJoinStyle(Qt::RoundJoin);
    return pen;
}

}   // namespace

QIcon fromPath(const QPainterPath &path, const QColor &accent, const QColor &outline,
               bool filled)
{
    QPixmap pixmap = createPixmap();
    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing, true);

    if (filled) {
        painter.setPen(QPen(outline, 2.5));
        painter.setBrush(accent);
    } else {
        painter.setPen(QPen(accent, 6.0));
        painter.setBrush(Qt::NoBrush);
    }
    painter.drawPath(path);

    painter.end();
    return QIcon(pixmap);
}

QIcon picture(const QColor &color)
{
    QPixmap pixmap = createPixmap();
    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing, true);

    QColor fill = color;
    fill.setAlpha(45);
    painter.setPen(outlinePen(color, 4.0));
    painter.setBrush(fill);
    painter.drawRoundedRect(QRectF(10.0, 16.0, 44.0, 32.0), 4.0, 4.0);

    // A hill and a sun, the usual shorthand for a picture.
    painter.setPen(Qt::NoPen);
    painter.setBrush(color);
    painter.drawEllipse(QPointF(22.0, 27.0), 4.5, 4.5);

    QPainterPath hill;
    hill.moveTo(14.0, 44.0);
    hill.lineTo(27.0, 31.0);
    hill.lineTo(38.0, 44.0);
    hill.closeSubpath();
    hill.moveTo(32.0, 44.0);
    hill.lineTo(42.0, 35.0);
    hill.lineTo(50.0, 44.0);
    hill.closeSubpath();
    painter.drawPath(hill);

    painter.end();
    return QIcon(pixmap);
}

// Curved arrow, mirrored for the redo icon.
//
// The head is a triangle pointing straight left and the shaft meets it with a
// straight piece, so the direction stays readable. A shaft that curves away
// right at the head would make the tip look as though it pointed downwards.
QIcon curvedArrow(const QColor &color, bool mirrored)
{
    QPixmap pixmap = createPixmap();
    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing, true);

    if (mirrored) {
        painter.translate(64.0, 0.0);
        painter.scale(-1.0, 1.0);
    }

    // Straight along the top towards the head, then round to the right and
    // down into the tail.
    QPainterPath shaft;
    shaft.moveTo(26.0, 21.0);
    shaft.lineTo(38.0, 21.0);
    shaft.cubicTo(52.0, 21.0, 57.0, 34.0, 51.0, 44.0);
    shaft.cubicTo(48.0, 49.0, 43.0, 52.0, 38.0, 54.0);

    QPen pen(color, 7.0);
    pen.setCapStyle(Qt::RoundCap);
    pen.setJoinStyle(Qt::RoundJoin);
    painter.setPen(pen);
    painter.setBrush(Qt::NoBrush);
    painter.drawPath(shaft);

    // Head, pointing left.
    QPainterPath head;
    head.moveTo(8.0, 21.0);
    head.lineTo(28.0, 9.5);
    head.lineTo(28.0, 32.5);
    head.closeSubpath();

    painter.setPen(Qt::NoPen);
    painter.setBrush(color);
    painter.drawPath(head);

    painter.end();
    return QIcon(pixmap);
}

namespace {

// An arrow pointing away from a line: up means out in front of the rest of
// the drawing, down means behind it.
QIcon stackArrow(const QColor &color, bool forward)
{
    QPixmap pixmap = createPixmap();
    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing, true);

    if (!forward) {
        painter.translate(0.0, 64.0);
        painter.scale(1.0, -1.0);
    }

    QPen pen(color, 7.0);
    pen.setCapStyle(Qt::RoundCap);
    painter.setPen(pen);
    painter.drawLine(QPointF(12.0, 54.0), QPointF(52.0, 54.0));   // the others
    painter.drawLine(QPointF(32.0, 44.0), QPointF(32.0, 22.0));   // the shaft

    QPolygonF head;
    head << QPointF(32.0, 8.0) << QPointF(47.0, 26.0) << QPointF(17.0, 26.0);
    painter.setPen(Qt::NoPen);
    painter.setBrush(color);
    painter.drawPolygon(head);

    painter.end();
    return QIcon(pixmap);
}

}   // namespace

QIcon exactLine(const QColor &color)
{
    QPixmap pixmap = createPixmap();
    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing, true);

    QPen pen(color, 5.0);
    pen.setCapStyle(Qt::RoundCap);
    painter.setPen(pen);

    // The base line and the slanted one that rises from it.
    painter.drawLine(QPointF(10.0, 52.0), QPointF(50.0, 52.0));
    painter.drawLine(QPointF(10.0, 52.0), QPointF(48.0, 20.0));

    // The arc between them, which is what makes it an angle rather than a
    // corner.
    QPen thin(color, 3.5);
    thin.setCapStyle(Qt::RoundCap);
    painter.setPen(thin);
    painter.setBrush(Qt::NoBrush);
    painter.drawArc(QRectF(-2.0, 40.0, 48.0, 24.0), 0 * 16, 40 * 16);

    painter.end();
    return QIcon(pixmap);
}

QIcon swatch(const QColor &color, int size)
{
    QPixmap pixmap(size, size);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);

    // The chequer is drawn first and the colour over it. An opaque colour
    // covers it completely, so this costs nothing where there is nothing to
    // show, and a transparent one lets it come through exactly as much as it
    // lets anything else through.
    fillChequer(painter, size);
    painter.fillRect(0, 0, size, size, color);

    painter.setPen(QPen(kSwatchEdge, 1.0));
    painter.setBrush(Qt::NoBrush);
    painter.drawRect(0, 0, size - 1, size - 1);
    painter.end();

    return QIcon(pixmap);
}

QBrush chequer(int square)
{
    const int side = qMax(2, square);
    QPixmap tile(side * 2, side * 2);
    QPainter painter(&tile);
    painter.fillRect(0, 0, side, side, kChequerLight);
    painter.fillRect(side, side, side, side, kChequerLight);
    painter.fillRect(side, 0, side, side, kChequerDark);
    painter.fillRect(0, side, side, side, kChequerDark);
    painter.end();
    return QBrush(tile);
}

QIcon transparentPage(int size)
{
    const int side = qMax(12, size);
    QPixmap pixmap(side, side);
    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing, true);

    // The chequer is the page that is no longer there; the disc on it is
    // what was drawn, which stays. Together they say what the button is
    // about. A plain square would only say "a colour", which is the button
    // standing next to it.
    fillChequer(painter, side);

    const qreal inset = side * 0.22;
    painter.setPen(Qt::NoPen);
    painter.setBrush(kSwatchEdge);
    painter.drawEllipse(QRectF(inset, inset, side - inset * 2.0, side - inset * 2.0));

    painter.setPen(QPen(kSwatchEdge, 1.0));
    painter.setBrush(Qt::NoBrush);
    painter.drawRect(0, 0, side - 1, side - 1);
    painter.end();

    return QIcon(pixmap);
}

QIcon stackForward(const QColor &color)
{
    return stackArrow(color, true);
}

QIcon stackBackward(const QColor &color)
{
    return stackArrow(color, false);
}

QIcon undo(const QColor &color)
{
    return curvedArrow(color, false);
}

QIcon redo(const QColor &color)
{
    return curvedArrow(color, true);
}

QIcon lockClosed(const QColor &color)
{
    QPixmap pixmap = createPixmap();
    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing, true);

    // Shackle: both legs reach down to the body.
    QPainterPath shackle;
    shackle.moveTo(23.0, 31.0);
    shackle.lineTo(23.0, 26.0);
    shackle.arcTo(QRectF(23.0, 15.0, 18.0, 18.0), 180.0, -180.0);
    shackle.lineTo(41.0, 31.0);

    painter.setPen(shacklePen(color));
    painter.setBrush(Qt::NoBrush);
    painter.drawPath(shackle);

    drawLockBody(painter, color);

    painter.end();
    return QIcon(pixmap);
}

QIcon lockOpen(const QColor &color)
{
    QPixmap pixmap = createPixmap();
    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing, true);

    // Shackle swung open: the right leg stops above the body.
    QPainterPath shackle;
    shackle.moveTo(23.0, 31.0);
    shackle.lineTo(23.0, 24.0);
    shackle.arcTo(QRectF(23.0, 13.0, 18.0, 18.0), 180.0, -180.0);
    shackle.lineTo(41.0, 24.0);

    painter.setPen(shacklePen(color));
    painter.setBrush(Qt::NoBrush);
    painter.drawPath(shackle);

    drawLockBody(painter, color);

    painter.end();
    return QIcon(pixmap);
}

}   // namespace Icons
