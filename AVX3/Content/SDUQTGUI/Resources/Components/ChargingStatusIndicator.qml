import QtQuick 2.3
import SDUGUITypes 1.0
import "../CustomStyles"
import "../Components"


ColouredImage
{
    property int shoreChargingState
    property int powerSupplyStatus
    readonly property int shoreChargingStatusHeight: 35
    readonly property int shoreChargingStatusWidth: 17
    readonly property int chargingStatusHeight: 35
    readonly property int chargingStatusWidth: 40
    id: rootID
    width: ( ( rootID.powerSupplyStatus === SDUGUITypes.PowerSupplyStatus.GensetCharging ) ||
           ( rootID.powerSupplyStatus === SDUGUITypes.PowerSupplyStatus.EngineCharging ) ) ? chargingStatusWidth : shoreChargingStatusWidth
    height: ( ( rootID.powerSupplyStatus === SDUGUITypes.PowerSupplyStatus.GensetCharging ) ||
            ( rootID.powerSupplyStatus === SDUGUITypes.PowerSupplyStatus.EngineCharging ) )  ? chargingStatusHeight : shoreChargingStatusHeight
    source: "qrc:/Images/ChargingStatus.svg"

    states:
    [
        State
        {
            name: "Inactive"
            when: ( rootID.shoreChargingState === SDUGUITypes.ShoreChargingState.PlugNotConnected ||
                  rootID.shoreChargingState === SDUGUITypes.ShoreChargingState.NotFitted ) &&
                  rootID.powerSupplyStatus === SDUGUITypes.PowerSupplyStatus.None
            PropertyChanges { target: rootID; customOpacity: 0.0 }
        },
        State
        {
            name: "GensetCharging"
            when: rootID.powerSupplyStatus === SDUGUITypes.PowerSupplyStatus.GensetCharging
            PropertyChanges { target: rootID; customOpacity: 1.0; source: "qrc:/Images/Generator.svg" }
        },
        State
        {
            name: "EngineCharging"
            when: rootID.powerSupplyStatus === SDUGUITypes.PowerSupplyStatus.EngineCharging
            PropertyChanges { target: rootID; customOpacity: 1.0; source: "qrc:/Images/EngineCharging.svg" }
        },
        State
        {
            name: "PlugNotConnected"
            when: rootID.shoreChargingState === SDUGUITypes.ShoreChargingState.PlugNotConnected
            PropertyChanges { target: rootID; color: Colours.hybridOffline; customOpacity: 1.0; source: "qrc:/Images/ChargingStatus.svg" }
        },
        State
        {
            name: "SignalToConnectPlug"
            when: rootID.shoreChargingState === SDUGUITypes.ShoreChargingState.SignalToConnectPlug
            PropertyChanges { target: rootID; color: Colours.hybridLightBlue; customOpacity: 1.0; source: "qrc:/Images/ChargingStatus.svg" }
        },
        State
        {
            name: "ConnectedWithPermissionToCharge"
            when: rootID.shoreChargingState === SDUGUITypes.ShoreChargingState.ConnectedWithPermissionToCharge
            PropertyChanges { target: rootID; color: Colours.hybridGreen; blink: true; source: "qrc:/Images/ChargingStatus.svg" }
        },
        State
        {
            name: "StartCharging"
            when: rootID.shoreChargingState === SDUGUITypes.ShoreChargingState.StartCharging
            PropertyChanges { target: rootID; color: Colours.hybridGreen; customOpacity: 1.0; source: "qrc:/Images/ChargingStatus.svg" }
        },
        State
        {
            name: "Charging"
            when: rootID.shoreChargingState === SDUGUITypes.ShoreChargingState.Charging
            PropertyChanges { target: rootID; color: Colours.hybridGreen; customOpacity: 1.0; source: "qrc:/Images/ChargingStatus.svg" }
        },
        State
        {
            name: "StopCharging"
            when: rootID.shoreChargingState === SDUGUITypes.ShoreChargingState.StopCharging
            PropertyChanges { target: rootID; color: Colours.hybridGreen; customOpacity: 1.0; source: "qrc:/Images/ChargingStatus.svg" }
        },
        State
        {
            name: "SignalToRemovePlug"
            when: rootID.shoreChargingState === SDUGUITypes.ShoreChargingState.SignalToRemovePlug
            PropertyChanges { target: rootID; color: Colours.hybridLightBlue; blink: true; source: "qrc:/Images/ChargingStatus.svg" }
        },
        State
        {
            name: "ChargingWarning"
            when: rootID.shoreChargingState === SDUGUITypes.ShoreChargingState.ChargingWarning
            PropertyChanges { target: rootID; color: Colours.hybridOrange; source: "qrc:/Images/ChargingStatus.svg" }
        },
        State
        {
            name: "ChargingError"
            when: rootID.shoreChargingState === SDUGUITypes.ShoreChargingState.ChargingFault
            PropertyChanges { target: rootID; color: Colours.hybridFault; source: "qrc:/Images/ChargingStatus.svg" }
        }
    ]

}
