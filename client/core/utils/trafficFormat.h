#ifndef TRAFFICFORMAT_H
#define TRAFFICFORMAT_H

#include <QString>
#include <QtGlobal>

// Text helpers for the live traffic panel. Units (KB, MB) are international and are not
// translated on purpose.
namespace trafficFormat
{
    // 1536 -> "1.5 KB", 0 -> "0 B"
    inline QString bytes(quint64 value)
    {
        static const char *const units[] = { "B", "KB", "MB", "GB", "TB" };
        double v = static_cast<double>(value);
        int unit = 0;
        while (v >= 1024.0 && unit < 4) {
            v /= 1024.0;
            ++unit;
        }
        if (unit == 0) {
            return QStringLiteral("%1 B").arg(value);
        }
        return QStringLiteral("%1 %2").arg(v, 0, 'f', v >= 100.0 ? 0 : (v >= 10.0 ? 1 : 2)).arg(QLatin1String(units[unit]));
    }

    // Bytes per second -> "2.30 MB/s"
    inline QString speed(double bytesPerSecond)
    {
        if (bytesPerSecond < 0.0) {
            bytesPerSecond = 0.0;
        }
        return bytes(static_cast<quint64>(bytesPerSecond)) + QStringLiteral("/s");
    }

    // 3725 seconds -> "01:02:05". Hours keep growing past 99 on purpose (no wrap-around).
    inline QString duration(qint64 seconds)
    {
        if (seconds < 0) {
            seconds = 0;
        }
        const qint64 h = seconds / 3600;
        const qint64 m = (seconds % 3600) / 60;
        const qint64 s = seconds % 60;
        return QStringLiteral("%1:%2:%3")
                .arg(h, 2, 10, QLatin1Char('0'))
                .arg(m, 2, 10, QLatin1Char('0'))
                .arg(s, 2, 10, QLatin1Char('0'));
    }
}

#endif // TRAFFICFORMAT_H
