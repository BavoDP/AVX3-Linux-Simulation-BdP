import QtQuick 2.3

StandardText
{
    property int value
    property int min
    property int max
    property string format: "%1"
    readonly property int isValid: ( ( min <= value ) && ( value <= max ) )
    text: isValid ? format.arg( value )  : "-"
}

