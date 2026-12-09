/// The ViewModel for the Indicator Area
///

#pragma once

#include "ViewModel.h"
#include "Types.h"
#include <QString>

namespace AVX3
{
    class IndicatorAreaViewModel : public ViewModel
    {
        Q_OBJECT
        Q_PROPERTY( int showAlarm READ showAlarm NOTIFY showAlarmChanged )
        Q_PROPERTY( int showInControl READ showInControl NOTIFY showInControlChanged )
        Q_PROPERTY( int showThrottleShutdown READ showThrottleShutdown NOTIFY showThrottleShutdownChanged )
        Q_PROPERTY( int showBackupControl READ showBackupControl NOTIFY showBackupControlChanged )
        Q_PROPERTY( int showLocalControl READ showLocalControl NOTIFY showLocalControlChanged )
        Q_PROPERTY( int showEmergencyDisengage READ showEmergencyDisengage NOTIFY showEmergencyDisengageChanged )
        Q_PROPERTY( SDUGUITypes::InputType inControlInputType READ inControlInputType NOTIFY inControlInputTypeChanged )
        Q_PROPERTY( SDUGUITypes::LockState lockState READ lockState NOTIFY lockStateChanged )
        Q_PROPERTY( SDUGUITypes::JETfighterStatus jetFighterStatus READ jetFighterStatus NOTIFY jetFighterStatusChanged )
        Q_PROPERTY( QString inControlStationName READ inControlStationName NOTIFY inControlStationNameChanged )
        Q_PROPERTY( int directPropulsionPriority READ directPropulsionPriority NOTIFY directPropulsionPriorityChanged )
    public:
        IndicatorAreaViewModel();

        int showAlarm() { return _showAlarm; }

        int showInControl() { return _showInControl; }

        int showThrottleShutdown() { return _showThrottleShutdown; }

        int showBackupControl() { return _showBackupControl; }

        int showLocalControl() { return _showLocalControl; }

        int showEmergencyDisengage() { return _showEmergencyDisengage; }

        SDUGUITypes::InputType inControlInputType() { return _inControlInputType; }

        SDUGUITypes::LockState lockState() { return _lockState; }

        SDUGUITypes::JETfighterStatus jetFighterStatus() { return _jetFighterStatus; }

        QString inControlStationName() { return _inControlStationName; }

        int directPropulsionPriority() { return _directPropulsionPriority; }

    signals:
        void showAlarmChanged();

        void showInControlChanged();

        void showThrottleShutdownChanged();

        void showBackupControlChanged();

        void showLocalControlChanged();

        void showEmergencyDisengageChanged();

        void inControlInputTypeChanged();

        void lockStateChanged();

        void jetFighterStatusChanged();

        void inControlStationNameChanged();

        void directPropulsionPriorityChanged();

    protected:
        /// @see ViewModel::Populate
        HamJet::Protocols::GUIProtocol::IPCResult Populate( int32_t argc, char *argv[] ) override;

    private:
        int32_t _showAlarm;
        int32_t _showInControl;
        int32_t _showThrottleShutdown;
        int32_t _showBackupControl;
        int32_t _showLocalControl;
        int32_t _showEmergencyDisengage;
        SDUGUITypes::InputType _inControlInputType;
        SDUGUITypes::LockState _lockState;
        SDUGUITypes::JETfighterStatus _jetFighterStatus;
        QString _inControlStationName;
        int32_t _directPropulsionPriority;
    };

}
