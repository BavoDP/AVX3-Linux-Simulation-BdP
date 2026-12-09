/// The ViewModel for shore charging
///

#pragma once

#include "Types.h"
#include "ViewModel.h"

namespace AVX3
{
    class ShoreChargingViewModel : public ViewModel
    {
        Q_OBJECT
        Q_PROPERTY( int systemCount READ systemCount NOTIFY systemCountChanged )
        Q_PROPERTY( QList<int> power READ power NOTIFY powerChanged )
        Q_PROPERTY( QString buttonText READ buttonText NOTIFY buttonTextChanged )
        Q_PROPERTY( bool buttonIsAvailable READ buttonIsAvailable NOTIFY buttonIsAvailableChanged )

        Q_PROPERTY( bool plugIsConnected READ plugIsConnected NOTIFY plugIsConnectedChanged );
        Q_PROPERTY( bool plugIsFaulty READ plugIsFaulty NOTIFY plugIsFaultyChanged );
        Q_PROPERTY( SDUGUITypes::ShoreChargingLockState lockState READ lockState NOTIFY lockStateChanged );

    public:
        ShoreChargingViewModel();

        int systemCount() { return _systemCount; }
        QList<int> power() { return _power; }

        bool plugIsConnected() { return _plugIsConnected; }
        bool plugIsFaulty() { return _plugIsFaulty; }

        SDUGUITypes::ShoreChargingLockState lockState() { return _lockState; }

        QString buttonText() { return _buttonText; }
        bool buttonIsAvailable() { return _buttonIsAvailable; }

    signals:
        void systemCountChanged();
        void powerChanged();
        void buttonTextChanged();
        void buttonIsAvailableChanged();
        void plugIsConnectedChanged();
        void plugIsFaultyChanged();
        void lockStateChanged();


    protected:
        /// @see ViewModel::Populate
        ///
        HamJet::Protocols::GUIProtocol::IPCResult Populate(int32_t argc, char* argv[]) override;

    private:
        static constexpr uint32_t _MaximumShoreChargingSystems = 2;

        int _systemCount;
        QList<int> _power;

        QString _buttonText;
        bool _buttonIsAvailable;

        bool _plugIsConnected;
        bool _plugIsFaulty;

        SDUGUITypes::ShoreChargingLockState _lockState;

    };
}
