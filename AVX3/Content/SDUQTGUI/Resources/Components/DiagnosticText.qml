import QtQuick 2.5
import "../CustomStyles"


StandardText
{
    id: rootID
    property string label: ""
    property string value: ""
    property bool isValid: true
    property string units: ""

    horizontalAlignment: Text.AlignLeft
    // Don't wrap
    wrapMode: Text.NoWrap

    text: rootID.label ? rootID.isValid ?
            "%1: %2%3".arg(label).arg( value ).arg( units ) :
            "%1: --%2".arg(label).arg( units )
            : rootID.isValid ?
            "%1%2".arg( value ).arg( units ) :
            "--%1".arg( units )
}
