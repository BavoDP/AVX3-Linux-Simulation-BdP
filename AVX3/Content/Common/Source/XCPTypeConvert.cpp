/// Converts HJ Types into XC Types, and vice versa.
///

// Includes
#include "XCPTypeConvert.h"
#include "HJDataUtilities/Enum.h"

using namespace HamJet::Types;
using namespace HamJet::Data::Utilities::Convert;
using namespace HamJet::Data::Utilities::Enum;
using namespace HamJet::RTE::Math;


namespace AVX3
{
    void SplitLatitudeDegreesAndFractions( HJTypes::AngleDegreesBipolarLong latitude,
                                           XCTypes::LatitudeDegrees& degrees,
                                           XCTypes::FractionOfADegree& fraction )
    {
        float latitudeValue = ToFloat( latitude );
        // HJTypes::AngleDegreesBipolarLong has a range of -180 to 180 but XCTypes::LatitudeDegrees
        // only ranges from -90 to 90
        if ( IsInRange( latitude ) &&
            ( ( latitudeValue > -90.0f ) && ( latitudeValue < 90.0f ) ) )
        {
            float latitudeDegrees, latitudeFraction;

            latitudeFraction = Modf( latitudeValue, latitudeDegrees );

            degrees = FloatTo<XCTypes::LatitudeDegrees>( latitudeDegrees );
            fraction = FloatTo<XCTypes::FractionOfADegree>( latitudeFraction );
        }
        else
        {
            degrees = XCTypes::LatitudeDegrees::Error;
            fraction = XCTypes::FractionOfADegree::Error;
        }
    }

    void SplitLongitudeDegreesAndFractions( HJTypes::AngleDegreesBipolarLong longitude,
                                            XCTypes::LongitudeDegrees& degrees,
                                            XCTypes::FractionOfADegree& fraction )
    {
        if ( IsInRange( longitude ) )
        {
            float longitudeDegrees, longitudeFraction;

            longitudeFraction = Modf( ToFloat( longitude ), longitudeDegrees );

            degrees = FloatTo<XCTypes::LongitudeDegrees>( longitudeDegrees );
            fraction = FloatTo<XCTypes::FractionOfADegree>( longitudeFraction );
        }
        else
        {
            degrees = XCTypes::LongitudeDegrees::Error;
            fraction = XCTypes::FractionOfADegree::Error;
        }
    }


    XCTypes::ShaftDirection ToShaftDirection( std::optional<HJTypes::GearboxState> gearboxState )
    {
        if ( !gearboxState.has_value() )
        {
            return XCTypes::ShaftDirection::Error;
        }
        switch ( gearboxState.value() )
        {
        case HJTypes::GearboxState::Backflush:
            return XCTypes::ShaftDirection::Reverse;
        case HJTypes::GearboxState::Drive:
            return XCTypes::ShaftDirection::Forward;
        case HJTypes::GearboxState::Neutral:
            return XCTypes::ShaftDirection::Stopped;
        case HJTypes::GearboxState::NotFitted:
            return XCTypes::ShaftDirection::Unknown;
        case HJTypes::GearboxState::Unknown:
            return XCTypes::ShaftDirection::Unknown;
        default:
            return XCTypes::ShaftDirection::Error;
        }
    }

    // XCTypes and HJTypes Discretes are binary identical: same width (2), same 4 values.
    // Therefore conversion functions can be static casts.
    static_assert( HamJet::Types::Width<HJTypes::Discrete>() == 2 );
    static_assert( HamJet::Types::Width<XCTypes::Discrete>() == 2 );
    static_assert( Value( HJTypes::Discrete::Off ) == Value( XCTypes::Discrete::Off ) );
    static_assert( Value( HJTypes::Discrete::On ) == Value( XCTypes::Discrete::On ) );
    static_assert( Value( HJTypes::Discrete::Error ) == Value( XCTypes::Discrete::Error ) );
    static_assert( Value( HJTypes::Discrete::NotFitted ) == Value( XCTypes::Discrete::NotFitted ) );

    XCTypes::Discrete ToDiscrete( HJTypes::Discrete value )
    {
        return static_cast<XCTypes::Discrete>( value );
    }

    XCTypes::Discrete ToDiscrete( std::optional<bool> latched )
    {
        if ( latched.has_value() )
        {
            return latched.value() ? XCTypes::Discrete::On : XCTypes::Discrete::Off;
        }
        return XCTypes::Discrete::Error;
    }

