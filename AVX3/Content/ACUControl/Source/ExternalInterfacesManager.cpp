/// ACUControl-specific External Interface Management.
/// Controls power supplies and comms interfaces for external equipment such as GPS.
///

// Includes
#include "ExternalInterfacesManager.h"
#include "ACUControlParameters.h"
#include "ACUControlMeasurements.h"
#include "VesselKinematicsMonitor.h"

#include "Generated/HWMap.h"

#include "HamRTime/Macros.h"
#include "HamRTime/Math/Math.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Utilities/LeakyBucket.h"

#include "HJHAL/HAL.h"

#include "AVX3Population/ACUacPopulation.h"
#include "AVX3Calibration/ACUacCalibration.h"

#include "HJDataUtilities/Convert.h"

using namespace HamJet::Data::Utilities;
using namespace HamJet::Drivers;
using namespace HamJet::RTE::Math;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::Characteristics::Population;
using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;


namespace AVX3
{
    // Local Data
    const ExternalInterfacesManager::ConfigurationMap ExternalInterfacesManager::_ConfigurationMapping[] =
    {
        // Key                  | 48VCIsOn  | 5VCIsOn   | 12VSIsOn      | 12VNIsOn  | SCommsIsOn |
        //                      | GPS Baud  | GPS Serial                | GPS Port | Serial Mode
        // IMPORTANT! Keep the 'Invalid' one at index '0' as we use it as a Fallback.
        // NOTE that is looks a helluva lot like the 'VectorV104' configuration - this is so that
        // an un-bound ACU can still be used for GPS Testing.
        { GPSType::Invalid,     { true,       true,       true,           false,      true,
                                  // Initialise VesselKinematicsMonitor using the VectorVx0x GPS driver by default, this
                                  // might get overriden later if we're told to use the vShip driver
                                  38400,      HWMap::USARTPort::SER_1,    HWMap::GPSPort::GPS, SerialCommsMode::RS232 } },
        { GPSType::VectorV104,  { true,       true,       true,           false,      true,
                                  // In normal operation the baud rate will have been initialised to 38k4 on startup, however this
                                  // is here to handle the case a re-bind changes from a VShip to a Vector
                                  38400,      HWMap::USARTPort::SER_1,    HWMap::GPSPort::GPS, SerialCommsMode::RS232 } },
        { GPSType::VectorV200,  { true,       true,       true,           false,      true,
                                  // In normal operation the baud rate will have been initialised to 38k4 on startup, however this
                                  // is here to handle the case a re-bind changes from a VShip to a Vector
                                  38400,      HWMap::USARTPort::SER_1,    HWMap::GPSPort::GPS, SerialCommsMode::RS232 } },
        { GPSType::VShip,       { false,      true,       false,          false,      true,
                                  // Here, we override the Baud rate to 115k2 - which is the only baud
                                  // rate that vShip can send at (the vShip UI to set baud rate doesn't work!)
                                  115200,     HWMap::USARTPort::SER_1,    HWMap::GPSPort::GPS, SerialCommsMode::RS232 } },
        { GPSType::VectorV123,  { true,       true,       true,           false,      true,
                                  // In normal operation the baud rate will have been initialised to 38k4 on startup, however this
                                  // is here to handle the case a re-bind changes from a VShip to a Vector
                                  38400,      HWMap::USARTPort::SER_1,    HWMap::GPSPort::GPS, SerialCommsMode::RS422 } },
        { GPSType::Generic,     { true,       true,       true,           false,      true,
                                  // In normal operation the baud rate will have been initialised to the parameter value, this is a 
                                  // default place holder with the most common GPS baud rate
                                  38400,      HWMap::USARTPort::SER_1,    HWMap::GPSPort::GPS, SerialCommsMode::RS422 } }
    };

    // Dummy Diagnostics
    static GPSDriverDiagnostics DefaultGPSDriverDiagnostics;
    static IMUDriverDiagnostics DefaultIMUDriverDiagnostics;

    GPSDriver* ExternalInterfacesManager::_pgps = nullptr;
    VRUDriver* ExternalInterfacesManager::_pvru = nullptr;

    Quaternion ExternalInterfacesManager::_overallOrientation = { NAN, NAN, NAN, NAN };

    HamJet::RTE::Timing::ExpiryTimer ExternalInterfacesManager::_gpsSoftwareVersionExpiry;

