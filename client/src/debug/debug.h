#ifndef CLIENT_DEBUG_DEBUG_H
#define CLIENT_DEBUG_DEBUG_H

#include <QtCore/QStack>
#include <QtCore/QString>

// Same includes as service/debug.h: client sources may rely on them transitively.
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QSystemTrayIcon>
#include <QtCore/QEvent>
#include <QtGui/QShowEvent>
#include <QtGui/QMovie>
#include <QtCore/QDateTime>
#include <QtCore/QDir>

// File logger of the client. Same interface as service/debug.h; the client
// writes to "debug-vpn-client.txt" in the configured debug path.
//
// Usage:
//      Debug::setDebugPath(path);          // defaults to the application directory
//      Debug::setDebugLevel(DebugLevel::Debug);
//      Debug::enableMSecs(true);           // also enables the date/time stamp
//      Debug::enableDebugging(true);       // nothing is written while disabled
//
//      Debug::log(QLatin1String("Message"));
//      Debug::error(QLatin1String("Error"));

namespace DebugLevel {
    enum Level {
        None,
        Error,
        Category,
        Function,
        Comment,
        Database,
        Debug,
        Construktor,
        Destruktor,
        All
    };
}

class Debug
{
public:
    // Turn logging on or off
    static void enableDebugging (const bool &flag);
    // Directory the log files are written to
    static void setDebugPath (const QString &path);
    // Start a nested category (indents following messages)
    static void addCategory (const QString &cat);
    // Current log level
    static void setDebugLevel (DebugLevel::Level level);
    // Prefix messages with date and time
    static void enableDateTime (const bool &flag);
    // Add milliseconds to the time stamp (implies enableDateTime)
    static void enableMSecs (const bool &flag);
    // End the current category
    static void endCategory ();
    // End all categories
    static void clearCategories ();

    // Write a log message
    static void log (const QString &message, DebugLevel::Level level=DebugLevel::Comment, const QString &filename=QString());
    // Wrapper for error messages
    static void error (const QString &message, const QString &filename=QString());
    // Wrapper for function traces
    static void function (const QString &message, const QString &filename=QString());

private:
    Debug ();

    static bool debugEnabled;
    static QString debugPath;
    static int debugLevel;
    static bool dateTimeEnabled;
    static bool mSecsEnabled;
    static QStack<QString> debugCategories;
};

#endif // CLIENT_DEBUG_DEBUG_H
