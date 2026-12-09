/// The ViewModel for Battery Status
///

#pragma once

#include "ViewModel.h"
#include "Types.h"

namespace AVX3
{
    class BatteryStatusViewModel : public ViewModel
    {
        Q_OBJECT
        Q_PROPERTY( bool isFitted READ isFitted NOTIFY isFittedChanged )
        Q_PROPERTY( SDUGUITypes::BatteryCharge chargeLevel READ chargeLevel NOTIFY chargeLevelChanged )
        Q_PROPERTY( int chargePercentage READ chargePercentage NOTIFY chargePercentageChanged )
        Q_PROPERTY( int dischargePower READ dischargePower NOTIFY dischargePowerChanged )
        Q_PROPERTY( SDUGUITypes::BatteryStatus batteryStatus READ batteryStatus NOTIFY batteryStatusChanged );
        Q_PROPERTY( SDUGUITypes::PowerSupplyStatus powerSupplyStatus READ powerSupplyStatus NOTIFY powerSupplyStatusChanged );
        Q_PROPERTY( SDUGUITypes::ShoreChargingState shoreChargingState READ shoreChargingState NOTIFY shoreChargingStateChanged );
        Q_PROPERTY( bool hasFault READ hasFault NOTIFY hasFaultChanged );
        Q_PROPERTY( QString timeToFull READ timeToFull NOTIFY timeToFullChanged )

    public:
        BatteryStatusViewModel();
        BatteryStatusViewModel( const uint32_t index );

        bool isFitted() { return _isFitted; }
        SDUGUITypes::BatteryCharge chargeLevel() { return _chargeLevel; }
        SDUGUITypes::BatteryStatus batteryStatus() { return _batteryStatus; }
        SDUGUITypes::PowerSupplyStatus powerSupplyStatus() { return _powerSupplyStatus; }
        SDUGUITypes::ShoreChargingState shoreChargingState() { return _shoreChargingState; }
        bool hasFault() { return _hasFault; }
        int chargePercentage() { return _chargePercentage; }
        int dischargePower() { return _dischargePower; }
        QString timeToFull() { return _timeToFull; }

    signals:
        void isFittedChanged();
        void chargeLevelChanged();
        void chargePercentageChanged();
        void dischargePowerChanged();
        void batteryStatusChanged();
        void powerSupplyStatusChanged();
        void shoreChargingStateChanged();
        void hasFaultChanged();
        void timeToFullChanged();

    protected:
        /// @see ViewModel::Populate
        ///
        HamJet::Protocols::GUIProtocol::IPCResult Populate( int32_t argc, char *argv[] ) override;

    private:
        // Exposed properties:
        bool _isFitted;
        SDUGUITypes::BatteryCharge _chargeLevel;
        int32_t _chargePercentage;
        int _dischargePower;
        SDUGUITypes::BatteryStatus _batteryStatus;
        SDUGUITypes::PowerSupplyStatus _powerSupplyStatus;
        SDUGUITypes::ShoreChargingState _shoreChargingState;
        bool _hasFault;
        QString _timeToFull;
    };

}
