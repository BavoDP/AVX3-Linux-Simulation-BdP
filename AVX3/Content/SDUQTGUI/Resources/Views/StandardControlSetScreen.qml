import QtQuick 2.5
import SDUGUITypes 1.0
import "../CustomStyles"
import "../Components"

Item
{
    id: rootID
    anchors.fill: parent

    property QtObject standardControlSet
    readonly property QtObject inControlViewModel: standardControlSet.inControl
    readonly property QtObject alignmentViewModel: standardControlSet.alignment
    readonly property QtObject targetViewModel: standardControlSet.target
    readonly property QtObject inputViewModel: standardControlSet.input

    readonly property int leverSpacing: 30

    function isThrottleLever( dluIndex, leverIndex )
    {
        var isThrottle = false;

        if ( leverIndex === 0 )
        {
            isThrottle = ( dluIndex === 0 ?
                           ( standardControlSet.mixedLeverOrientation === SDUGUITypes.MixedLeverOrientation.ThrottleOuter ||
                             standardControlSet.mixedLeverOrientation === SDUGUITypes.MixedLeverOrientation.DualThrottleLeft ) :
                           ( standardControlSet.mixedLeverOrientation === SDUGUITypes.MixedLeverOrientation.ThrottleInner ||
                             standardControlSet.mixedLeverOrientation === SDUGUITypes.MixedLeverOrientation.DualThrottleLeft ) );
        }
        else if ( leverIndex === 1 )
        {
            isThrottle = ( dluIndex === 0 ?
                           ( standardControlSet.mixedLeverOrientation === SDUGUITypes.MixedLeverOrientation.ThrottleInner ||
                             standardControlSet.mixedLeverOrientation === SDUGUITypes.MixedLeverOrientation.DualThrottleRight ) :
                           ( standardControlSet.mixedLeverOrientation === SDUGUITypes.MixedLeverOrientation.ThrottleOuter ||
                             standardControlSet.mixedLeverOrientation === SDUGUITypes.MixedLeverOrientation.DualThrottleRight ) );
        }

        return isThrottle;
    }

    function showMixedLever( isSingleMixedLever )
    {
        var isSingleMixed = false;

        if ( standardControlSet.leverType === SDUGUITypes.LeverType.Mixed )
        {
            isSingleMixed = ( isSingleMixedLever ?
                              ( standardControlSet.mixedLeverOrientation === SDUGUITypes.MixedLeverOrientation.ThrottleLeft ||
                                standardControlSet.mixedLeverOrientation === SDUGUITypes.MixedLeverOrientation.ThrottleRight ) :
                              ( standardControlSet.mixedLeverOrientation === SDUGUITypes.MixedLeverOrientation.ThrottleInner ||
                                standardControlSet.mixedLeverOrientation === SDUGUITypes.MixedLeverOrientation.ThrottleOuter ||
                                standardControlSet.mixedLeverOrientation === SDUGUITypes.MixedLeverOrientation.DualThrottleLeft ||
                                standardControlSet.mixedLeverOrientation === SDUGUITypes.MixedLeverOrientation.DualThrottleRight ) );
        }

        return isSingleMixed;
    }


    // Have to implement the Reverse / Throttle swapping as states rather than
    // just binding the left/right properties as if both left and right anchors
    // are simultaneously set to steeringID.horizontalCenter the view gets into
    // an odd state and doesn't render correctly so we have to set one anchor
    // to undefined before setting the other.
    states:
    [
        State
        {
            name: "reverseThrottleNormal"
            when: ( standardControlSet.swapReverseThrottle  == false )
            PropertyChanges { target: reverseID; anchors.left: undefined }
            PropertyChanges { target: reverseID; anchors.right: steeringID.horizontalCenter }
            PropertyChanges { target: reverseID; anchors.leftMargin: undefined }
            PropertyChanges { target: reverseID; anchors.rightMargin: rootID.leverSpacing }
            PropertyChanges { target: throttleID; anchors.right: undefined }
            PropertyChanges { target: throttleID; anchors.left: steeringID.horizontalCenter }
            PropertyChanges { target: throttleID; anchors.rightMargin: undefined }
            PropertyChanges { target: throttleID; anchors.leftMargin: rootID.leverSpacing }
            PropertyChanges { target: mixedLever0ID; anchors.left: undefined }
            PropertyChanges { target: mixedLever0ID; anchors.right: steeringID.horizontalCenter }
            PropertyChanges { target: mixedLever0ID; anchors.leftMargin: undefined }
            PropertyChanges { target: mixedLever0ID; anchors.rightMargin: rootID.leverSpacing }
            PropertyChanges { target: mixedLever1ID; anchors.right: undefined }
            PropertyChanges { target: mixedLever1ID; anchors.left: steeringID.horizontalCenter }
            PropertyChanges { target: mixedLever1ID; anchors.rightMargin: undefined }
            PropertyChanges { target: mixedLever1ID; anchors.leftMargin: rootID.leverSpacing }
        },

        State
        {
            name: "reverseThrottleSwapped"
            when: ( standardControlSet.swapReverseThrottle  == true )
            PropertyChanges { target: reverseID; anchors.right: undefined }
            PropertyChanges { target: reverseID; anchors.left: steeringID.horizontalCenter }
            PropertyChanges { target: reverseID; anchors.rightMargin: undefined }
            PropertyChanges { target: reverseID; anchors.leftMargin: rootID.leverSpacing }
            PropertyChanges { target: throttleID; anchors.left: undefined }
            PropertyChanges { target: throttleID; anchors.right: steeringID.horizontalCenter }
            PropertyChanges { target: throttleID; anchors.leftMargin: undefined }
            PropertyChanges { target: throttleID; anchors.rightMargin: rootID.leverSpacing }
            PropertyChanges { target: mixedLever0ID; anchors.right: undefined }
            PropertyChanges { target: mixedLever0ID; anchors.left: steeringID.horizontalCenter }
            PropertyChanges { target: mixedLever0ID; anchors.rightMargin: undefined }
            PropertyChanges { target: mixedLever0ID; anchors.leftMargin: rootID.leverSpacing }
            PropertyChanges { target: mixedLever1ID; anchors.left: undefined }
            PropertyChanges { target: mixedLever1ID; anchors.right: steeringID.horizontalCenter }
            PropertyChanges { target: mixedLever1ID; anchors.leftMargin: undefined }
            PropertyChanges { target: mixedLever1ID; anchors.rightMargin: rootID.leverSpacing }
        }
    ]


    SteeringWheel
    {
        id: steeringID
        anchors.horizontalCenter: rootID.horizontalCenter
        anchors.top: rootID.top
        anchors.topMargin: 25
        text: "Steering"

        mode: alignmentViewModel.mode
        inControlValue: inControlViewModel.steering
        alignment: alignmentViewModel.steering
        targetValue: targetViewModel.steering
        inputValue: inputViewModel.steering
    }

    Rectangle
    {
        id: upperTextAreaID
        anchors.top: rootID.top
        anchors.bottom: steeringID.bottom
        anchors.left: rootID.left
        anchors.right: rootID.right
        color: Colours.black
        border.color: Colours.orange
        border.width: 2
        radius: 1
        // This text is only visible in Throttle Idle alignment mode (and covers the Steering Wheel)
        visible: ( alignmentViewModel.mode === SDUGUITypes.AlignmentMode.ThrottleIdle )
        NotificationInfoText
        {
            anchors.top:upperTextAreaID.top
            anchors.bottom: upperTextAreaID.bottom
            text: alignmentViewModel.text1
        }
    }

    DualLever
    {
        id: reverseID
        anchors.top: steeringID.bottom
        anchors.topMargin: 20
        leverType: standardControlSet.leverType
        text: "Reverse"

        visible: ( standardControlSet.leverType === SDUGUITypes.LeverType.Separate )
        mode: alignmentViewModel.mode
        bipolar0: true
        bipolar1: true
        inControlValue0: inControlViewModel.reverse0
        inControlValue1: inControlViewModel.reverse1
        alignment0: alignmentViewModel.reverse0
        alignment1: alignmentViewModel.reverse1
        targetValue0: targetViewModel.reverse0
        targetValue1: targetViewModel.reverse1
        inputValue0: inputViewModel.reverse0
        inputValue1: inputViewModel.reverse1
    }

    DualLever
    {
        id: throttleID
        anchors.top: steeringID.bottom
        anchors.topMargin: 20
        leverType: standardControlSet.leverType
        text: "RPM"

        visible: ( standardControlSet.leverType === SDUGUITypes.LeverType.Separate )
        mode: alignmentViewModel.mode
        bipolar0: false
        bipolar1: false
        inControlValue0: inControlViewModel.throttle0
        inControlValue1: inControlViewModel.throttle1
        alignment0: alignmentViewModel.throttle0
        alignment1: alignmentViewModel.throttle1
        targetValue0: targetViewModel.throttle0
        targetValue1: targetViewModel.throttle1
        inputValue0: inputViewModel.throttle0
        inputValue1: inputViewModel.throttle1
    }

    DualLever
    {
        id: combinedID
        anchors.top: steeringID.bottom
        anchors.horizontalCenter: steeringID.horizontalCenter
        anchors.topMargin: 30
        leverType: standardControlSet.leverType
        text: ""

        visible: ( standardControlSet.leverType === SDUGUITypes.LeverType.Combined )
        mode: alignmentViewModel.mode
        bipolar0: true
        bipolar1: true
        inControlValue0: inControlViewModel.combined0
        inControlValue1: inControlViewModel.combined1
        alignment0: alignmentViewModel.combined0
        alignment1: alignmentViewModel.combined1
        targetValue0: targetViewModel.combined0
        targetValue1: targetViewModel.combined1
        inputValue0: inputViewModel.combined0
        inputValue1: inputViewModel.combined1
    }

    DualLever
    {
        id: mixedLever0ID
        anchors.top: steeringID.bottom
        anchors.topMargin: 30
        text: ""
        leverType: standardControlSet.leverType
        mixedLeverOrientation: standardControlSet.mixedLeverOrientation
        isLeftSide: true

        visible: showMixedLever( false )
        mode: alignmentViewModel.mode
        bipolar0: !isThrottleLever( 0, 0 )
        bipolar1: !isThrottleLever( 0, 1 )
        inControlValue0: isThrottleLever( 0, 0 ) ? inControlViewModel.throttle0 : inControlViewModel.reverse0
        inControlValue1: isThrottleLever( 0, 1 ) ? inControlViewModel.throttle0 : inControlViewModel.reverse0
        alignment0: isThrottleLever( 0, 0 ) ? alignmentViewModel.throttle0 : alignmentViewModel.reverse0
        alignment1: isThrottleLever( 0, 1 ) ? alignmentViewModel.throttle0 : alignmentViewModel.reverse0
        targetValue0: isThrottleLever( 0, 0 ) ? targetViewModel.throttle0 : targetViewModel.reverse0
        targetValue1: isThrottleLever( 0, 1 ) ? targetViewModel.throttle0 : targetViewModel.reverse0
        inputValue0: isThrottleLever( 0, 0 ) ? inputViewModel.throttle0 : inputViewModel.reverse0
        inputValue1: isThrottleLever( 0, 1 ) ? inputViewModel.throttle0 : inputViewModel.reverse0
    }

    DualLever
    {
        id: mixedLever1ID
        anchors.top: steeringID.bottom
        anchors.topMargin: 30
        text: ""
        leverType: standardControlSet.leverType
        mixedLeverOrientation: standardControlSet.mixedLeverOrientation
        isLeftSide: false
        visible: showMixedLever( false )

        mode: alignmentViewModel.mode
        bipolar0: !isThrottleLever( 1, 0 )
        bipolar1: !isThrottleLever( 1, 1 )
        inControlValue0: isThrottleLever( 1, 0 ) ? inControlViewModel.throttle1 : inControlViewModel.reverse1
        inControlValue1: isThrottleLever( 1, 1 ) ? inControlViewModel.throttle1 : inControlViewModel.reverse1
        alignment0: isThrottleLever( 1, 0 ) ? alignmentViewModel.throttle1 : alignmentViewModel.reverse1
        alignment1: isThrottleLever( 1, 1 ) ? alignmentViewModel.throttle1 : alignmentViewModel.reverse1
        targetValue0: isThrottleLever( 1, 0 ) ? targetViewModel.throttle1 : targetViewModel.reverse1
        targetValue1: isThrottleLever( 1, 1 ) ? targetViewModel.throttle1 : targetViewModel.reverse1
        inputValue0: isThrottleLever( 1, 0 ) ? inputViewModel.throttle1 : inputViewModel.reverse1
        inputValue1: isThrottleLever( 1, 1 ) ? inputViewModel.throttle1 : inputViewModel.reverse1
    }

    DualLever
    {
        id: singleMixedLeverID
        anchors.top: steeringID.bottom
        anchors.horizontalCenter: steeringID.horizontalCenter
        anchors.topMargin: 30
        text: ""
        leverType: standardControlSet.leverType
        mixedLeverOrientation: standardControlSet.mixedLeverOrientation
        visible: showMixedLever( true )

        mode: alignmentViewModel.mode
        bipolar0: !(standardControlSet.mixedLeverOrientation === SDUGUITypes.MixedLeverOrientation.ThrottleLeft)
        bipolar1: !(standardControlSet.mixedLeverOrientation === SDUGUITypes.MixedLeverOrientation.ThrottleRight)
        inControlValue0: standardControlSet.mixedLeverOrientation === SDUGUITypes.MixedLeverOrientation.ThrottleLeft ?
                         inControlViewModel.throttle0 : inControlViewModel.reverse0
        inControlValue1: standardControlSet.mixedLeverOrientation === SDUGUITypes.MixedLeverOrientation.ThrottleRight ?
                         inControlViewModel.throttle0 : inControlViewModel.reverse0
        alignment0: standardControlSet.mixedLeverOrientation === SDUGUITypes.MixedLeverOrientation.ThrottleLeft ?
                    alignmentViewModel.throttle0 : alignmentViewModel.reverse0
        alignment1: standardControlSet.mixedLeverOrientation === SDUGUITypes.MixedLeverOrientation.ThrottleRight ?
                    alignmentViewModel.throttle0 : alignmentViewModel.reverse0
        targetValue0: standardControlSet.mixedLeverOrientation === SDUGUITypes.MixedLeverOrientation.ThrottleLeft ?
                      targetViewModel.throttle0 : targetViewModel.reverse0
        targetValue1: standardControlSet.mixedLeverOrientation === SDUGUITypes.MixedLeverOrientation.ThrottleRight ?
                      targetViewModel.throttle0 : targetViewModel.reverse0
        inputValue0: standardControlSet.mixedLeverOrientation === SDUGUITypes.MixedLeverOrientation.ThrottleLeft ?
                     inputViewModel.throttle0 : inputViewModel.reverse0
        inputValue1: standardControlSet.mixedLeverOrientation === SDUGUITypes.MixedLeverOrientation.ThrottleRight ?
                     inputViewModel.throttle0 : inputViewModel.reverse0
    }

    Rectangle
    {
        id: lowerTextAreaID
        anchors.top: steeringID.bottom
        anchors.bottom: rootID.bottom
        anchors.left: rootID.left
        anchors.right: rootID.right
        anchors.topMargin: 20
        color: Colours.black
        border.color: Colours.orange
        border.width: 2
        radius: 1
        // This text is only visible when in AutopilotAlign Mode (and covers the Dual Levers (whether Combined or Separate))
        visible: ( alignmentViewModel.mode === SDUGUITypes.AlignmentMode.AutopilotAlign )
        NotificationInfoText
        {
            anchors.top:lowerTextAreaID.top
            anchors.bottom: lowerTextAreaID.bottom
            text: alignmentViewModel.text0
        }
    }
}


