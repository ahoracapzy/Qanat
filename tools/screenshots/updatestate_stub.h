#pragma once
#include <QObject>
#include <QQmlEngine>
namespace UpdateState
{
    Q_NAMESPACE
    enum class State { Idle = 0, Downloading, ReadyToInstall, DownloadError };
    Q_ENUM_NS(State)
    inline void declareQmlUpdateStateEnum()
    {
        qmlRegisterUncreatableMetaObject(UpdateState::staticMetaObject, "UpdateState", 1, 0, "UpdateState", "Error: only enums");
    }
}
