module;

#include <QtCore/QByteArray>
#include <QtCore/QCoreApplication>
#include <QtCore/QEvent>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QIODevice>
#include <QtCore/QLatin1Char>
#include <QtCore/QLatin1String>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTime>
#include <QtCore/QTimerEvent>
#include <QtCore/qtypes.h>

export module qt_core;

import std;

export using ::QByteArray;
export using ::QCoreApplication;
export using ::QEvent;
export using ::QFile;
export using ::QFileInfo;
export using ::QIODevice;
export using ::QMetaObject;
export using ::QLatin1Char;
export using ::QLatin1String;
export using ::QList;
export using ::QObject;
export using ::QString;
export using ::QTime;
export using ::QTimerEvent;
export using ::qint64;
export using ::tst_QList;

// Free functions, not members, so exporting the class does not export them.
export using ::operator+;

// u"..." has static storage, so the QString can alias it without a copy.
// N includes the terminating null; fromRawData wants the character count.
export template <std::size_t N>
[[nodiscard]] QString qStringFromRawData(const char16_t (&literal)[N]) noexcept
{
    static_assert(N > 0);
    return QString::fromRawData(literal, qsizetype(N - 1));
}
