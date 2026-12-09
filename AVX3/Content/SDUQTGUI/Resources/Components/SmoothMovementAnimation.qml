import QtQuick 2.5

PropertyAnimation
{
    // Most things that move have an update rate of 100ms
    // Animating for 100ms means that it will be just as accurate,
    // but smoother.
    easing.type: Easing.InOutQuad
    duration: 100
}