    XCTypes::Discrete ToDiscrete( HJTypes::SwitchState value )
    {
        switch ( value )
        {
            case HJTypes::SwitchState::Open:
                return XCTypes::Discrete::Off;
            case HJTypes::SwitchState::Closed:
                return XCTypes::Discrete::On;
            case HJTypes::SwitchState::NotFitted:
                return XCTypes::Discrete::NotFitted;
            default:
                return XCTypes::Discrete::Error;
        }
    }

    XCTypes::ShaftBrakeStatus ToShaftBrakeStatus( HJTypes::ShaftBrakeStatus value )
    {
        switch ( value )
        {
        case HJTypes::ShaftBrakeStatus::Active:
            return XCTypes::ShaftBrakeStatus::Active;
        case HJTypes::ShaftBrakeStatus::Inhibited:
            return XCTypes::ShaftBrakeStatus::Inhibited;
        case HJTypes::ShaftBrakeStatus::Inactive:
            return XCTypes::ShaftBrakeStatus::Inactive;
        case HJTypes::ShaftBrakeStatus::Failed:
            return XCTypes::ShaftBrakeStatus::Failed;
        case HJTypes::ShaftBrakeStatus::NotFitted:
            return XCTypes::ShaftBrakeStatus::NotFitted;
        default:
            return XCTypes::ShaftBrakeStatus::Error;
        }
    }

    XCTypes::TransmissionGear ToTransmissionGear( std::optional<HJTypes::GearboxState> gearboxState )
    {
        if ( !gearboxState.has_value() )
        {
            return XCTypes::TransmissionGear::Error;
        }
        switch ( gearboxState.value() )
        {
        case HJTypes::GearboxState::Backflush:
            return XCTypes::TransmissionGear::Reverse;
        case HJTypes::GearboxState::Drive:
            return XCTypes::TransmissionGear::Drive;
        case HJTypes::GearboxState::Neutral:
            return XCTypes::TransmissionGear::Neutral;
        case HJTypes::GearboxState::Unknown:
            return XCTypes::TransmissionGear::Unknown;
        case HJTypes::GearboxState::NotFitted:
            return XCTypes::TransmissionGear::NotFitted;
        default:
            return XCTypes::TransmissionGear::Error;
        }
    }

    XCTypes::AdvancedControlMode ToAdvancedControlMode( HJTypes::ControlMode mode, HJTypes::ControlAction action )
    {
        switch ( mode )
        {
        case HJTypes::ControlMode::AdvancedControlExternal:
        case HJTypes::ControlMode::ThreeAxisExternal:
        case HJTypes::ControlMode::Thrust:
            return XCTypes::AdvancedControlMode::NotInControl;
        case HJTypes::ControlMode::StationKeeping:
            return XCTypes::AdvancedControlMode::StationKeeping;
        case HJTypes::ControlMode::VirtualAnchor:
            return XCTypes::AdvancedControlMode::VirtualAnchor;
        case HJTypes::ControlMode::Velocity:
            return XCTypes::AdvancedControlMode::VelocityMode;
        case HJTypes::ControlMode::HeadingAndVelocity:
        case HJTypes::ControlMode::HeadingAndSurgeThrust:
        case HJTypes::ControlMode::YawThrustAndVelocity:
            if ( action == HJTypes::ControlAction::Holding )
            {
                return XCTypes::AdvancedControlMode::VesselThrustLimbo;
            }
            return XCTypes::AdvancedControlMode::VesselHeadingAndVelocity;
        default:
            return XCTypes::AdvancedControlMode::Unknown;
        }
    }

    XCTypes::ElectricMachineMode ToElectricMachineMode( HJTypes::ElectricMachineMode mode )
    {
        switch ( mode )
        {
        case HJTypes::ElectricMachineMode::Off:
            return XCTypes::ElectricMachineMode::Off;
        case HJTypes::ElectricMachineMode::RPM:
            return XCTypes::ElectricMachineMode::RPM;
        case HJTypes::ElectricMachineMode::Power:
            return XCTypes::ElectricMachineMode::Power;
        case HJTypes::ElectricMachineMode::NotFitted:
            return XCTypes::ElectricMachineMode::NotFitted;
        case HJTypes::ElectricMachineMode::Torque:
        case HJTypes::ElectricMachineMode::Unknown:
        default:
            return XCTypes::ElectricMachineMode::Unknown;
        }
    }

