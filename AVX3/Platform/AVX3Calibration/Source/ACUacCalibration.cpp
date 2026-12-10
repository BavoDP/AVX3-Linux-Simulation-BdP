/// Class providing access to calibration data for the ACUac device.
/// The data is read from the ACUacEnvironmentHardwareTable
///
/// @file   ACUacCalibration.cpp
/// @date   08/01/2018
///

// Includes
#include "AVX3Calibration/ACUacCalibration.h"

#include "HJMemoryStructures/EnvironmentHardwareTable.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HJDataUtilities/Convert.h"


using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;

// Local data
SmartType<Voltage::BaseT, Voltage::Error> ACUacCalibration::InternalADCVREF;

SmartType<UnityScalarBipolarLong::BaseT, UnityScalarBipolarLong::Error> ACUacCalibration::CHIMUQw;
SmartType<UnityScalarBipolarLong::BaseT, UnityScalarBipolarLong::Error> ACUacCalibration::CHIMUQx;
SmartType<UnityScalarBipolarLong::BaseT, UnityScalarBipolarLong::Error> ACUacCalibration::CHIMUQy;
SmartType<UnityScalarBipolarLong::BaseT, UnityScalarBipolarLong::Error> ACUacCalibration::CHIMUQz;

SmartType<UnityScalarBipolarLong::BaseT, UnityScalarBipolarLong::Error> ACUacCalibration::XSENSQw;
SmartType<UnityScalarBipolarLong::BaseT, UnityScalarBipolarLong::Error> ACUacCalibration::XSENSQx;
SmartType<UnityScalarBipolarLong::BaseT, UnityScalarBipolarLong::Error> ACUacCalibration::XSENSQy;
SmartType<UnityScalarBipolarLong::BaseT, UnityScalarBipolarLong::Error> ACUacCalibration::XSENSQz;

SmartType<UnityScalarBipolarLong::BaseT, UnityScalarBipolarLong::Error> ACUacCalibration::INVENSENSE1Qw;
SmartType<UnityScalarBipolarLong::BaseT, UnityScalarBipolarLong::Error> ACUacCalibration::INVENSENSE1Qx;
SmartType<UnityScalarBipolarLong::BaseT, UnityScalarBipolarLong::Error> ACUacCalibration::INVENSENSE1Qy;
SmartType<UnityScalarBipolarLong::BaseT, UnityScalarBipolarLong::Error> ACUacCalibration::INVENSENSE1Qz;

SmartType<UnityScalarBipolarLong::BaseT, UnityScalarBipolarLong::Error> ACUacCalibration::INVENSENSE2Qw;
SmartType<UnityScalarBipolarLong::BaseT, UnityScalarBipolarLong::Error> ACUacCalibration::INVENSENSE2Qx;
SmartType<UnityScalarBipolarLong::BaseT, UnityScalarBipolarLong::Error> ACUacCalibration::INVENSENSE2Qy;
SmartType<UnityScalarBipolarLong::BaseT, UnityScalarBipolarLong::Error> ACUacCalibration::INVENSENSE2Qz;

ErrorNo ACUacCalibration::Status = ErrorNotInitialised;
const HamJet::Structures::AVX3MemoryStructures::ACUacEnvironmentHardwareTable *ACUacCalibration::_pacuacEnvironmentHardwareTable = nullptr;

// Local functions
void ACUacCalibration::Init()
{
    _pacuacEnvironmentHardwareTable = ACUacEnvironmentHardwareTable::Get();

    if (_pacuacEnvironmentHardwareTable == nullptr || !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData(&_pacuacEnvironmentHardwareTable->Header))
    {
        _DEBUG_ASSERT_(false);
        // Invalid hardware table. Keep defaults
        Status = ErrorInvalid;
    }
    else if (!HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat(&_pacuacEnvironmentHardwareTable->Header, ACUacEnvironmentHardwareTable::FormatMajor))
    {
        _DEBUG_ASSERT_(false);
        // Invalid format. Keep defaults
        Status = ErrorVersion;
    }
    else if ( _pacuacEnvironmentHardwareTable->Header.Format.Minor < ACUacEnvironmentHardwareTable::FormatMinor )
    {
        // Some fields are OK. Keep defaults for all others
        Status = ErrorTruncated;
    }
    else
    {
        // Everything is OK!
        Status = ErrorOK;
    }

    // Update the calibration fields as necessary
    if ((Status == ErrorOK) || (Status == ErrorTruncated))
    {
        if (_pacuacEnvironmentHardwareTable->Header.Format.Major == 1)
        {
            UpdateFrom1v0();

            if (_pacuacEnvironmentHardwareTable->Header.Format.Minor >= 1)
            {
                UpdateExtendedFrom1v1();
            }
            if ( _pacuacEnvironmentHardwareTable->Header.Format.Minor >= 2 )
            {
                UpdateExtendedFrom1v2();
            }
            if ( _pacuacEnvironmentHardwareTable->Header.Format.Minor >= 3 )
            {
                UpdateExtendedFrom1v3();
            }
            else
            {
                Default1v3Extensions();
            }
        }
    }

    // Lock down the entire interface, defaulted or updated.
    LockInterface();
}

