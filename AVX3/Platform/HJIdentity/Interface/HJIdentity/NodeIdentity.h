/// Node Identity.
/// EVERY Node in the system that communicates is expected to have one of these.
///

#pragma once

// Includes
#include <stdint.h>

#include "HJIdentity/Version.h"
#include "HJIdentity/PackageRecord.h"
#include "HJIdentity/CodeBlockHeader.h"
#include "HJIdentity/EnvironmentIdentityTable.h"

#include "HJTypes/Types.h"

// Defines

// Types

namespace HamJet {
namespace Characteristics {
namespace Identity
{
    /// Node Identity support.
    ///
    class NodeIdentity
    {
    public:
        /// Initialise this Node's Identity.
        ///
        /// @param defaultGUID              GUID to default to if the EnvironmentIdentitytable is invalid
        ///                                 Note that if the default GUID is returned the MSB will be set to
        ///                                 indicate that it has been defaulted
        /// @param defaultUnitType          The Unit Type to report.
        ///                                 Only used in the Win32 implementation as it doesn't have a real table.
        /// @param defaultProductionAppType The Production App Type to report.
        ///                                 Only used in the Win32 implementation as it doesn't have a real table.
        ///
        static void Init( HamJet::Types::HJTypes::GUID28 defaultGUID,
                          HamJet::Types::HJTypes::UnitType defaultUnitType = HamJet::Types::HJTypes::UnitType::Unknown,
                          HamJet::Types::HJTypes::AppType defaultProductionAppType = HamJet::Types::HJTypes::AppType::Unknown );

        /// Unique ID of this node.
        /// This identifies the node in the boot protocol. It is included here to
        /// provide a mapping between boot protocol identifier and normal protocol
        /// identifier.
        ///
        static HamJet::Types::HJTypes::GUID32 NodeGUID();

        /// Unique ID of this unit.
        ///
        static HamJet::Types::HJTypes::GUID28 UnitGUID();

        /// Number of this Node within the Unit.
        /// Takes its Node Number from the Device ID. Convention is that '0' = 'A',
        /// '1' = 'B', and so on.
        /// NOTE that this is a unique implementation per Target.
        ///
        static HamJet::Types::HJTypes::NodeNumber NodeNumber();

        /// Application Version information
        ///
        static const HamJet::Characteristics::Identity::Version& ApplicationVersion()
        {
            return _appVersion;
        }

        /// Bootloader Version information
        ///
        static const HamJet::Characteristics::Identity::Version& BootloaderVersion()
        {
            return _bootVersion;
        }

        /// Package Version information
        ///
        static const HamJet::Characteristics::Identity::PackageVersion& PackageVersion()
        {
            return _packageVersion;
        }

        /// Application Type information
        ///
        static HamJet::Types::HJTypes::AppType AppType();

        /// Product Family information
        ///
        static HamJet::Types::HJTypes::ProductFamily ProductFamily();

        /// Unit Maturity information
        ///
        static HamJet::Types::HJTypes::UnitMaturity UnitMaturity();

        /// Unit Type information
        ///
        static HamJet::Types::HJTypes::UnitType UnitType();

        /// Expected Production App Type information
        ///
        static HamJet::Types::HJTypes::AppType ProductionAppType();

        /// Expected Production App Type information
        ///
        static HamJet::Types::HJTypes::EnvironmentDescriptor LoadedAppEnvironment();

        /// Unit Part Number
        ///
        static const uint8_t* UnitPartNumber();

        /// Unit Serial Number
        ///
        static const uint8_t* UnitSerialNumber();

        /// Unit Revision
        ///
        static const uint8_t* UnitRevision();

        /// Sub-Assembly Part Number
        ///
        static const uint8_t* SubAssemblyPartNumber();

        /// Sub-Assembly Serial Number
        ///
        static const uint8_t* SubAssemblySerialNumber();

        /// Sub-Assembly Revision
        ///
        static const uint8_t* SubAssemblyRevision();

        /// Functions to expose the validity of various memory structures
        ///
        static bool EnvironmentIdentityTableIsValid()
        {
            return _environmentIdentityTableIsValid;
        }

        static bool BootHeaderIsValid()
        {
            return _bootHeaderIsValid;
        }

        static bool AppHeaderIsValid()
        {
            return _appHeaderIsValid;
        }

        static bool PackageRecordIsValid()
        {
            return _packageRecordIsValid;
        }

    private:
        static const bool _Trace = true;

        // Private constructor as this is a static class
        NodeIdentity() = delete;
        ~NodeIdentity() = default;