    XCTypes::OperationalStatus ToOperationalStatus( HJTypes::OperationalStatus status )
    {
        static_assert(
            static_cast<uint32_t>( HJTypes::OperationalStatus::Invalid ) == static_cast<uint32_t>( XCTypes::OperationalStatus::Invalid ) &&
            static_cast<uint32_t>( HJTypes::OperationalStatus::PendingOffline ) == static_cast<uint32_t>( XCTypes::OperationalStatus::PendingOffline ) &&
            static_cast<uint32_t>( HJTypes::OperationalStatus::Offline ) == static_cast<uint32_t>( XCTypes::OperationalStatus::Offline ) &&
            static_cast<uint32_t>( HJTypes::OperationalStatus::PendingOnline ) == static_cast<uint32_t>( XCTypes::OperationalStatus::PendingOnline ) &&
            static_cast<uint32_t>( HJTypes::OperationalStatus::Online ) == static_cast<uint32_t>( XCTypes::OperationalStatus::Online ) &&
            static_cast<uint32_t>( HJTypes::OperationalStatus::NotFitted ) == static_cast<uint32_t>( XCTypes::OperationalStatus::NotFitted ),
            "Implementation assumes identical enum values between HJTypes and XCTypes" );

        return static_cast<XCTypes::OperationalStatus>( status );
    }

    XCTypes::OperationalStatus ToOperationalStatus( HJTypes::Discrete status )
    {
        switch ( status )
        {
        case HJTypes::Discrete::Off:
            return XCTypes::OperationalStatus::Offline;
        case HJTypes::Discrete::On:
            return XCTypes::OperationalStatus::Online;
        case HJTypes::Discrete::Error:
            return XCTypes::OperationalStatus::Invalid;
        case HJTypes::Discrete::NotFitted:
            return XCTypes::OperationalStatus::NotFitted;
        }
        return XCTypes::OperationalStatus::Invalid;
    }

    XCTypes::MonitoredStatus ToMonitoredStatus( HJTypes::MonitoredStatus status )
    {
        static_assert(
            static_cast<uint32_t>( HJTypes::MonitoredStatus::OK ) == static_cast<uint32_t>( XCTypes::MonitoredStatus::OK ) &&
            static_cast<uint32_t>( HJTypes::MonitoredStatus::Alarm ) == static_cast<uint32_t>( XCTypes::MonitoredStatus::Alarm ) &&
            static_cast<uint32_t>( HJTypes::MonitoredStatus::Warning ) == static_cast<uint32_t>( XCTypes::MonitoredStatus::Warning ),
            "Implementation assumes identical enum values between HJTypes and XCTypes" );

        return static_cast<XCTypes::MonitoredStatus>( status );
    }
    XCTypes::VesselPowerMode ToVesselPowerMode( AVX3Types::VesselPowerMode mode )
    {
        switch ( mode )
        {
        case AVX3Types::VesselPowerMode::Diesel:
            return XCTypes::VesselPowerMode::Diesel;
        case AVX3Types::VesselPowerMode::Electric:
            return XCTypes::VesselPowerMode::Electric;
        case AVX3Types::VesselPowerMode::Generation:
            return XCTypes::VesselPowerMode::Generation;
        case AVX3Types::VesselPowerMode::Boost:
            return XCTypes::VesselPowerMode::Boost;
        case AVX3Types::VesselPowerMode::ElectricOrGenerationOrBoost:
        case AVX3Types::VesselPowerMode::ElectricOrDieselOrBoost:
            return XCTypes::VesselPowerMode::Automatic;
        case AVX3Types::VesselPowerMode::GensetNominal:
            return XCTypes::VesselPowerMode::HybridGensetNominal;
        case AVX3Types::VesselPowerMode::GensetMaximum:
            return XCTypes::VesselPowerMode::HybridGensetMaximum;
        case AVX3Types::VesselPowerMode::Failsafe:
            return XCTypes::VesselPowerMode::Failsafe;
        default:
        case AVX3Types::VesselPowerMode::Invalid:
            return XCTypes::VesselPowerMode::Invalid;
        }
    }

