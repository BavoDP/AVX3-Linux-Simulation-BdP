pragma Singleton
import QtQuick 2.5

QtObject
{
    id: hjColoursID

    readonly property color nvisWhite: "#007000"
    readonly property color nvisLightBlue: "#007000"
    readonly property color nvisBlue: "#007000"
    readonly property color nvisDarkBlue: "#003000"
    readonly property color nvisHjBlue: "#000000"

    // Colours chosen to balance against the base colours:
    readonly property color nvisYellow: "#009000"
    readonly property color nvisPortRed: "#007000"
    readonly property color nvisStbdGreen: "#007000"
    readonly property color nvisDarkGrey: "#002800"
    readonly property color nvisMenuBlue: "#000000"
    readonly property color nvisMenuRed: "#000000"
    readonly property color nvisMenuDarkBlue: "#000000"
    readonly property color nvisMenuLightBlue: "#000000"
    readonly property color nvisMenuDarkPurpleBlue: "#000000"
    readonly property color nvisGrey: "#004000"
    readonly property color nvisLightGrey: "#007000"

    // Standard primary colours:
    readonly property color nvisBlack: "#000000"
    readonly property color nvisRed: "#005000"
    readonly property color nvisOrange: "#005000"
    readonly property color nvisGreen: "#007000"

    // Base colours (from Hamilton Jet Logo):
    readonly property color standardWhite: "#fbfbfb"
    readonly property color standardLightBlue: "#98b9c2"
    readonly property color standardBlue: "#57b1c7"
    readonly property color standardDarkBlue: "#1c4654"
    readonly property color standardHjBlue: "#008EB3"

    // Colours chosen to balance against the base colours:
    readonly property color standardYellow: "#ffc84b"
    readonly property color standardPortRed: "#d10000"
    readonly property color standardStbdGreen: "#00b400"
    readonly property color standardDarkGrey: "#282828"
    readonly property color standardMenuBlue: "#135969"
    readonly property color standardMenuRed: "#aa2b1a"
    readonly property color standardMenuDarkBlue: "#063d6e"
    readonly property color standardMenuLightBlue: "#98b9c2"
    readonly property color standardMenuDarkPurpleBlue: "#30106b"

    // Colours from the plastics (see http://hamctl/trac/wiki/GrivoryGv )
    readonly property color standardGrey: "#3d4242"
    readonly property color standardLightGrey: "#767a7d"

    // Standard primary colours:
    readonly property color standardBlack: "#000000"
    readonly property color standardRed: "#b40000"
    readonly property color standardOrange: "#ee7100"
    readonly property color standardGreen: "#007000"

    // PENDING: FiFi: No night vision version on this colour (yet). Phase 3
    readonly property color darkOrange: "#c15811"

    // EHX colours:
    // PENDING:-NVIS: (AlexM). Not in NightVision Demo Colours
    // Colour codes are from EHDU Figma. Note that these are also used on electric only vessels!
    readonly property color hybridDarkBlue: "#38557A"
    readonly property color hybridGreen: "#1FD655"
    readonly property color hybridOrange: "#F57C00"
    readonly property color hybridBlue: "#0288D1"
    readonly property color hybridDarkGreen: "#008D3F"
    readonly property color hybridRed: "#FF0000"
    readonly property color hybridBlack: "#262525"
    readonly property color hybridWhite: "#F5F7F8"
    readonly property color hybridLightBlue: "#31A2F4"
    readonly property color hybridTeal: "#449DB4"
    readonly property color hybridDarkGrey: "#625D5D"
    readonly property color hybridBrown: "#BB7D06"
    readonly property color hybridOfflineGreen: "#1A6735"
    readonly property color hybridOfflineOrange: "#704313"
    readonly property color hybridOfflineRed: "#741113"
    // Derived Colours
    readonly property color hybridFault: hybridRed
    readonly property color hybridOnline: hybridWhite
    readonly property color hybridOffline: hybridDarkGrey


    readonly property color transparent: "#00000000"
    // Base colours (from Hamilton Jet Logo):
    readonly property color white: nightVisionColourModeIsEnabled ? nvisWhite : standardWhite
    readonly property color lightBlue: nightVisionColourModeIsEnabled ? nvisLightBlue : standardLightBlue
    readonly property color blue: nightVisionColourModeIsEnabled ? nvisBlue : standardBlue
    readonly property color darkBlue: nightVisionColourModeIsEnabled ? nvisDarkBlue : standardDarkBlue
    readonly property color hjBlue: nightVisionColourModeIsEnabled ? nvisHjBlue : standardHjBlue

    // Colours chosen to balance against the base colours:
    readonly property color yellow: nightVisionColourModeIsEnabled ? nvisYellow : standardYellow
    readonly property color portRed: nightVisionColourModeIsEnabled ? nvisPortRed : standardPortRed
    readonly property color stbdGreen: nightVisionColourModeIsEnabled ? nvisStbdGreen : standardStbdGreen
    readonly property color darkGrey: nightVisionColourModeIsEnabled ? nvisDarkGrey : standardDarkGrey
    readonly property color menuBlue: nightVisionColourModeIsEnabled ? nvisMenuBlue : standardMenuBlue
    readonly property color menuRed: nightVisionColourModeIsEnabled ? nvisMenuRed : standardMenuRed
    readonly property color menuDarkBlue: nightVisionColourModeIsEnabled ? nvisMenuDarkBlue : standardMenuDarkBlue
    readonly property color menuLightBlue: nightVisionColourModeIsEnabled ? nvisMenuLightBlue : standardMenuLightBlue
    readonly property color menuDarkPurpleBlue: nightVisionColourModeIsEnabled ? nvisMenuDarkPurpleBlue : standardMenuDarkPurpleBlue

    // PENDING:-NVIS: (AlexM). Not in NightVision Demo Colour. This is used in BatteryStatusIndicator
    readonly property color darkYellow: "#fff44b"

    // Colours from the plastics (see http://hamctl/trac/wiki/GrivoryGv )
    readonly property color grey: nightVisionColourModeIsEnabled ? nvisGrey : standardGrey
    readonly property color lightGrey: nightVisionColourModeIsEnabled ? nvisLightGrey : standardLightGrey

    // Standard primary colours:
    readonly property color black: nightVisionColourModeIsEnabled ? nvisBlack : standardBlack
    readonly property color red: nightVisionColourModeIsEnabled ? nvisRed : standardRed
    readonly property color orange: nightVisionColourModeIsEnabled ? nvisOrange : standardOrange
    readonly property color green: nightVisionColourModeIsEnabled ? nvisGreen : standardGreen


    // Indicator Area specific colours
    // In NVIS, Indicator colours are not direct replacement of nvis equivalent from its standard colour.
    //  - ColourBar should match the Softkey background which is grey
    //  - The Alarm area will have a background colours which is bright green to indicate an Alarm, Warning
    //  - The Propulsion area will have a background colours which is bright green to indicate in LC, BU, ED and Throttle Shutdown
    //      the LowRPM icon should have NVIS colour black for easy visibility with the background colour being bright green
    //  - Control Area remains the same colour when 'not-in-control", station locked state and on its default state
    //
    readonly property color indicatorNVISBrightGreen: "#009000"
    readonly property color indicatorAreaGreen: nightVisionColourModeIsEnabled ? grey : standardGreen

    // Both used in Indicator Alarm and Propulsion areas
    readonly property color indicatorAlarmBackground: nightVisionColourModeIsEnabled ? indicatorNVISBrightGreen : standardBlack
    readonly property color indicatorAlarmText: nightVisionColourModeIsEnabled ? nvisBlack : standardWhite
    readonly property color indicatorAlarmColourBarRed: nightVisionColourModeIsEnabled ? indicatorNVISBrightGreen : standardRed
    readonly property color indicatorAlarmColourBarOrange: nightVisionColourModeIsEnabled ? indicatorNVISBrightGreen : standardOrange
    readonly property color indicatorSeparatorLightBlue: nightVisionColourModeIsEnabled ? nvisBlack : standardLightBlue

    // Indicator Control area specific
    readonly property color indicatorControlLightGrey: nightVisionColourModeIsEnabled ? grey : standardLightGrey
    readonly property color indicatorControlOrange: nightVisionColourModeIsEnabled ? grey : standardOrange

    readonly property color softkeyBackgroundNVISGrey: "#002000"
    readonly property color softkeyBackgroundGrey: nightVisionColourModeIsEnabled ? softkeyBackgroundNVISGrey : grey


    property bool nightVisionColourModeIsEnabled: false
}
