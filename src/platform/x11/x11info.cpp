// SPDX-License-Identifier: GPL-3.0-or-later

#include "x11info.h"

#include <QGuiApplication>

#if QT_VERSION < QT_VERSION_CHECK(6,0,0)
#   include <QX11Info>
#else
#   include <QtGui/private/qtx11extras_p.h>
#endif

#include <X11/Xlib.h>

bool X11Info::isPlatformX11()
{
    return QGuiApplication::platformName() == QStringLiteral("xcb");
}

Display *X11Info::display()
{
    return QX11Info::display();
}

unsigned long X11Info::timestamp()
{
    // Use the timestamp of the last X event processed by Qt instead of CurrentTime (0).
    // Focus-stealing prevention in some window managers (e.g. Marco/Metacity) silently
    // ignores focus requests carrying an untrusted CurrentTime timestamp.
    return QX11Info::appTime();
}