    XCTypes::PropulsionLinePowerMode ToPropulsionLinePowerMode( AVX3Types::PropulsionLinePowerMode mode )
    {
        switch ( mode )
        {
            case AVX3Types::PropulsionLinePowerMode::Diesel:
                return XCTypes::PropulsionLinePowerMode::Diesel;
            case AVX3Types::PropulsionLinePowerMode::Electric:
                return XCTypes::PropulsionLinePowerMode::Electric;
            case AVX3Types::PropulsionLinePowerMode::Generation:
                return XCTypes::PropulsionLinePowerMode::Generation;
            case AVX3Types::PropulsionLinePowerMode::Boost:
                return XCTypes::PropulsionLinePowerMode::Boost;
            case AVX3Types::PropulsionLinePowerMode::EngagingDiesel:
                return XCTypes::PropulsionLinePowerMode::EngagingDiesel;
            case AVX3Types::PropulsionLinePowerMode::EngagingElectric:
                return XCTypes::PropulsionLinePowerMode::EngagingElectric;
            case AVX3Types::PropulsionLinePowerMode::EngagingGeneration:
                return XCTypes::PropulsionLinePowerMode::EngagingGeneration;
            case AVX3Types::PropulsionLinePowerMode::EngagingBoost:
                return XCTypes::PropulsionLinePowerMode::EngagingBoost;
            case AVX3Types::PropulsionLinePowerMode::EngagingFailsafe:
                return XCTypes::PropulsionLinePowerMode::EngagingFailsafe;
            case AVX3Types::PropulsionLinePowerMode::Failsafe:
                return XCTypes::PropulsionLinePowerMode::Failsafe;
            default:
                return XCTypes::PropulsionLinePowerMode::Error;
        }
    }

    XCTypes::ElectricalSystemStartStopStatus ToElectricalSystemStartStopStatus( AVX3Types::ElectricalSystemStartStopStatus status )
    {
        static_assert(
            static_cast<uint32_t>( AVX3Types::ElectricalSystemStartStopStatus::None ) == static_cast<uint32_t>( XCTypes::ElectricalSystemStartStopStatus::None ) &&
            static_cast<uint32_t>( AVX3Types::ElectricalSystemStartStopStatus::SwitchboardStartInitiated ) == static_cast<uint32_t>( XCTypes::ElectricalSystemStartStopStatus::SwitchboardStartInitiated ) &&
            static_cast<uint32_t>( AVX3Types::ElectricalSystemStartStopStatus::GensetStartInitiated ) == static_cast<uint32_t>( XCTypes::ElectricalSystemStartStopStatus::GensetStartInitiated ) &&
            static_cast<uint32_t>( AVX3Types::ElectricalSystemStartStopStatus::GensetStartGensetWarmingUp ) == static_cast<uint32_t>( XCTypes::ElectricalSystemStartStopStatus::GensetStartGensetWarmingUp ) &&
            static_cast<uint32_t>( AVX3Types::ElectricalSystemStartStopStatus::GensetStartGensetReadyToLoad ) == static_cast<uint32_t>( XCTypes::ElectricalSystemStartStopStatus::GensetStartGensetReadyToLoad ) &&
            static_cast<uint32_t>( AVX3Types::ElectricalSystemStartStopStatus::GensetStartGensetOnline ) == static_cast<uint32_t>( XCTypes::ElectricalSystemStartStopStatus::GensetStartGensetOnline ) &&
            static_cast<uint32_t>( AVX3Types::ElectricalSystemStartStopStatus::GensetStartHotelStarting ) == static_cast<uint32_t>( XCTypes::ElectricalSystemStartStopStatus::GensetStartHotelStarting ) &&
            static_cast<uint32_t>( AVX3Types::ElectricalSystemStartStopStatus::GensetStartHotelOnline ) == static_cast<uint32_t>( XCTypes::ElectricalSystemStartStopStatus::GensetStartHotelOnline ) &&
            static_cast<uint32_t>( AVX3Types::ElectricalSystemStartStopStatus::StopInProgress ) == static_cast<uint32_t>( XCTypes::ElectricalSystemStartStopStatus::StopInProgress ) &&
            static_cast<uint32_t>( AVX3Types::ElectricalSystemStartStopStatus::SwitchboardStartBatteriesOnline ) == static_cast<uint32_t>( XCTypes::ElectricalSystemStartStopStatus::SwitchboardStartBatteriesOnline ) &&
            static_cast<uint32_t>( AVX3Types::ElectricalSystemStartStopStatus::SwitchboardStartHotelStarting ) == static_cast<uint32_t>( XCTypes::ElectricalSystemStartStopStatus::SwitchboardStartHotelStarting ) &&
            static_cast<uint32_t>( AVX3Types::ElectricalSystemStartStopStatus::SwitchboardStartHotelOnline ) == static_cast<uint32_t>( XCTypes::ElectricalSystemStartStopStatus::SwitchboardStartHotelOnline ) &&
            static_cast<uint32_t>( AVX3Types::ElectricalSystemStartStopStatus::Error ) == static_cast<uint32_t>( XCTypes::ElectricalSystemStartStopStatus::Error ) &&
            static_cast<uint32_t>( AVX3Types::ElectricalSystemStartStopStatus::NotFitted ) == static_cast<uint32_t>( XCTypes::ElectricalSystemStartStopStatus::NotFitted ),
            "Implementation assumes identical enum values between AVX3Types and XCTypes" );

        return static_cast<XCTypes::ElectricalSystemStartStopStatus>( status );
    }

