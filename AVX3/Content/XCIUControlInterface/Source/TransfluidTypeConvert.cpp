/// Converts HJ Types into Transfluid Types, and vice versa.
///

// Includes
#include "TransfluidTypeConvert.h"

using namespace HamJet::Types;


namespace AVX3
{

TransfluidTypes::DriveMode ToDriveMode( AVX3Types::VesselPowerMode value )
{
    switch ( value )
    {
    case AVX3Types::VesselPowerMode::Diesel:
        return TransfluidTypes::DriveMode::DieselMode;
    case AVX3Types::VesselPowerMode::Electric:
        return TransfluidTypes::DriveMode::ElectricMode;
    case AVX3Types::VesselPowerMode::Generation:
        return TransfluidTypes::DriveMode::GenerationMode;
    case AVX3Types::VesselPowerMode::Boost:
        return TransfluidTypes::DriveMode::BoostMode;
    case AVX3Types::VesselPowerMode::ElectricOrDieselOrBoost:
    case AVX3Types::VesselPowerMode::ElectricOrGenerationOrBoost:
    case AVX3Types::VesselPowerMode::Failsafe:
    case AVX3Types::VesselPowerMode::Invalid:
        return TransfluidTypes::DriveMode::NoControl;
    default:
        break;
    }
    return TransfluidTypes::DriveMode::NoControl;
}

AVX3Types::PropulsionLinePowerMode ToPropulsionLinePowerMode( TransfluidTypes::DriveMode value )
{
    // The AVX equivalent of "Drive Mode" is called "Power Mode" (not to be confused with the Power Mode of Electric Machines).
    // We perform the translation in the XCIU (see TransfluidControlInterface.cpp)
    switch ( value )
    {
        case TransfluidTypes::DriveMode::DieselMode:
            return AVX3Types::PropulsionLinePowerMode::Diesel;
        case TransfluidTypes::DriveMode::ElectricMode:
            return AVX3Types::PropulsionLinePowerMode::Electric;
        case TransfluidTypes::DriveMode::BoostMode:
            return AVX3Types::PropulsionLinePowerMode::Boost;
        case TransfluidTypes::DriveMode::GenerationMode:
            return AVX3Types::PropulsionLinePowerMode::Generation;
        case TransfluidTypes::DriveMode::TransitionMode:
            return AVX3Types::PropulsionLinePowerMode::EngagingDiesel;
        case TransfluidTypes::DriveMode::NoControl:
            // 'NoControl' is equivalent to Failsafe.
            return AVX3Types::PropulsionLinePowerMode::Failsafe;
        default:
            break;
    }
    return AVX3Types::PropulsionLinePowerMode::Invalid;
}


HJTypes::GearboxState ToGearboxState( TransfluidTypes::GearState gear )
{
    switch ( gear )
    {
        case TransfluidTypes::GearState::Forward:
            return HJTypes::GearboxState::Drive;
        case TransfluidTypes::GearState::Neutral:
            return HJTypes::GearboxState::Neutral;
        default:
            break;
    }
    return HJTypes::GearboxState::Unknown;
}

}
// namespace AVX3