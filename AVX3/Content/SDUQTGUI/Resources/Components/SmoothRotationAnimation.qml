import QtQuick 2.5

RotationAnimation
{
    // Most things that move have an update rate of 100ms
    // Animating for 100ms means that it will be just as accurate,
    // but smoother.
    easing.type: Easing.InOutQuad
    duration: 100
    // Be sure to always take the shortest path to avoid spinning around on 359->0 transitions
    direction: RotationAnimation.Shortest
}