    XCTypes::ElectricalSystemPowerMode ToElectricalSystemPowerMode( AVX3Types::ElectricalSystemPowerMode mode )
    {
        // PENDING: This static_assert doesn't check that newly added fields exist in both types. If we move to C++20
        //  I think this would be better checked by using std::is_layout_compatible<> https://en.cppreference.com/w/cpp/types/is_layout_compatible
        static_assert(
            static_cast<uint32_t>( AVX3Types::ElectricalSystemPowerMode::Off ) == static_cast<uint32_t>( XCTypes::ElectricalSystemPowerMode::Off ) &&
            static_cast<uint32_t>( AVX3Types::ElectricalSystemPowerMode::Electric ) == static_cast<uint32_t>( XCTypes::ElectricalSystemPowerMode::Electric ) &&
            static_cast<uint32_t>( AVX3Types::ElectricalSystemPowerMode::GensetNominal ) == static_cast<uint32_t>( XCTypes::ElectricalSystemPowerMode::GensetNominal ) &&
            static_cast<uint32_t>( AVX3Types::ElectricalSystemPowerMode::GensetMaximum ) == static_cast<uint32_t>( XCTypes::ElectricalSystemPowerMode::GensetMaximum ) &&
            static_cast<uint32_t>( AVX3Types::ElectricalSystemPowerMode::DieselElectric ) == static_cast<uint32_t>( XCTypes::ElectricalSystemPowerMode::DieselElectric ) &&
            static_cast<uint32_t>( AVX3Types::ElectricalSystemPowerMode::EngagingOff ) == static_cast<uint32_t>( XCTypes::ElectricalSystemPowerMode::EngagingOff ) &&
            static_cast<uint32_t>( AVX3Types::ElectricalSystemPowerMode::EngagingElectric ) == static_cast<uint32_t>( XCTypes::ElectricalSystemPowerMode::EngagingElectric ) &&
            static_cast<uint32_t>( AVX3Types::ElectricalSystemPowerMode::EngagingGensetNominal ) == static_cast<uint32_t>( XCTypes::ElectricalSystemPowerMode::EngagingGensetNominal ) &&
            static_cast<uint32_t>( AVX3Types::ElectricalSystemPowerMode::EngagingGensetMaximum ) == static_cast<uint32_t>( XCTypes::ElectricalSystemPowerMode::EngagingGensetMaximum ) &&
            static_cast<uint32_t>( AVX3Types::ElectricalSystemPowerMode::EngagingDieselElectric ) == static_cast<uint32_t>( XCTypes::ElectricalSystemPowerMode::EngagingDieselElectric ) &&
            static_cast<uint32_t>( AVX3Types::ElectricalSystemPowerMode::Invalid ) == static_cast<uint32_t>( XCTypes::ElectricalSystemPowerMode::Invalid ) &&
            static_cast<uint32_t>( AVX3Types::ElectricalSystemPowerMode::NotFitted ) == static_cast<uint32_t>( XCTypes::ElectricalSystemPowerMode::NotFitted ),
            "Implementation assumes identical enum values between AVX3Types and XCTypes" );
        return static_cast<XCTypes::ElectricalSystemPowerMode>( mode );
    }

