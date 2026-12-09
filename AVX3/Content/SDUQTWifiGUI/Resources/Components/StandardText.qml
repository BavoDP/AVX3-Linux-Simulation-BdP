import QtQuick 2.5
import "../CustomStyles"

Text
{
	// PENDING: Duplicated from the SDUQTGUI's StandardText
	// Decision to be made whether these stay independent or we make
	// a Common/Resources directory for AVX3 QML Applications
    FontLoader { id: roboto; source:"qrc:/Fonts/Roboto-Regular.ttf"}
    font.pointSize: 12
    font.family: roboto.name
    horizontalAlignment: Text.AlignHCenter
    color: Colours.white
    wrapMode: Text.WordWrap
}