void ACUacCalibration::UpdateFrom1v0()
{
    InternalADCVREF = _pacuacEnvironmentHardwareTable->InternalADCVREF;

    CHIMUQw = _pacuacEnvironmentHardwareTable->CHIMUQw;
    CHIMUQx = _pacuacEnvironmentHardwareTable->CHIMUQx;
    CHIMUQy = _pacuacEnvironmentHardwareTable->CHIMUQy;
    CHIMUQz = _pacuacEnvironmentHardwareTable->CHIMUQz;
}

void ACUacCalibration::UpdateExtendedFrom1v1()
{
    XSENSQw = _pacuacEnvironmentHardwareTable->XSENSQw;
    XSENSQx = _pacuacEnvironmentHardwareTable->XSENSQx;
    XSENSQy = _pacuacEnvironmentHardwareTable->XSENSQy;
    XSENSQz = _pacuacEnvironmentHardwareTable->XSENSQz;
}

void ACUacCalibration::UpdateExtendedFrom1v2()
{
    // No additional calibration fields in 1.2
}

void ACUacCalibration::UpdateExtendedFrom1v3()
{
    INVENSENSE1Qw = _pacuacEnvironmentHardwareTable->INVENSENSE1Qw;
    INVENSENSE1Qx = _pacuacEnvironmentHardwareTable->INVENSENSE1Qx;
    INVENSENSE1Qy = _pacuacEnvironmentHardwareTable->INVENSENSE1Qy;
    INVENSENSE1Qz = _pacuacEnvironmentHardwareTable->INVENSENSE1Qz;

    INVENSENSE2Qw = _pacuacEnvironmentHardwareTable->INVENSENSE2Qw;
    INVENSENSE2Qx = _pacuacEnvironmentHardwareTable->INVENSENSE2Qx;
    INVENSENSE2Qy = _pacuacEnvironmentHardwareTable->INVENSENSE2Qy;
    INVENSENSE2Qz = _pacuacEnvironmentHardwareTable->INVENSENSE2Qz;
}

void ACUacCalibration::Default1v3Extensions()
{
    // All hardware built prior to 1.3 (and odds are a lot of it built afterwards)
    // has the following INVENSENSE orientations. Note this is not defaulted by the
    // SmartType itself as we still want Error in the case of an invalid table.
    // PENDING: Double check that INVENSENSE1 is top and 2 is bottom.
    // PENDING: Triple check the quaternions!
    // Top: rotated 180deg about X, then -90deg about Z
    INVENSENSE1Qw = Convert::ConstantTo<UnityScalarBipolarLong>( 0 );
    INVENSENSE1Qx = Convert::ConstantTo<UnityScalarBipolarLong>( 0 );
    // We have to provide enough precision to exactly equal the value in the ACU Manufacturing Information (117567C).
    // The call to Convert is really just for the benefit of the future reader:
    constexpr auto halfSqrt2 = Convert::ConstantTo<UnityScalarBipolarLong>( 0.707106781 );
    static_assert( halfSqrt2 == 1414213562, "" );
    INVENSENSE1Qy = halfSqrt2;
    INVENSENSE1Qz = halfSqrt2;

    // Bottom: rotated 180deg about Z (same as XSens at this point in time)
    INVENSENSE2Qw = Convert::ConstantTo<UnityScalarBipolarLong>( 0 );
    INVENSENSE2Qx = Convert::ConstantTo<UnityScalarBipolarLong>( 0 );
    INVENSENSE2Qy = Convert::ConstantTo<UnityScalarBipolarLong>( 0 );
    INVENSENSE2Qz = Convert::ConstantTo<UnityScalarBipolarLong>( 1 );
}

void ACUacCalibration::LockInterface()
{
    InternalADCVREF.Lock();

    CHIMUQw.Lock();
    CHIMUQx.Lock();
    CHIMUQy.Lock();
    CHIMUQz.Lock();

    XSENSQw.Lock();
    XSENSQx.Lock();
    XSENSQy.Lock();
    XSENSQz.Lock();
}