    XCTypes::ShoreChargingChargeState ToShoreChargingChargeState( HJTypes::ShoreChargingChargeState state )
    {
        // PENDING: This static_assert doesn't check invalid fields newly added to XCTypes,
        // but valid fields newly added will be caught by the Count() check.
        // The exhaustive switch should catch all (valid and invalid) cases added to the HJTypes enum.
        static_assert(
            HamJet::Types::Count<XCTypes::ShoreChargingChargeState>() == 11 &&
            static_cast<uint32_t>( HJTypes::ShoreChargingChargeState::IdlePreCharge ) == static_cast<uint32_t>( XCTypes::ShoreChargingChargeState::Idle ) &&
            static_cast<uint32_t>( HJTypes::ShoreChargingChargeState::SignalToConnectPlug ) == static_cast<uint32_t>( XCTypes::ShoreChargingChargeState::SignalToConnectPlug ) &&
            static_cast<uint32_t>( HJTypes::ShoreChargingChargeState::ConnectedWithPermissionToCharge ) == static_cast<uint32_t>( XCTypes::ShoreChargingChargeState::ConnectedWithPermissionToCharge ) &&
            static_cast<uint32_t>( HJTypes::ShoreChargingChargeState::ConnectedAwaitingPermissionToCharge ) == static_cast<uint32_t>( XCTypes::ShoreChargingChargeState::ConnectedAwaitingPermissionToCharge ) &&
            static_cast<uint32_t>( HJTypes::ShoreChargingChargeState::LockedAndStartCharging ) == static_cast<uint32_t>( XCTypes::ShoreChargingChargeState::LockedAndStartCharging ) &&
            static_cast<uint32_t>( HJTypes::ShoreChargingChargeState::LockedAndCharging ) == static_cast<uint32_t>( XCTypes::ShoreChargingChargeState::LockedAndCharging ) &&
            static_cast<uint32_t>( HJTypes::ShoreChargingChargeState::LockedAndChargingComplete ) == static_cast<uint32_t>( XCTypes::ShoreChargingChargeState::LockedAndChargingComplete ) &&
            static_cast<uint32_t>( HJTypes::ShoreChargingChargeState::LockedAndStopCharging ) == static_cast<uint32_t>( XCTypes::ShoreChargingChargeState::LockedAndStopCharging ) &&
            static_cast<uint32_t>( HJTypes::ShoreChargingChargeState::SignalToRemovePlugAndChargingComplete ) == static_cast<uint32_t>( XCTypes::ShoreChargingChargeState::SignalToRemovePlugAndChargingComplete ) &&
            static_cast<uint32_t>( HJTypes::ShoreChargingChargeState::SignalToRemovePlugAndChargingStopped ) == static_cast<uint32_t>( XCTypes::ShoreChargingChargeState::SignalToRemovePlugAndChargingStopped ) &&
            static_cast<uint32_t>( HJTypes::ShoreChargingChargeState::ChargingFault ) == static_cast<uint32_t>( XCTypes::ShoreChargingChargeState::ChargingFault ) &&
            static_cast<uint32_t>( HJTypes::ShoreChargingChargeState::NotFitted ) == static_cast<uint32_t>( XCTypes::ShoreChargingChargeState::Invalid ),
            "Implementation assumes identical enum values between HJTypes and XCTypes" );

        // Most values are identical, except for the addition in HJTypes of IdlePostCharge and Error,
        // which can (at least for now) still be mapped to equivalent values in XCTypes.
        switch ( state )
        {
            case HJTypes::ShoreChargingChargeState::IdlePreCharge:
            case HJTypes::ShoreChargingChargeState::SignalToConnectPlug:
            case HJTypes::ShoreChargingChargeState::ConnectedWithPermissionToCharge:
            case HJTypes::ShoreChargingChargeState::ConnectedAwaitingPermissionToCharge:
            case HJTypes::ShoreChargingChargeState::LockedAndStartCharging:
            case HJTypes::ShoreChargingChargeState::LockedAndCharging:
            case HJTypes::ShoreChargingChargeState::LockedAndChargingComplete:
            case HJTypes::ShoreChargingChargeState::LockedAndStopCharging:
            case HJTypes::ShoreChargingChargeState::SignalToRemovePlugAndChargingComplete:
            case HJTypes::ShoreChargingChargeState::SignalToRemovePlugAndChargingStopped:
            case HJTypes::ShoreChargingChargeState::ChargingFault:
                // Protected by static_assert above:
                return static_cast<XCTypes::ShoreChargingChargeState>( state );
            case HJTypes::ShoreChargingChargeState::IdlePostCharge:
                return XCTypes::ShoreChargingChargeState::Idle;
            case HJTypes::ShoreChargingChargeState::Error:
            case HJTypes::ShoreChargingChargeState::NotFitted:
                return XCTypes::ShoreChargingChargeState::Invalid;
            // No Default: Exhaustive enum
        }

        // Unknown values map to Invalid
        return XCTypes::ShoreChargingChargeState::Invalid;
    }

