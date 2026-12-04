#pragma once
#include <QObject>
#include "core/utils/errorCodes.h"
namespace Vpn {
enum ConnectionState { Unknown, Disconnected, Preparing, Connecting, Connected, Disconnecting, Reconnecting, Error };
}
