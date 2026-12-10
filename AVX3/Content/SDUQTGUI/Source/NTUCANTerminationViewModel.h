/// The ViewModel for the NTU CAN Termination Settings
///

#pragma once

#include "Types.h"
#include "ViewModel.h"
#include "SettingViewModel.h"

namespace AVX3
{
    class NTUCANTerminationViewModel : public ViewModel
    {
        Q_OBJECT
        Q_PROPERTY( QObject* canTerminationSetting READ canTerminationSetting CONSTANT )
        Q_PROPERTY( bool updating READ updating NOTIFY updatingChanged )
        Q_PROPERTY( bool ntusVisible READ ntusVisible NOTIFY ntusVisibleChanged )
        Q_PROPERTY( QString ntu0Label READ ntu0Label NOTIFY ntu0LabelChanged )
        Q_PROPERTY( QString ntu0CANTerminationState READ ntu0CANTerminationState  NOTIFY ntu0CANTerminationStateChanged )
        Q_PROPERTY( QString ntu1Label READ ntu1Label NOTIFY ntu1LabelChanged )
        Q_PROPERTY( QString ntu1CANTerminationState READ ntu1CANTerminationState  NOTIFY ntu1CANTerminationStateChanged )

    public:
        NTUCANTerminationViewModel();

        QObject* canTerminationSetting() { return &_canTerminationSetting; }
        bool updating() { return _updating; }
        bool ntusVisible() { return _ntusVisible; }
        QString ntu0Label() { return _ntu0Label; }
        QString ntu0CANTerminationState() { return _ntu0CANTerminationState; }
        QString ntu1Label() { return _ntu1Label; }
        QString ntu1CANTerminationState() { return _ntu1CANTerminationState; }

    signals:
        void titleChanged();
        void updatingChanged();
        void ntusVisibleChanged();
        void ntu0LabelChanged();
        void ntu0CANTerminationStateChanged();
        void ntu1LabelChanged();
        void ntu1CANTerminationStateChanged();

    protected:
        /// @see ViewModel::Populate
        ///
        HamJet::Protocols::GUIProtocol::IPCResult Populate( int32_t, char *[] ) override;

    private:
        SettingViewModel _canTerminationSetting;
        int32_t _updating;
        int32_t _ntusVisible;
        QString _ntu0Label;
        QString _ntu0CANTerminationState;
        QString _ntu1Label;
        QString _ntu1CANTerminationState;
    };
}