    HJTypes::GearboxState ToGearboxState( XCTypes::TransmissionGear gear )
    {
        switch ( gear )
        {
        case XCTypes::TransmissionGear::Reverse:
        case XCTypes::TransmissionGear::Reverse2:
            return HJTypes::GearboxState::Backflush;
        case XCTypes::TransmissionGear::Drive:
        case XCTypes::TransmissionGear::Drive2:
            return HJTypes::GearboxState::Drive;
        case XCTypes::TransmissionGear::Neutral:
            return HJTypes::GearboxState::Neutral;
        case XCTypes::TransmissionGear::NotFitted:
            return HJTypes::GearboxState::NotFitted;
        default:
            return HJTypes::GearboxState::Unknown;
        }
    }

    HJTypes::ElectricMachineMode ToElectricMachineMode( XCTypes::ElectricMachineMode mode )
    {
        switch ( mode )
        {
        case XCTypes::ElectricMachineMode::Off:
            return HJTypes::ElectricMachineMode::Off;
        case XCTypes::ElectricMachineMode::RPM:
            return HJTypes::ElectricMachineMode::RPM;
        case XCTypes::ElectricMachineMode::Power:
            return HJTypes::ElectricMachineMode::Power;
        case XCTypes::ElectricMachineMode::NotFitted:
            return HJTypes::ElectricMachineMode::NotFitted;
        case XCTypes::ElectricMachineMode::Unknown:
        default:
            return HJTypes::ElectricMachineMode::Unknown;
        }
    }

    HJTypes::EnergyStorageSystemStatus ToEnergyStorageSystemStatus( XCTypes::EnergyStorageSystemStatus mode )
    {
        switch ( mode )
        {
        case XCTypes::EnergyStorageSystemStatus::Disconnected:
            return HJTypes::EnergyStorageSystemStatus::Disconnected;
        case XCTypes::EnergyStorageSystemStatus::Discharging:
            return HJTypes::EnergyStorageSystemStatus::Discharging;
        case XCTypes::EnergyStorageSystemStatus::VesselCharging:
            return HJTypes::EnergyStorageSystemStatus::VesselCharging;
        case XCTypes::EnergyStorageSystemStatus::ShoreCharging:
            return HJTypes::EnergyStorageSystemStatus::ShoreCharging;
        case XCTypes::EnergyStorageSystemStatus::NotFitted:
            return HJTypes::EnergyStorageSystemStatus::NotFitted;
        case XCTypes::EnergyStorageSystemStatus::Unknown:
        default:
            return HJTypes::EnergyStorageSystemStatus::Unknown;
        }
    }

    HJTypes::Discrete ToDiscrete( XCTypes::Discrete value )
    {
        // See above for static_asserts that prove this cast is a correct conversion:
        return static_cast<HJTypes::Discrete>( value );
    }

    HJTypes::OperationalStatus ToOperationalStatus( XCTypes::OperationalStatus status )
    {
        static_assert(
            static_cast<uint32_t>( HJTypes::OperationalStatus::Invalid ) == static_cast<uint32_t>( XCTypes::OperationalStatus::Invalid ) &&
            static_cast<uint32_t>( HJTypes::OperationalStatus::PendingOffline ) == static_cast<uint32_t>( XCTypes::OperationalStatus::PendingOffline ) &&
            static_cast<uint32_t>( HJTypes::OperationalStatus::Offline ) == static_cast<uint32_t>( XCTypes::OperationalStatus::Offline ) &&
            static_cast<uint32_t>( HJTypes::OperationalStatus::PendingOnline ) == static_cast<uint32_t>( XCTypes::OperationalStatus::PendingOnline ) &&
            static_cast<uint32_t>( HJTypes::OperationalStatus::Online ) == static_cast<uint32_t>( XCTypes::OperationalStatus::Online ) &&
            static_cast<uint32_t>( HJTypes::OperationalStatus::NotFitted ) == static_cast<uint32_t>( XCTypes::OperationalStatus::NotFitted ),
            "Implementation assumes identical enum values between HJTypes and XCTypes" );

        return static_cast<HJTypes::OperationalStatus>( status );
    }



}
// namespace AVX3
