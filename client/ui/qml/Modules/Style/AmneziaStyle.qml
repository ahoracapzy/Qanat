pragma Singleton

import QtQuick

QtObject {
    property QtObject color: QtObject {
        readonly property color transparent: 'transparent'

        readonly property color textPrimary: '#FAFAFA'
        readonly property color textSecondary: '#E4E4E7'
        readonly property color textTertiary: '#A1A1AA'
        readonly property color textQuaternary: '#86868F'
        readonly property color textInverted: '#09090B'
        readonly property color textAccent: '#C4B5FD'
        readonly property color textInfoInverse: '#4338CA'
        readonly property color textStaticWhite: '#FFFFFF'

        readonly property color bgBase: '#0E0D18'
        readonly property color bgSurface: '#15132A'
        readonly property color bgSurfaceAlt: '#1D1B36'
        readonly property color bgSheet: '#2A2748'
        readonly property color bgPanel: '#3A3660'
        readonly property color bgPanelAlt: '#4C4780'
        readonly property color bgOverlay: '#8009090B'
        readonly property color bgStateLayer: '#14FAFAFA'
        readonly property color bgStateLayerPressed: '#1AFAFAFA'
        readonly property color bgStateLayerAccent: '#14C4B5FD'
        readonly property color bgSurfaceInverse: '#E4E4E7'
        readonly property color bgSurfaceInverseAlt: '#D4D4D8'
        readonly property color bgControlTrack: '#1D1B36'
        readonly property color bgField: '#1D1B36'
        readonly property color bgSelected: '#1D1B36'
        readonly property color bgAccentSubtle: '#4D6D28D9'
        readonly property color bgStaticWhite: '#FFFFFF'

        readonly property color bgAction: '#DDD6FE'
        readonly property color bgActionHover: '#C4B5FD'
        readonly property color bgActionPress: '#A78BFA'

        readonly property color borderFaint: '#2A2748'
        readonly property color borderSoft: '#3A3660'
        readonly property color borderMedium: '#4C4780'
        readonly property color borderBold: '#A1A1AA'
        readonly property color borderEmphasis: '#E4E4E7'
        readonly property color borderAccent: '#C4B5FD'
        readonly property color borderField: '#4C4780'
        readonly property color borderFocus: '#E4E4E7'

        readonly property color accentLight: '#C4B5FD'
        readonly property color accentDefault: '#8B5CF6'
        readonly property color accentDark: '#6D28D9'
        readonly property color accentDeep: '#2E1065'

        readonly property color statusDestructive: '#F87171'
        readonly property color statusWarning: '#EAB308'
        readonly property color statusSuccess: '#4ADE80'

        readonly property color promoRecommendation: '#818CF8'
        readonly property color promoUpdate: '#818CF8'
        readonly property color promoOverlay: '#148B5CF6'
        readonly property color promoPink: '#DB2777'
        readonly property color promoPinkDeep: '#9D174D'

        readonly property color iconDefault: '#E4E4E7'
        readonly property color iconSecondary: '#A1A1AA'
        readonly property color iconTertiary: '#3A3660'
        readonly property color iconInverted: '#09090B'

        readonly property color shadowLayer1: '#26000000'
        readonly property color shadowLayer2: '#4D000000'
        readonly property color shadowGlow: '#7C5CFF'
    }
}
