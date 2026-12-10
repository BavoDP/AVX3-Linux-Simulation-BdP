import QtQuick 2.5

Loader
{
    id: rootID
    anchors.fill: parent
    visible: false
    // If made visible, finish the load ASAP!
    asynchronous: !visible
    // But keep it transparent until it has actually loaded
    opacity: ( status == Loader.Ready ) ? 1.0 : 0.0
}