    uint8_t ExternalInterfacesManager::_vruSoftwareVersionMajor = UINT8_MAX;
    uint8_t ExternalInterfacesManager::_vruSoftwareVersionMinor = UINT8_MAX;
    uint8_t ExternalInterfacesManager::_vruSoftwareVersionRevision = UINT8_MAX;
    uint32_t ExternalInterfacesManager::_vruSoftwareVersionBuildNumber = UINT32_MAX;
    uint32_t ExternalInterfacesManager::_vruSoftwareVersionSvnRevision = UINT32_MAX;
    bool ExternalInterfacesManager::_vruSoftwareVersionFetched = false;

    // Class Implementation

    void ExternalInterfacesManager::Init()
    {
        _gpsSoftwareVersionExpiry.Start( _GPSSofwareVersionTimeout );

        const Configuration& config = ConfigurationMap::Find( _ConfigurationMapping, NUM_ELEMS( _ConfigurationMapping ),
                                                              ACUControlParameters::GPSType(), _ConfigurationMapping[0].Value );

        InitPowerSupplies( config );

        InitSerialComms( config );

        SelectAndInitVRU();
        _vruSoftwareVersionFetched = false;

        SelectAndInitGPS( config );

        // Prime the IsAllowed check now
        (void)GPSIsAllowed();

        ExternalKinematicsInterfaceChanged( _pgps, _pvru );
    }

    void ExternalInterfacesManager::InitSerialComms( const AVX3::ExternalInterfacesManager::Configuration& config )
    {
        // Switch Comms (NOTE - double-negatives due to 'SHDN#' line)
        HAL::WritePin( HWMap::OutputSER_S_SHDN, !config.SerialCommsIsOn, true );

        if ( config.SerialCommsIsOn )
        {
            // Enable GPS Comms (RS485/RS232 ) mode based on GPSType() - currently defaults to RS232
            HAL::WritePin( HWMap::OutputSER_S_MODE, config.SerialMode == ExternalInterfacesManager::SerialCommsMode::RS422, true );
        }

        // Only turn on (un-shutdown) the SER_D comms if we have a Differential GPS connected
        HAL::WritePin( HWMap::OutputSER_D_SHDN, !ACUControlParameters::RTCMIsFitted(), true );

        // PENDING: Still to do:
        //  - SER_D_MODE        |   For RS485/RS232 (Hardware defaults to RS232)
        //
        //  - SER_2_RX_SRC      |
        //  - SER_D_TX_SRC      | For more advanced serial port configuration (Hardware
        //  - SER_B_TX_SRC      |   defaults to directly routing DGPS to GPS)
        //  - SER_B_TX_EN#      |
    }

    void ExternalInterfacesManager::InitPowerSupplies( const AVX3::ExternalInterfacesManager::Configuration& config )
    {
        // Switch 48V_C (NOTE - double-negatives due to 'SHDN#' line)
        HAL::WritePin( HWMap::OutputPWR_SHDN_A, !config.Power48VCIsOn, true );
        HAL::WritePin( HWMap::OutputPWR_SHDN_B, !config.Power48VCIsOn, true );
        // Switch 5VC
        HAL::WritePin( HWMap::OutputPWR_5VC_ON, config.Power5VCIsOn, true );
        // Switch Isolated 12V PSU
        HAL::WritePin( HWMap::OutputPWR_S_ON, config.PowerSerial12VIsOn, true );
        HAL::WritePin( HWMap::OutputPWR_N_ON, config.PowerCAN12VIsOn, true );
    }

