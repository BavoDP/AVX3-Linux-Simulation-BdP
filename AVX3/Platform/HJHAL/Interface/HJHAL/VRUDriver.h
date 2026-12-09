/// Base class definition for a Vertical Reference Unit (VRU) Driver.
/// A Vertical Reference Unit outputs 3D orientation data with respect to a gravity
/// referenced frame: drift-free roll and pitch, and unreferenced yaw.
/// An VRU uses its own IMU with extra processing to give more useful information.
///

#pragma once

// Includes
#include "HJHAL/IMUDriver.h"

// Defines

// Types

namespace HamJet {
namespace Drivers
{
    /// Generic VRU driver interface. The actual implementation is made
    /// available elsewhere.
    ///
    class VRUDriver : public IMUDriver
    {
    public:

        VRUDriver() : _softwareVersion()
        {

        }

        struct VRUSoftwareVersion
        {
            VRUSoftwareVersion() :
                Major( UINT8_MAX ),
                Minor( UINT8_MAX ),
                Revision( UINT8_MAX ),
                BuildNumber( UINT32_MAX ),
                SvnRevision( UINT32_MAX )
            {
            }

            VRUSoftwareVersion( uint8_t major,
                                uint8_t minor,
                                uint8_t revision,
                                uint32_t buildNumber,
                                uint32_t svnRevision ) :
                                Major( major ),
                                Minor( minor ),
                                Revision( revision ),
                                BuildNumber( buildNumber ),
                                SvnRevision( svnRevision )
            {
            }

            uint8_t Major;
            uint8_t Minor;
            uint8_t Revision;
            uint32_t BuildNumber;
            uint32_t SvnRevision;
        };

        /// Update the VRUs software version with relevant version information
        /// Not all fields need be set
        ///
        virtual bool UpdateSoftwareVersion() = 0;

        /// Fetch the current software version
        /// Should be UpdateSoftwareVersion'd before expecting this to be useful
        ///
        VRUDriver::VRUSoftwareVersion& SoftwareVersion() { return _softwareVersion; }

        /// Send a request to the IMU to report the latest angular displacement data.
        ///
        virtual void UpdateAngularDisplacement() = 0;

        /// Get the angular displacement (Roll, Pitch, Yaw) measured by the VRU, using the North East Down (NED) convention.
        /// +Roll to Starboard, +Pitch to Bow Down. VRU devices do not provide a referenced Yaw reading, so the absolute
        /// value of the Yaw angular displacement is meaningless, and only differences between subsequent readings are of
        /// relevance (though depending on the VRU device there will be some drift in the Yaw reading).
        /// Units are radians.
        ///
        /// Returns true if the angular displacement was set correctly, false otherwise.
        /// If it returns false, the displacement will not be modified.
        ///
        /// PENDING: Check sign conventions we want to use
        ///
        virtual bool ReadAngularDisplacement( EulerAngles& displacement ) = 0;

        /// PENDING: Quaternion readings of the Angular Displacement could also be added

    protected:

        VRUDriver::VRUSoftwareVersion _softwareVersion;
    };

}
}
// namespace HamJet::Drivers
