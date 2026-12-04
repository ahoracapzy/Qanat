#pragma once
#include <QDebug>
class Logger {
public:
    explicit Logger(const char *) {}
    QDebug info() const { return QDebug(QtDebugMsg).noquote() ; }
    QDebug error() const { return QDebug(QtDebugMsg).noquote(); }
};
