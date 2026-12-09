import QtQuick 2.5

// Animator types are a special type of animation which operate directly on Qt Quick's scene graph,
// rather than the QML objects and their properties like regular Animation types do.
// This has the benefit that Animator based animations can animate on the scene graph's rendering
// thread even when the UI thread is blocked. 
// The value of the QML property will be updated after the animation has finished.
// The property is not updated while the animation is running.

XAnimator
{
    // Most things that move have an update rate of 100ms
    // Animating for 100ms means that it will be just as accurate,
    // but smoother.
    easing.type: Easing.InOutQuad
    duration: 100
}
