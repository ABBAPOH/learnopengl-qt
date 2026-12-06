module;

#include <QtCore/QString>

#include <cstddef>

#include <QtGui/QCursor>
#include <QtGui/QFocusEvent>
#include <QtGui/QGuiApplication>
#include <QtGui/QImage>
#include <QtGui/QKeyEvent>
#include <QtGui/QMatrix4x4>
#include <QtGui/QMouseEvent>
#include <QtGui/QSurfaceFormat>
#include <QtGui/QVector2D>
#include <QtGui/QVector3D>
#include <QtGui/QWheelEvent>
#include <QtGui/QWindow>

export module qt_gui;

export using ::QString;

// u"..." has static storage, so the QString can alias it without a copy.
// N includes the terminating null; fromRawData wants the character count.
export template <std::size_t N>
[[nodiscard]] QString qStringFromRawData(const char16_t (&literal)[N]) noexcept
{
    static_assert(N > 0);
    return QString::fromRawData(literal, qsizetype(N - 1));
}

export using ::QCursor;
export using ::QFocusEvent;
export using ::QGuiApplication;
export using ::QImage;
export using ::QKeyEvent;
export using ::QMatrix4x4;
export using ::QMouseEvent;
export using ::QSurfaceFormat;
export using ::QVector2D;
export using ::QVector3D;
export using ::QWheelEvent;
export using ::QWindow;
