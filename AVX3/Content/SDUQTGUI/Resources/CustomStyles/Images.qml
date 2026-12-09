pragma Singleton
import QtQuick 2.5

QtObject
{
    id: hjImagesID

    //Default is the images folder. This is updated by Main.qml when it needs different path
    property string path: "qrc:/Images/"

}
