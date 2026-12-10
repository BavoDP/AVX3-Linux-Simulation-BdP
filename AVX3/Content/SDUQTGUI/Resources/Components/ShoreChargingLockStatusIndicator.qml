import QtQuick 2.3
import SDUGUITypes 1.0
import "../CustomStyles"
import "../Components"


ColouredImage
{
    property int lockState

    id: rootID
    source: "qrc:/Images/ShoreChargingLock.svg"
    blink: false

    states:
    [
        State
        {
            name: "NotFitted"
            when: rootID.lockState === SDUGUITypes.ShoreChargingLockState.NotFitted
            PropertyChanges { target: rootID; customOpacity: 0.0 }
        },
        State
        {
            name: "Unlocked"
            when: rootID.lockState === SDUGUITypes.ShoreChargingLockState.Unlocked
            PropertyChanges { target: rootID; color: Colours.hybridOffline; customOpacity: 1.0 }
        },
        State
        {
            name: "LockOrUnlockInProgress"
            when: rootID.lockState === SDUGUITypes.ShoreChargingLockState.LockOrUnlockInProgress
            PropertyChanges { target: rootID; color: Colours.hybridOnline; customOpacity: 1.0; blink: true }
        },
        State
        {
            name: "Locked"
            when: rootID.lockState === SDUGUITypes.ShoreChargingLockState.Locked
            PropertyChanges { target: rootID; color: Colours.hybridOnline; customOpacity: 1.0 }
        },
        State
        {
            name: "Error"
            when: rootID.lockState === SDUGUITypes.ShoreChargingLockState.Error
            PropertyChanges { target: rootID; color: Colours.hybridFault; customOpacity: 1.0 }
        }
    ]

}
