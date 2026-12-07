#include "debug.h"

#include <QtCore/QCoreApplication>
#include <QtCore/QDateTime>
#include <QtCore/QDir>
#include <QtCore/QFile>

namespace {
    const QLatin1String defaultLogFileName ("debug-vpn-client.txt");
    const QLatin1String categorySeparator ("=====================================================================");
    const QLatin1String errorSeparator ("---------------------------------------------------------------------");
}

bool Debug::debugEnabled = false;
QString Debug::debugPath;
int Debug::debugLevel = DebugLevel::None;
bool Debug::dateTimeEnabled = false;
bool Debug::mSecsEnabled = false;
QStack<QString> Debug::debugCategories;

Debug::Debug()
{
}

void Debug::enableDebugging(const bool &flag)
{
    debugEnabled = flag;
}

void Debug::setDebugPath(const QString &path)
{
    if (path.isEmpty()) {
        return;
    }

    QString tmp (QDir::fromNativeSeparators(path));
    if (!tmp.endsWith(QLatin1Char('/'))) {
        tmp += QLatin1Char('/');
    }

    debugPath = tmp;
}

void Debug::addCategory(const QString &cat)
{
    if (cat.isEmpty()) {
        return;
    }

    debugCategories.push(cat);
    log(categorySeparator, DebugLevel::Category);
    log(QLatin1String("Category: ") + debugCategories.top() + QLatin1String(" now started."), DebugLevel::Category);
    log(categorySeparator, DebugLevel::Category);
}

void Debug::setDebugLevel(DebugLevel::Level level)
{
    debugLevel = level;
}

void Debug::enableDateTime(const bool &flag)
{
    dateTimeEnabled = flag;
}

void Debug::enableMSecs(const bool &flag)
{
    mSecsEnabled = flag;
    if (flag) {
        dateTimeEnabled = true;
    }
}

void Debug::endCategory()
{
    if (debugCategories.isEmpty()) {
        return;
    }

    log(categorySeparator, DebugLevel::Category);
    log(QLatin1String("Category: ") + debugCategories.top() + QLatin1String(" now ended."), DebugLevel::Category);
    log(categorySeparator, DebugLevel::Category);
    debugCategories.pop();
}

void Debug::clearCategories()
{
    log(categorySeparator, DebugLevel::Category);
    log(QLatin1String("All categories now ended."), DebugLevel::Category);
    log(categorySeparator, DebugLevel::Category);
    debugCategories.clear();
}

void Debug::log(const QString &message, DebugLevel::Level level, const QString &filename)
{
    if (!debugEnabled) {
        return;
    }

    QString timeStamp;
    if (dateTimeEnabled) {
        timeStamp = QDateTime::currentDateTime().toString(mSecsEnabled
                                                          ? QLatin1String("dd.MM.yyyy hh:mm:ss.zzz")
                                                          : QLatin1String("dd.MM.yyyy hh:mm:ss"));
    }

    if (debugPath.isEmpty()) {
        setDebugPath(QCoreApplication::applicationDirPath());
    }

    QDir debugDir (debugPath);
    if (!debugDir.exists() && !debugDir.mkpath(debugPath)) {
        return;
    }

    // Nested categories are indented by one tab each
    QString indent (debugCategories.size(), QLatin1Char('\t'));

    QString levelName;
    switch (level) {
        case DebugLevel::Error:
            levelName = QLatin1String("Error");
            if (debugLevel == DebugLevel::Error) {
                indent.clear();
            }
            break;
        case DebugLevel::Category:
            levelName = QLatin1String("Category");
            break;
        case DebugLevel::Function:
            levelName = QLatin1String("Function");
            break;
        case DebugLevel::Comment:
            levelName = QLatin1String("Comment");
            break;
        case DebugLevel::Database:
            levelName = QLatin1String("Database");
            break;
        case DebugLevel::Debug:
            levelName = QLatin1String("Debug");
            break;
        case DebugLevel::Construktor:
            levelName = QLatin1String("Construktor");
            break;
        case DebugLevel::Destruktor:
            levelName = QLatin1String("Destruktor");
            break;
        default:
            levelName = QLatin1String("ALL");
    }

#ifdef Q_OS_WIN
    const QLatin1String lineFeed ("\r\n");
#else
    const QLatin1String lineFeed ("\n");
#endif

    QFile debugFile (debugPath + (filename.isEmpty() ? QString(defaultLogFileName) : filename));
    if (debugFile.open(QIODevice::WriteOnly | QIODevice::Append)) {
        const QString line (indent + timeStamp + QLatin1String(" ") + levelName + QLatin1String(" -> ") + message + lineFeed);
        debugFile.write(line.toUtf8());
        debugFile.close();
    }
}

void Debug::error(const QString &message, const QString &filename)
{
    log(errorSeparator, DebugLevel::Error, filename);
    log(message, DebugLevel::Error, filename);
    log(errorSeparator, DebugLevel::Error, filename);
}

void Debug::function(const QString &message, const QString &filename)
{
    log(message, DebugLevel::Function, filename);
}
