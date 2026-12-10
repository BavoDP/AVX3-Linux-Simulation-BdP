import QtQuick 2.5
import SDUGUITypes 1.0
import "../CustomStyles"
import "../Components"

ColouredImage
{
    property QtObject shoreChargingViewModel
    property QtObject batteryStatusViewModel

    id: rootID
    // Deliberately not using the NVIS path here: There is no NVIS variant of this Image
    // because this is just a mask: the colour selection should take care of it.
    source: "qrc:/Images/ShoreCharging.svg"
    customOpacity: 1.0
    states:
    [
        State
        {
            name: "NotFitted"
            when: batteryStatusViewModel.shoreChargingState === SDUGUITypes.ShoreChargingState.NotFitted
            PropertyChanges { target: rootID; customOpacity: 0.0; }
        },
        State
        {
            name: "Faulty"
            when: shoreChargingViewModel.plugIsFaulty
            PropertyChanges { target: rootID; color: Colours.hybridFault; }
        },
        State
        {
            name: "NotConnected"
            when: !shoreChargingViewModel.plugIsConnected
            PropertyChanges { target: rootID; color: Colours.hybridOffline; }
        },
        State
        {
            name: "Connected"
            when: shoreChargingViewModel.plugIsConnected
            PropertyChanges { target: rootID; color: Colours.hybridOnline; }
        }
    ]
}

