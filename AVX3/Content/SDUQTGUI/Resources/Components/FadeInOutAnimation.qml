import QtQuick 2.5

SequentialAnimation
{
    id: rootId
    property var targetID
    property alias duration: fadeID.duration

    ScriptAction
    {
        // Make it visible if it's been turned "invisible" by one of these animations
        // before running the actual animation
        script:
        {
            if ( ( targetID.width === 0 ) ||
                 ( targetID.height === 0 ) ||
                 ( targetID.opacity === 0 ) )
            {
                targetID.visible = true
            }
        }
    }

    NumberAnimation
    {
        id: fadeID
        easing.type: Easing.InOutQuad
    }

    ScriptAction
    {
        // Turn visibility off rather than just making it "invisible"
        // so that the QML engine can forget about it until it pops back in
        script:
        {
           if ( ( targetID.width === 0 ) ||
                ( targetID.height === 0 ) ||
                ( targetID.opacity === 0 ) )
           {
               targetID.visible = false
           }
        }
    }
}

