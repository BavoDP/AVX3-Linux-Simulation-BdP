import QtQuick 2.5

// As this is an Animation rather than an Animator,
// the value of the QML property will be continuously updated during the animation.

PropertyAnimation
{
    easing.type: Easing.InOutQuad
    // Animate for 300ms for a just-visible effect
    duration: 300
}
