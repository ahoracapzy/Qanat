#pragma once
class SecureAppSettingsRepository {
public:
    bool autoHeal = true;
    bool autoSwitch = true;
    bool isAutoHealEnabled() const { return autoHeal; }
    bool isAutoSwitchProtocolEnabled() const { return autoSwitch; }
};
