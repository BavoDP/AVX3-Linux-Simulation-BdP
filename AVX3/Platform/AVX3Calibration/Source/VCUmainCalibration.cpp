/// Class providing access to calibration data for the VCUmain device.
/// The data is read from the VCUmainEnvironmentHardwareTable
///
/// @file   VCUmainCalibration.cpp
/// @date   03/10/2016
///

// Includes
#include "AVX3Calibration/VCUmainCalibration.h"

#include "HJMemoryStructures/EnvironmentHardwareTable.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HJDataUtilities/Convert.h"

using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;


// Local data
SmartType<Voltage::BaseT, Voltage::Error> VCUmainCalibration::InternalADCVREF;
SmartType<UnityScalarBipolarLong::BaseT, UnityScalarBipolarLong::Error> VCUmainCalibration::INVENSENSEQw;
SmartType<UnityScalarBipolarLong::BaseT, UnityScalarBipolarLong::Error> VCUmainCalibration::INVENSENSEQx;
SmartType<UnityScalarBipolarLong::BaseT, UnityScalarBipolarLong::Error> VCUmainCalibration::INVENSENSEQy;
SmartType<UnityScalarBipolarLong::BaseT, UnityScalarBipolarLong::Error> VCUmainCalibration::INVENSENSEQz;

ErrorNo VCUmainCalibration::Status = ErrorNotInitialised;
const HamJet::Structures::AVX3MemoryStructures::VCUmainEnvironmentHardwareTable *VCUmainCalibration::_pvcumainEnvironmentHardwareTable = nullptr;


// Local functions
void VCUmainCalibration::Init()
{
    _pvcumainEnvironmentHardwareTable = VCUmainEnvironmentHardwareTable::Get();

    if (_pvcumainEnvironmentHardwareTable == nullptr || !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData(&_pvcumainEnvironmentHardwareTable->Header))
    {
        _DEBUG_ASSERT_(false);
        // Invalid hardware table. Keep defaults
        Status = ErrorInvalid;
    }
    else if (!HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat(&_pvcumainEnvironmentHardwareTable->Header, VCUmainEnvironmentHardwareTable::FormatMajor))
    {
        _DEBUG_ASSERT_(false);
        // Invalid format. Keep defaults
        Status = ErrorVersion;
    }
    else if ( _pvcumainEnvironmentHardwareTable->Header.Format.Minor < VCUmainEnvironmentHardwareTable::FormatMinor )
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
    if ( (Status == ErrorOK) || (Status == ErrorTruncated) )
    {
        if ( _pvcumainEnvironmentHardwareTable->Header.Format.Major == 1 )
        {
            UpdateFrom1v0();

            if ( _pvcumainEnvironmentHardwareTable->Header.Format.Minor >= 1 )
            {
                UpdateExtendedFrom1v1();
            }
            else
            {
                Default1v1Extensions();
            }
        }
    }

    // Lock down the entire interface, defaulted or updated.
    LockInterface();
}

void VCUmainCalibration::UpdateFrom1v0()
{
    InternalADCVREF = _pvcumainEnvironmentHardwareTable->InternalADCVREF;
}

void VCUmainCalibration::UpdateExtendedFrom1v1()
{
    INVENSENSEQw = _pvcumainEnvironmentHardwareTable->INVENSENSEQw;
    INVENSENSEQx = _pvcumainEnvironmentHardwareTable->INVENSENSEQx;
    INVENSENSEQy = _pvcumainEnvironmentHardwareTable->INVENSENSEQy;
    INVENSENSEQz = _pvcumainEnvironmentHardwareTable->INVENSENSEQz;
}

void VCUmainCalibration::Default1v1Extensions()
{
    // All hardware built prior to 1.3 (and odds are a lot of it built afterwards)
    // has the following INVENSENSE orientations. Note this is not defaulted by the
    // SmartType itself as we still want Error in the case of an invalid table.
    // PENDING: Triple check the quaternions!
    // Rotated 180deg about X
    INVENSENSEQw = Convert::ConstantTo<UnityScalarBipolarLong>( 0 );
    INVENSENSEQx = Convert::ConstantTo<UnityScalarBipolarLong>( 1 );
    INVENSENSEQy = Convert::ConstantTo<UnityScalarBipolarLong>( 0 );
    INVENSENSEQz = Convert::ConstantTo<UnityScalarBipolarLong>( 0 );
}

void VCUmainCalibration::LockInterface()
{
    InternalADCVREF.Lock();

    INVENSENSEQw.Lock();
    INVENSENSEQx.Lock();
    INVENSENSEQy.Lock();
    INVENSENSEQz.Lock();
}
