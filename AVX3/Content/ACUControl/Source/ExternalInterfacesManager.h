/// ACUControl-specific External Interface Management.
/// Controls power supplies and comms interfaces for external equipment such as GPS.
///

#pragma once

// Includes
#include "HJHAL/HAL.h"
#include "HamRTime/Collections/StaticMap.h"
#include "HamRTime/Timing/ExpiryTimer.h"
#include "HJTypes/Types.h"


namespace AVX3
{
    // Types

    /// ACUControl-specific External Interface Management.
    /// Controls power supplies and comms interfaces for external equipment such as GPS.
    class ExternalInterfacesManager
    {
    public:
        /// Initialise the Hardware on this node
        ///
        static void Init();

        /// Re-initialisation when new Parameters are loaded.
        ///
        /// @attribute Handler(NewParametersLoaded, Function)
        ///
        static void HandleNewParametersLoaded();

        /// Update when measurements are updated.
        ///
        /// @attribute Handler(MeasurementsUpdated, Function)
        ///
        static void HandleMeasurementsUpdated();

        static bool Power48VCIsOn();
        static bool PowerSerial12VIsOn();
        static bool PowerCAN12VIsOn();
        static HamJet::Types::HJTypes::Discrete GPSIsAllowed();

        static HamJet::Drivers::GPSDriver* GPSDriver();
        static HamJet::Drivers::VRUDriver* VRUDriver();

        // These methods should not return nullptr as they return a default object if the driver is unavailable
        static HamJet::Drivers::GPSDriverDiagnostics* GPSDiagnostics();
        static HamJet::Drivers::IMUDriverDiagnostics* IMUDiagnostics();

        // VRU Orientations
        static HamJet::Types::HJTypes::UnityScalarBipolarLong OrientationQw();
        static HamJet::Types::HJTypes::UnityScalarBipolarLong OrientationQx();
        static HamJet::Types::HJTypes::UnityScalarBipolarLong OrientationQy();
        static HamJet::Types::HJTypes::UnityScalarBipolarLong OrientationQz();

        // VRU Version
        static uint8_t VRUSoftwareVersionMajor();
        static uint8_t VRUSoftwareVersionMinor();
        static uint8_t VRUSoftwareVersionRevision();
        static uint32_t VRUSoftwareVersionBuildNumber();
        static uint32_t VRUSoftwareVersionSvnRevision();


    private:

        /// A structure of all of the Hardware-configuration options APART from the VRU
        /// This may not be the best solution long-term, but it works well when almost
        /// everything is dependent on the GPS Type (which comes from Parameters).
        /// As the configuration gets more complex, this may be better done with a big passel
        /// of 'if' statements... this has already started to happen with the VRU port configuration!
        enum class SerialCommsMode : uint8_t
        {
            RS232,
            RS422
        };

        struct Configuration
        {
            // Is the 48VC Supply On? This supplies the 12VS and the 12VN.
            bool Power48VCIsOn;
            // Is the 5VC Supply On?
            bool Power5VCIsOn;
            // Is the 12VS Supply On?
            bool PowerSerial12VIsOn;
            // Is the 12VN Supply On?
            bool PowerCAN12VIsOn;
            // Is the Serial Comms to the GPS On?
            bool SerialCommsIsOn;
            uint32_t GPSSerialBaudRate;
            HamJet::Drivers::HWMap::USARTPort GPSSerialPort;
            HamJet::Drivers::HWMap::GPSPort GPSPort;
            SerialCommsMode SerialMode;
        };
        using ConfigurationMap = HamJet::RTE::Collections::StaticMap<HamJet::Types::HJTypes::GPSType, Configuration>;

        /// Private constructor as this is a static class
        ExternalInterfacesManager() = delete;

        /// Triggers when the External GPS Port or VRU Port has been updated.
        ///
        /// @attribute Trigger(ExternalKinematicsInterfaceChanged, Function)
        ///
        static void ExternalKinematicsInterfaceChanged( HamJet::Drivers::GPSDriver* pgpsDriver, HamJet::Drivers::VRUDriver* pvruDriver );

        static void InitPowerSupplies( const Configuration& config );

        static void InitSerialComms( const Configuration& config );

        static void SelectAndInitVRU();

        static void SelectAndInitGPS( const Configuration& config );

        static const ConfigurationMap _ConfigurationMapping[];

        static HamJet::Drivers::GPSDriver* _pgps;
        static HamJet::Drivers::VRUDriver* _pvru;
        static uint8_t _vruSoftwareVersionMajor;
        static uint8_t _vruSoftwareVersionMinor;
        static uint8_t _vruSoftwareVersionRevision;
        static uint32_t _vruSoftwareVersionBuildNumber;
        static uint32_t _vruSoftwareVersionSvnRevision;
        static bool _vruSoftwareVersionFetched;

        static HamJet::RTE::Math::Quaternion _overallOrientation;

        // Expiry timer to receive the Software Version from the GPS
        static HamJet::RTE::Timing::ExpiryTimer _gpsSoftwareVersionExpiry;
        static const uint32_t _GPSSofwareVersionTimeout = 60 * 1000;
    };

}