        // Local storage of Validity - saves having to calculate CRCs over and over and over again.
        // This is especially important with the App Header...
        static bool _environmentIdentityTableIsValid;
        static bool _appHeaderIsValid;
        static bool _bootHeaderIsValid;
        static bool _packageRecordIsValid;

        // Local storage of Version objects.
        // Stored locally as we need to translate from the structures and pass back a reference...
        static HamJet::Characteristics::Identity::Version _appVersion;
        static HamJet::Characteristics::Identity::Version _bootVersion;
        static HamJet::Characteristics::Identity::PackageVersion _packageVersion;

        // Pointers to memory structures.
        static HamJet::Characteristics::Identity::EnvironmentIdentityTable const* _penvironmentIdentityTable;
        static HamJet::Characteristics::Identity::CodeBlockHeader const* _pappHeader;
        static HamJet::Characteristics::Identity::VersionExtendedData const* _pappVersionExtendedData;
        static HamJet::Characteristics::Identity::CodeBlockHeader const* _pbootHeader;
        static HamJet::Characteristics::Identity::VersionExtendedData const* _pbootVersionExtendedData;
        static HamJet::Characteristics::Identity::PackageRecord const* _ppackageRecord;


        /// GUID to default to if the EnvironmentIdentitytable is invalid.
        /// Note that if the default GUID is returned the MSB will be set to
        /// indicate that it has been defaulted
        static HamJet::Types::HJTypes::GUID28 _defaultGUID;


        /// Determine node's "Unit Node Number" - either from the hardware
        /// (e.g. "BNOTA" pin) or hard-coded.
        /// Only used by hardware platforms as Win32 determines Node Number
        /// from the command line.
        /// Implement on a per-product basis in Custom.cpp.
        static HamJet::Types::HJTypes::NodeNumber ReadNodeNumber();


        /// Check that an Environment Identity Table is valid.
        /// Checks that the header and it's data is not too big, not too small,
        /// and the format is the expected generation.
        ///
        static bool IsValid(const HamJet::Characteristics::Identity::EnvironmentIdentityTable* ptable);

        /// Check that a CodeBlockHeader is valid.
        /// Checks that the header and it's data is not too big, not too small,
        /// and the format is the expected generation.
        ///
        static bool IsValid(const HamJet::Characteristics::Identity::CodeBlockHeader* pheader);

        /// Check that a VersionExtensionData is valid.
        /// Checks that data is mirrored.
        ///
        static bool IsValid(const HamJet::Characteristics::Identity::VersionExtendedData* pstructure);

        /// Check that a PackageRecord is valid.
        /// Checks that the header and it's data is not too big, not too small,
        /// that the format isn't a newer generation, and that the stored
        /// Application CRC matches the CRC stored in the App Header.
        ///
        static bool IsValid(const HamJet::Characteristics::Identity::PackageRecord* precord);


        /// Check the Length of the BuildIdentity.
        /// NOTE that this is a unique implementation per Target.
        ///
        static bool IsLengthValid( const HamJet::Characteristics::Identity::EnvironmentIdentityTable* ptable );

        /// Check the CRC of the BuildIdentity.
        /// NOTE that this is a unique implementation per Target.
        ///
        static bool IsCRCValid( const HamJet::Characteristics::Identity::EnvironmentIdentityTable* ptable );

        /// Check the Length of the BuildIdentity.
        /// NOTE that this is a unique implementation per Target.
        ///
        static bool IsLengthValid( const HamJet::Characteristics::Identity::CodeBlockHeader* pheader );

        /// Check the CRC of a CodeBlockHeader.
        /// NOTE that this is a unique implementation per Target.
        ///
        static bool IsCRCValid( const HamJet::Characteristics::Identity::CodeBlockHeader* pheader );

        /// Check the Length of the BuildIdentity.
        /// NOTE that this is a unique implementation per Target.
        ///
        static bool IsLengthValid( const HamJet::Characteristics::Identity::PackageRecord* precord );

        /// Check the CRC of a PackageRecord.
        /// NOTE that this is a unique implementation per Target.
        ///
        static bool IsCRCValid( const HamJet::Characteristics::Identity::PackageRecord* precord );

        /// Target-specific Initialisation.
        /// Unique implementation per Target.
        /// The default unit and production app types are only used in the Win32 implementation.
        /// Unfortunately this needs to propogate all the way up to the app to keep this generic
        /// to the application family.
        ///
        static void TargetInit( HamJet::Types::HJTypes::UnitType defaultUnitType,
                                HamJet::Types::HJTypes::AppType defaultProductionAppType );

    };

}
}
}
// namespace HamJet::Characteristics::Identity


// Global data

// Macros

// Functions