    void ExternalInterfacesManager::SelectAndInitVRU()
    {
        Quaternion deviceOrientation;
        Quaternion unitOrientation;

        bool unitOrientationIsAvailable = IsInRange( (UnityScalarBipolarLong) ACUControlParameters::AHReferenceQw() ) &&
                                          IsInRange( (UnityScalarBipolarLong) ACUControlParameters::AHReferenceQx() ) &&
                                          IsInRange( (UnityScalarBipolarLong) ACUControlParameters::AHReferenceQy() ) &&
                                          IsInRange( (UnityScalarBipolarLong) ACUControlParameters::AHReferenceQz() );
        bool deviceOrientationIsAvailable = false;

        if ( unitOrientationIsAvailable )
        {
            unitOrientation = { Convert::ToFloat( ACUControlParameters::AHReferenceQw() ),
                                Convert::ToFloat( ACUControlParameters::AHReferenceQx() ),
                                Convert::ToFloat( ACUControlParameters::AHReferenceQy() ),
                                Convert::ToFloat( ACUControlParameters::AHReferenceQz() ) };
        }

        if ( ACUacPopulation::XSENSFitted )
        {
            // Prefer the Xsens if it is fitted
            _pvru = HAL::VRUPort( HWMap::VRUPort::Xsens );

            deviceOrientationIsAvailable = ( !ACUacCalibration::XSENSQw.IsDefaulted() ) &&
                                           IsInRange( (UnityScalarBipolarLong) ACUacCalibration::XSENSQw ) &&
                                           ( !ACUacCalibration::XSENSQx.IsDefaulted() ) &&
                                           IsInRange( (UnityScalarBipolarLong) ACUacCalibration::XSENSQx ) &&
                                           ( !ACUacCalibration::XSENSQy.IsDefaulted() ) &&
                                           IsInRange( (UnityScalarBipolarLong) ACUacCalibration::XSENSQy ) &&
                                           ( !ACUacCalibration::XSENSQz.IsDefaulted() ) &&
                                           IsInRange( (UnityScalarBipolarLong) ACUacCalibration::XSENSQz );

            if ( deviceOrientationIsAvailable )
            {
                deviceOrientation = { Convert::ToFloat( (UnityScalarBipolarLong) ACUacCalibration::XSENSQw ),
                                      Convert::ToFloat( (UnityScalarBipolarLong) ACUacCalibration::XSENSQx ),
                                      Convert::ToFloat( (UnityScalarBipolarLong) ACUacCalibration::XSENSQy ),
                                      Convert::ToFloat( (UnityScalarBipolarLong) ACUacCalibration::XSENSQz ) };

            }

        }
        else if ( ACUacPopulation::CHIMUFitted )
        {
            // Xsens not fitted - use the CHIMU
            _pvru = HAL::VRUPort( HWMap::VRUPort::CHIMU );

            deviceOrientationIsAvailable = ( !ACUacCalibration::CHIMUQw.IsDefaulted() ) &&
                                           IsInRange( (UnityScalarBipolarLong) ACUacCalibration::CHIMUQw ) &&
                                           ( !ACUacCalibration::CHIMUQx.IsDefaulted() ) &&
                                           IsInRange( (UnityScalarBipolarLong) ACUacCalibration::CHIMUQx ) &&
                                           ( !ACUacCalibration::CHIMUQy.IsDefaulted() ) &&
                                           IsInRange( (UnityScalarBipolarLong) ACUacCalibration::CHIMUQy ) &&
                                           ( !ACUacCalibration::CHIMUQz.IsDefaulted() ) &&
                                           IsInRange( (UnityScalarBipolarLong) ACUacCalibration::CHIMUQz );

            if ( deviceOrientationIsAvailable )
            {
                deviceOrientation = { Convert::ToFloat( (UnityScalarBipolarLong) ACUacCalibration::CHIMUQw ),
                                      Convert::ToFloat( (UnityScalarBipolarLong) ACUacCalibration::CHIMUQx ),
                                      Convert::ToFloat( (UnityScalarBipolarLong) ACUacCalibration::CHIMUQy ),
                                      Convert::ToFloat( (UnityScalarBipolarLong) ACUacCalibration::CHIMUQz ) };
            }
        }
        else
        {
            // No IMU fitted - leave pvru as nullptr
            // This will cause a nullptr to be passed to VesselKinematicsMonitor - let it
            // decide what to do about it.
        }

        _DEBUG_ASSERT_( deviceOrientationIsAvailable );
        if ( deviceOrientationIsAvailable )
        {
            if ( unitOrientationIsAvailable )
            {
                // Calculate the quaternion to rotate from the vessel frame to the device (VRU) frame.
                //
                // Unfortunately, this isn't as simple as multiplying the device orientation (qDev) and the
                // unit orientation (qUnit), because the device orientation is specified in the unit (ACU)
                // frame, but the unit orientation is specified in the vessel frame.
                //
                // First transform the unit orientation to the device frame. The unit orientation (qUnit) can
                // be considered as a rotation specified in the vessel frame. Transforming this to the unit
                // frame gives the same quaternion (since qqq^{-1} = q). Since the device orientation (qDev)
                // is a rotation from the unit frame to the device frame, we can transform qUnit to the device
                // frame by rotating it by qDev using the Hamilton product (named for a less important Mr.
                // Hamilton), e.g. to apply the rotation represented by q to A, the transform A' is given by
                // A' = qAq^{-1}, or in our case qDev * qUnit * qDev^{-1}
                Quaternion unitOrientationDeviceFrame = deviceOrientation * unitOrientation * deviceOrientation.Inverse();

                // Now multiply the device orientation by the transformed unit orientation (qDev * qUnit) This
                // gives a quaternion that represents rotating first by the unit orientation, then by the
                // device orientation, which is equivalent to the orientation of the device in the vessel
                // frame, or equivalently a rotation that will transform the vessel frame to the device frame.
                _overallOrientation =  deviceOrientation * unitOrientationDeviceFrame;
            }
            else
            {
                // Just apply the device orientation
                _overallOrientation = deviceOrientation;
            }


            if ( _pvru != nullptr )
            {
                _pvru->SetOrientation( _overallOrientation );
            }
        }
        else
        {
            // No device orientation from the HW table! Don't apply ANY rotations
            // Set pvru to nullptr - this means we'll initialise the VesselKinematics with a nullptr
            // because the Chimu isn't in a useable state. Let it handle the consequences.
            _pvru = nullptr;
        }
    }

