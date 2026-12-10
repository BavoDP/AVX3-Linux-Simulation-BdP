import QtQuick 2.5

// Animator types are a special type of animation which operate directly on Qt Quick's scene graph,
// rather than the QML objects and their properties like regular Animation types do.
// This has the benefit that Animator based animations can animate on the scene graph's rendering
// thread even when the UI thread is blocked.
// The value of the QML property will be updated after the animation has finished.
// The property is not updated while the animation is running.

OpacityAnimator
{
    easing.type: Easing.InOutQuad
    // Animate for 300ms for a just-visible effect
    duration: 300
}