#pragma once

#include <QBrush>
#include <QCursor>
#include <QIcon>

class QPainter;
class QPainterPath;

class QColor;

// Every tool icon is drawn at run time. That way the project needs no image
// files and the icons follow the text colour of the current theme.
namespace Icons {

QIcon pointer(const QColor &color);   // Selection: mouse pointer

// Brush whose bristles carry the currently chosen drawing colour. The
// outline keeps very light colours visible on a light background.
QIcon brush(const QColor &accent, const QColor &outline);
QIcon line(const QColor &color);      // Line

// A line given by numbers: the line with the angle it makes marked at its
// foot, the way a drawing is dimensioned.
QIcon exactLine(const QColor &color);

// Two-tone eraser in the style of a classic Pelikan block. The colour given
// is used for the outline, so it follows the theme.
QIcon eraser(const QColor &outline);
QIcon text(const QColor &color);      // Text

// Paint bucket pouring the currently chosen colour. As with the brush, the
// outline follows the theme so the icon reads on any background.
QIcon bucket(const QColor &accent, const QColor &outline);

// The same bucket in its erasing mode: what it pours is the chequer that
// stands for nothing being there, so the picture says what the tool does.
QIcon eraseBucket(const QColor &outline);

// Taking a rectangular piece out of the drawing: the two overlapping angles
// that mark a crop on paper, around the area they would take.
QIcon cutOut(const QColor &color);

// The same, with the piece shown twice: copying it out leaves the drawing
// as it was.
QIcon copyOut(const QColor &color);
QIcon plus(const QColor &color);      // New
QIcon folder(const QColor &color);    // Open
QIcon picture(const QColor &color);   // an image object in the list

// Draws a ready made outline as an icon, used for the shape menu.
QIcon fromPath(const QPainterPath &path, const QColor &accent, const QColor &outline,
               bool filled);

// The usual curved arrows for undo and redo.
// The colour as it is shown on a button: drawn over the chequer that stands
// for what is not there, so a colour you can see through looks like one.
QIcon swatch(const QColor &color, int size = 24);

// The chequer that stands for nothing being there, as a brush: light grey and
// off-white squares of the given side length, the same two colours the colour
// button already shows behind a transparent colour. The canvas paints a
// transparent background with it.
QBrush chequer(int square = 12);

// The transparent background as a button: a filled disc, standing for what
// has been drawn, over the chequer that stands for the page behind it being
// gone. The disc is what keeps this apart from a plain colour swatch.
QIcon transparentPage(int size = 24);

// Moving an object through the stack: a plain arrow over a line that stands
// for the rest of the drawing.
QIcon stackForward(const QColor &color);
QIcon stackBackward(const QColor &color);

QIcon undo(const QColor &color);
QIcon redo(const QColor &color);

// Circular arrow, drawn into the current painter around the origin. Used both
// for the rotation handle and for the mouse cursor while turning.
void drawRotationArrow(QPainter &painter, qreal radius, const QColor &color, qreal width);

// The same arrow as a cursor.
QCursor rotationCursor();

// Aspect ratio lock: closed and open padlock.
QIcon lockClosed(const QColor &color);
QIcon lockOpen(const QColor &color);

}   // namespace Icons
