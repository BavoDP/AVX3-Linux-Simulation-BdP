/// The Registration Data that can be stored and confirmed.
/// Contains the Registration Code and the Package Version.
/// Confirmed by a Registration Confirmation Code.
///

#pragma once

#include <stdint.h>
#include "HJTypes/Types.h"

namespace HamJet {
namespace Repositories {
namespace System {
namespace AVX3Node
{
    // PENDING: As AVX3NodeDataStore can't depend on HJIdentity, we need to be able to inject the Package Version.
    // But because there's no unified Package Version data structure definition we can depend on, we also need to
    // redefine it here. See http://hamctl/trac/ticket/6723
    struct PackageVersion
    {
    public:
        /// Required default constructor as this will be a member of a static class
        /// so it needs to have some value before Init is called.
        ///
        PackageVersion() :
            Set( 0 ),
            Build( 0 ),
            Patch( HamJet::Types::HJTypes::PatchNumber::NotFitted ),
            Stage( HamJet::Types::HJTypes::VersionStage::InDevelopment )
        {}

        /// Full assignment constructor for the user to construct from Identity data.
        ///
        PackageVersion( uint16_t set, uint32_t build,
                        HamJet::Types::HJTypes::PatchNumber patch,
                        HamJet::Types::HJTypes::VersionStage stage ) :
            Set( set ),
            Build( build ),
            Patch( patch ),
            Stage( stage )
        {}

        uint16_t Set;
        // Note that Build is just included for eventual compatibility with a unified Package Version Data Structure
        // It is ignored for detecting Registration changes, and for generating the Registration Code.
        uint32_t Build;
        HamJet::Types::HJTypes::PatchNumber Patch;
        // The Stage is also ignored for detecting Registration changes, and for generating the Registration Code.
        HamJet::Types::HJTypes::VersionStage Stage;
    };

    // IMPORTANT: This structure is saved in non-volatile memory.
    //            Modifications to this can break backward compatibility!

    class RegistrationData
    {
    public:
        /// Default constructor for when it hasn't been read yet
        ///
        RegistrationData();

        /// Constructor for when saving from a PGN.
        /// Note that the Package Version is not sent in the PGN,
        /// it is set on confirmation.
        ///
        RegistrationData( HamJet::Types::HJTypes::Key32 unitGUIDDigest, PackageVersion packageVersion );

        /// Check whether the given Registration Code confirms this Registration Data, at the given package version.
        ///
        bool Confirm( HamJet::Types::HJTypes::FiveDigitPIN registrationCode ) const;

        /// Update the Package Version. Required when loading the Current Registration back from file,
        /// as the Package Version may have changed between power cycles.
        ///
        void Update( PackageVersion packageVersion );

        /// Get the current Unit GUID Digest.
        ///
        HamJet::Types::HJTypes::Key32 UnitGUIDDigest() { return _unitGUIDDigest; }

        /// Compare two sets of Registration Data for equality
        /// Note: Does not check the Build number or Stage as these do not invalidate Registration!
        ///
        bool operator==( const RegistrationData& other ) const
        {
            return ( ( this->_unitGUIDDigest == other._unitGUIDDigest ) &&
                     ( this->_packageVersion.Set == other._packageVersion.Set ) &&
                     // Ignore Build
                     ( this->_packageVersion.Patch == other._packageVersion.Patch ) );
                     // Ignore Stage
        }

        /// Compare two sets of Registration Data for inequality
        ///
        bool operator!=( const RegistrationData& other ) const
        {
            return !( *this == other );
        }

    private:
        HamJet::Types::HJTypes::Key32 _unitGUIDDigest;
        PackageVersion _packageVersion;
    };

}
}
}
}