    void ExternalInterfacesManager::SelectAndInitGPS( const AVX3::ExternalInterfacesManager::Configuration& config )
    {
        // ALL GPSs use the same Port
        if ( config.SerialCommsIsOn )
        {
            HamJet::Drivers::USARTDriver* pgpsSerialPort = HAL::USARTPort( config.GPSSerialPort );
            if ( ACUControlParameters::GPSType() == GPSType::Generic )
            {
                pgpsSerialPort->SetBaudRate( Convert::ToInteger<uint32_t>( ACUControlParameters::GPSBaudRate() ) );
            }
            else
            {
                pgpsSerialPort->SetBaudRate( config.GPSSerialBaudRate );
            }
        }

        _pgps = HAL::GPSPort( config.GPSPort );
        _pgps->SetGPSType( ACUControlParameters::GPSType() );
    }

    void ExternalInterfacesManager::HandleNewParametersLoaded()
    {
        // Doing a cheap Re-Init will do everything we need...
        Init();
    }

    void ExternalInterfacesManager::HandleMeasurementsUpdated()
    {
        // Currently only need to restart the GPS Software Versin Expiry timer,
        // but may need to do a full re-init in the future.
        _gpsSoftwareVersionExpiry.Start( _GPSSofwareVersionTimeout );
    }

    bool ExternalInterfacesManager::Power48VCIsOn()
    {
        return ConfigurationMap::Find( _ConfigurationMapping, NUM_ELEMS(_ConfigurationMapping),
                                       ACUControlParameters::GPSType(), _ConfigurationMapping[0].Value).Power48VCIsOn;
    }

    bool ExternalInterfacesManager::PowerSerial12VIsOn()
    {
        return ConfigurationMap::Find( _ConfigurationMapping, NUM_ELEMS(_ConfigurationMapping),
                                       ACUControlParameters::GPSType(), _ConfigurationMapping[0].Value).PowerSerial12VIsOn;
    }

    bool ExternalInterfacesManager::PowerCAN12VIsOn()
    {
        return ConfigurationMap::Find( _ConfigurationMapping, NUM_ELEMS(_ConfigurationMapping),
                                       ACUControlParameters::GPSType(), _ConfigurationMapping[0].Value).PowerCAN12VIsOn;
    }

    Discrete ExternalInterfacesManager::GPSIsAllowed()
    {
        static Discrete isAllowed = Discrete::NotFitted;

        if ( _pgps != nullptr )
        {
            if ( _gpsSoftwareVersionExpiry.IsRunning() )
            {
                const char* psoftwareVersionMeasurement = ACUControlMeasurements::GPSSoftwareVersion();
                const char* psoftwareVersion = nullptr;

                if ( ( psoftwareVersionMeasurement != nullptr ) &&
                      _pgps->SoftwareVersion( &psoftwareVersion ) &&
                      ( psoftwareVersion != nullptr ) )
                {
                    isAllowed = ( strcmp( psoftwareVersion, psoftwareVersionMeasurement ) == 0 ) ? Discrete::On : Discrete::Off;
                    _gpsSoftwareVersionExpiry.Stop();
                }
                else if ( _gpsSoftwareVersionExpiry.IsExpired() )
                {
                    isAllowed = Discrete::Error;
                    _gpsSoftwareVersionExpiry.Stop();
                }
                else
                {
                    // Handle the case where the timer was restarted
                    isAllowed = Discrete::NotFitted;
                }
            }
            else
            {
                // Do nothing, timer has been stopped and hence the approval
                // decision has been made, go with that until the timer is
                // restarted.
            }
        }

        return isAllowed;
    }

