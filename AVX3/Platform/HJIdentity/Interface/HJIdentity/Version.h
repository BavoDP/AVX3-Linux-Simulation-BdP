/// CWF Hamilton style Version related types.
/// See:
/// "\\hamctl\Information Libraries\Activities Library\Asset Activities\Control Systems\AVX3\Development\Design\2015-01 Source Code Organisation\Deliverables\Software Versioning.pdf"
///
/// PENDING:(WLF:) TODO!!! FIXME!!!
/// NOTE that for now we have a hand-written Python version of this code in:
///     Software/Scripts/HamJet/Utils/HJVersion.py
/// This is used by: ApplicationCRCer; HJProgrammer; ImageBuilder.
/// These need to be kept in sync BY HAND at the moment. Just until we can SWIG it...
///

#pragma once

// Includes
#include <stdint.h>
#include "HJTypes/Types.h"


// Defines

// Types

namespace HamJet {
namespace Characteristics {
namespace Identity
{
    /// A CWF Hamilton style generic Version. Used for representing anything
    /// abstract such as software and protocols.
    ///
    /// The format for a generic version is:
    ///     'Major.Minor.Build.Patch[-Stage]'
    /// Examples: 1.0.0.0-DEV or 1.300.12345678.42-RC or 1.0.1234.0
    /// Notes:
    ///     - 'Build' is always '0' for items built on a Development machine.
    ///         Only the Build Server supplies meaningful Build numbers.
    ///     - '-Stage' is omitted for "Release"
    ///
    struct Version
    {
        /// The Major version number.
        /// Identifies backward compatibility.
        uint8_t Major;

        /// The Minor version number.
        /// Identifies feature, target and toolchain sets.
        /// Note that this is 16-bit to accommodate NMEA2000-style '1.300' version.
        uint16_t Minor;

        /// The Build number from the Build Server.
        /// Unique number per build. Has traceability back to source code revision
        /// and build environment.
        uint32_t Build;

        /// The Patch level number.
        /// Identifies minor bug-fixes.
        uint8_t Patch;

        /// The 'Stage' of the component (In Development, Release Candidate, etc).
        /// Identifies the maturity and stability of the component.
        HamJet::Types::HJTypes::VersionStage Stage;


        /// Marks this as being the first release in a series.
        static const uint8_t NoPatch = 0;

        static const uint8_t MaxMajor = UINT8_MAX;
        static const uint16_t MaxMinor = UINT16_MAX;
        // Max Build is limited by what we can reliably parse in 'TryParse'
        // A billion builds should be enough for anybody...
        static const uint32_t MaxBuild = 999999999;
        static const uint8_t MaxPatch = UINT8_MAX;

        /// Returns true if this is an Experimental version (not to be released
        /// to external customers).
        bool IsExperimental() const { return (Stage != HamJet::Types::HJTypes::VersionStage::Release); }

        /// Returns true if this is a Development version (highly unstable).
        bool IsDevelopmental() const { return (Stage == HamJet::Types::HJTypes::VersionStage::InDevelopment); }

        /// Return the string representation of this Version assembled into the
        /// provided buffer.
        ///
        char* ToString(char* pinto) const;


        /// Return the string representation of a set of Version fields assembled
        /// into the provided buffer.
        ///
        static char* FieldsToString(char* pinto, uint8_t major, uint16_t minor, uint32_t build,
                                        uint8_t patch, HamJet::Types::HJTypes::VersionStage stage);

        /// Tries to convert the string representation to its Version equivalent.
        /// A return value indicates whether the conversion succeeded or failed.
        /// String is expected to be NULL-terminated.
        ///
        /// The name and prototype form come from C#.
        ///
        /// @return     true on success (string is a valid version)
        ///
        static bool TryParse(const char* string, Version& version);


        /// A string representing the maximum value that can be printed.
        static const char MaxString[];
        /// The maximum buffer length required by ToString().
        static const uint32_t MaxStringLength = 30;
    };


    /// A CWF Hamilton style Package Version. Used for representing collections of
    /// software as a released 'package'.
    ///
    /// The format for a package version is:
    ///     'Set.Build[.Patch][-Stage]'
    /// Examples: 1.0-DEV or 300.12345678-RC or 1.1234 or 1.234.56-BETA
    /// Notes:
    ///     - 'Build' is always '0' for items built on a Development machine.
    ///         Only the Build Server supplies meaningful Build numbers.
    ///     - '-Stage' is omitted for "Release"
    ///     - 'Patch' has been a later addition. Not all Packages have a Patch level.
    ///
    struct PackageVersion
    {
        /// The Set version number.
        /// Identifies the versioned set of components contained in the package.
        uint16_t Set;

        /// The Build number from the Build Server.
        /// Unique number per build. Has traceability back to source code revision
        /// and build environment.
        uint32_t Build;

        /// The Patch level number.
        /// Identifies minor bug-fixes.
        uint8_t Patch;

        /// The 'Stage' of the package (In Development, Release Candidate, etc).
        /// Identifies "lowest" components stage.
        HamJet::Types::HJTypes::VersionStage Stage;


        /// Marks this as being the first release in a series.
        static const uint8_t NoPatch = 0;
        /// Marks this as being a Package made before Packages had Patches. This could be regarded as a 'Patch 0'
        static const uint8_t PatchNotFitted = UINT8_MAX;

        static const uint16_t MaxSet = UINT16_MAX;
        // Max Build is limited by what we can reliably parse in 'TryParse'
        // A billion builds should be enough for anybody...
        static const uint32_t MaxBuild = 999999999;
        static const uint8_t MaxPatch = UINT8_MAX - 1;

        /// Returns true if this is an Experimental version (not to be released
        /// to external customers).
        bool IsExperimental() const { return (Stage != HamJet::Types::HJTypes::VersionStage::Release); }

        /// Returns true if this is a Development version (highly unstable).
        bool IsDevelopmental() const { return (Stage == HamJet::Types::HJTypes::VersionStage::InDevelopment); }

        /// Return the string representation of this Version assembled into the
        /// provided buffer.
        ///
        char* ToString(char* pinto) const;

        /// Compute the hash of this PackageVersion
        ///
        uint32_t Hash() const;


        /// Return the string representation of a set of Package Version fields
        /// assembled into the provided buffer.
        ///
        static char* FieldsToString( char* pinto, uint16_t set, uint32_t build, uint8_t patch, HamJet::Types::HJTypes::VersionStage stage );

        /// Tries to convert the string representation to its Package Version
        /// equivalent. A return value indicates whether the conversion succeeded
        /// or failed.
        /// String is expected to be NULL-terminated.
        ///
        /// The name and prototype form come from C#.
        ///
        /// @return     true on success (string is a valid version)
        ///
        static bool TryParse(const char* string, PackageVersion& version);


        /// A string representing the maximum value that can be printed.
        static const char MaxString[];
        /// The maximum buffer length required by ToString().
        static const uint32_t MaxStringLength = 25;
    };

}
}
}
// namespace HamJet::Characteristics::Identity


// Global data

// Macros

// Functions