    GPSDriver* ExternalInterfacesManager::GPSDriver()
    {
        return _pgps;
    }

    VRUDriver* ExternalInterfacesManager::VRUDriver()
    {
        return _pvru;
    }

    GPSDriverDiagnostics* ExternalInterfacesManager::GPSDiagnostics()
    {
        return ( _pgps != nullptr ) ? (GPSDriverDiagnostics*)_pgps : &DefaultGPSDriverDiagnostics;
    }

    IMUDriverDiagnostics* ExternalInterfacesManager::IMUDiagnostics()
    {
        return ( _pvru != nullptr ) ? (IMUDriverDiagnostics*)_pvru : &DefaultIMUDriverDiagnostics;
    }

    UnityScalarBipolarLong ExternalInterfacesManager::OrientationQw()
    {
        return Convert::FloatTo<HJTypes::UnityScalarBipolarLong>( _overallOrientation.Qw );
    }

    UnityScalarBipolarLong ExternalInterfacesManager::OrientationQx()
    {
        return Convert::FloatTo<HJTypes::UnityScalarBipolarLong>( _overallOrientation.Qx );
    }

    UnityScalarBipolarLong ExternalInterfacesManager::OrientationQy()
    {
        return Convert::FloatTo<HJTypes::UnityScalarBipolarLong>( _overallOrientation.Qy );
    }

    UnityScalarBipolarLong ExternalInterfacesManager::OrientationQz()
    {
        return Convert::FloatTo<HJTypes::UnityScalarBipolarLong>( _overallOrientation.Qz );
    }

    uint8_t ExternalInterfacesManager::VRUSoftwareVersionMajor()
    {
        if ( _pvru != nullptr  )
        {
            if ( !_vruSoftwareVersionFetched )
            {
                _vruSoftwareVersionFetched = _pvru->UpdateSoftwareVersion();
            }

            if ( _vruSoftwareVersionFetched )
            {
                _vruSoftwareVersionMajor = _pvru->SoftwareVersion().Major;
            }
        }

        return _vruSoftwareVersionMajor;
    }

    uint8_t ExternalInterfacesManager::VRUSoftwareVersionMinor()
    {
        if ( _pvru != nullptr )
        {
            if ( !_vruSoftwareVersionFetched )
            {
                _vruSoftwareVersionFetched = _pvru->UpdateSoftwareVersion();
            }

            if ( _vruSoftwareVersionFetched )
            {
                _vruSoftwareVersionMinor = _pvru->SoftwareVersion().Minor;
            }
        }

        return _vruSoftwareVersionMinor;
    }

    uint8_t ExternalInterfacesManager::VRUSoftwareVersionRevision()
    {
        if ( _pvru != nullptr )
        {
            if ( !_vruSoftwareVersionFetched )
            {
                _vruSoftwareVersionFetched = _pvru->UpdateSoftwareVersion();
            }

            if ( _vruSoftwareVersionFetched )
            {
                _vruSoftwareVersionRevision = _pvru->SoftwareVersion().Revision;
            }
        }

        return _vruSoftwareVersionRevision;
    }

    uint32_t ExternalInterfacesManager::VRUSoftwareVersionBuildNumber()
    {
        if ( _pvru != nullptr )
        {
            if ( !_vruSoftwareVersionFetched )
            {
                _vruSoftwareVersionFetched = _pvru->UpdateSoftwareVersion();
            }

            if ( _vruSoftwareVersionFetched )
            {
                _vruSoftwareVersionBuildNumber = _pvru->SoftwareVersion().BuildNumber;
            }
        }

        return _vruSoftwareVersionBuildNumber;
    }

    uint32_t ExternalInterfacesManager::VRUSoftwareVersionSvnRevision()
    {
        if ( _pvru != nullptr )
        {
            if ( !_vruSoftwareVersionFetched )
            {
                _vruSoftwareVersionFetched = _pvru->UpdateSoftwareVersion();
            }

            if ( _vruSoftwareVersionFetched )
            {
                _vruSoftwareVersionSvnRevision = _pvru->SoftwareVersion().SvnRevision;
            }
        }

        return _vruSoftwareVersionSvnRevision;
    }
}
