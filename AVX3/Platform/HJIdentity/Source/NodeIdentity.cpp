/// Node Identity.
/// EVERY Node in the system that communicates is expected to have one of these.
///

// Includes
#include "HJIdentity/NodeIdentity.h"
#include "HJTypes/Convert.h"
#include "HamRTime/Diagnostics/Trace.h"

using namespace HamJet::Characteristics::Identity;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;

using namespace HamJet::RTE::Diagnostics;


// Class Implementation

Version NodeIdentity::_appVersion = { 0, 0, 0, 0, VersionStage::InDevelopment };
Version NodeIdentity::_bootVersion = { 0, 0, 0, 0, VersionStage::InDevelopment };
PackageVersion NodeIdentity::_packageVersion = { 0, 0, 0, VersionStage::InDevelopment };

bool NodeIdentity::_environmentIdentityTableIsValid = false;
bool NodeIdentity::_appHeaderIsValid = false;
bool NodeIdentity::_bootHeaderIsValid = false;
bool NodeIdentity::_packageRecordIsValid = false;

EnvironmentIdentityTable const* NodeIdentity::_penvironmentIdentityTable = nullptr;
CodeBlockHeader const* NodeIdentity::_pappHeader = nullptr;
VersionExtendedData const* NodeIdentity::_pappVersionExtendedData = nullptr;
CodeBlockHeader const* NodeIdentity::_pbootHeader = nullptr;
VersionExtendedData const* NodeIdentity::_pbootVersionExtendedData = nullptr;
PackageRecord const* NodeIdentity::_ppackageRecord = nullptr;

GUID28 NodeIdentity::_defaultGUID( GUID28::None );

void NodeIdentity::Init( GUID28 defaultGUID,
                         HJTypes::UnitType defaultUnitType, /*=UnitType::Unknown*/
                         HJTypes::AppType defaultProductionAppType /*=AppType::Unknown*/ )
{
    //Trace::WriteLine("%s: %s", "NodeIdentity.cpp - Init - defaultGuid", defaultGUID.ToString);
    _defaultGUID = defaultGUID;

    // Do target specific initialisation
    TargetInit( defaultUnitType, defaultProductionAppType );

    // Check the Environment Identity Table and set-up any related locally-stored fields...
    _environmentIdentityTableIsValid = IsValid( _penvironmentIdentityTable );
    if ( !_environmentIdentityTableIsValid )
    {
        // Set the pointer to 'nullptr' to speed up future checks...
        _penvironmentIdentityTable = nullptr;
    }

    // Check the Application Header and set-up any related locally-stored fields...
    _appHeaderIsValid = IsValid( _pappHeader );
    if ( _appHeaderIsValid )
    {
        if ( IsValid( _pappVersionExtendedData ) )
        {
            //Trace::WriteLine("%s", "NodeIdentity.cpp - Init - VersionExtendedData is valid");
            _appVersion = {
                            _pappHeader->Version.Major, _pappHeader->Version.Minor, _pappVersionExtendedData->VersionBuild,
                            _pappHeader->Version.Patch, (VersionStage)_pappVersionExtendedData->VersionStage
                          };
        }
        else
        {
            //Trace::WriteLine("%s", "NodeIdentity.cpp - Init - VersionExtendedData is not valid");
            _appVersion = {
                            _pappHeader->Version.Major, _pappHeader->Version.Minor, _appVersion.Build,
                            _pappHeader->Version.Patch, _appVersion.Stage
                          };
        }
    }
    else
    {
        // Keep default values for locally stored fields and set the pointer to 'nullptr' to speed up future checks...
        _pappHeader = nullptr;
    }

    // Check the Bootloader Header and set-up any related locally-stored fields...
    _bootHeaderIsValid = IsValid( _pbootHeader );
    if ( _bootHeaderIsValid )
    {
        if ( IsValid( _pbootVersionExtendedData ) )
        {
            _bootVersion = {
                            _pbootHeader->Version.Major, _pbootHeader->Version.Minor, _pbootVersionExtendedData->VersionBuild,
                            _pbootHeader->Version.Patch, (VersionStage)_pbootVersionExtendedData->VersionStage
                           };
        }
        else
        {
            _bootVersion = {
                            _pbootHeader->Version.Major, _pbootHeader->Version.Minor, _bootVersion.Build,
                            _pbootHeader->Version.Patch, _bootVersion.Stage
                           };
        }
    }
    else
    {
        // Keep default values for locally stored fields and set the pointer to 'nullptr' to speed up future checks...
        _pbootHeader = nullptr;
    }

    // Check the Package Record and set-up any related locally-stored fields...
    _packageRecordIsValid = IsValid( _ppackageRecord );
    if ( _packageRecordIsValid )
    {
        _packageVersion = {
                            _ppackageRecord->Version.Set, _ppackageRecord->Version.Build,
                            _ppackageRecord->Version.Patch, (VersionStage)_ppackageRecord->Version.Stage
                          };
    }
    else
    {
        // NOTE that we ALWAYS default the Package Version Set + Patch to what's in the Record. This is so that un-packaged Nightly Builds can
        // still report a sensible Package Record for Binding purposes.
        // If the Package Record hasn't been set by ImageBuilder, it will still be 'Invalid' and all the proper Faults will still be raised.
        // This is just so that Field Support can know what Node Records to use for a Nightly Build off a branch.

        // Default the Package Version 'Set' if there is a valid one in the Record.
        // If the Record looks like un-programmed Flash, then we stay at the creation default of '0'.
        if ( _ppackageRecord->Version.Set != 0xFFFF )
        {
            _packageVersion.Set = _ppackageRecord->Version.Set;
        }
        // Always default the Package Version 'Patch' to what's in the Record.
        // If this is un-programmed Flash, then this will be 'Not Fitted'.
        _packageVersion.Patch = _ppackageRecord->Version.Patch;

        // Keep default values for locally-stored 'Build' and 'Stage' fields and set the pointer to 'nullptr' to speed up future checks...
        _ppackageRecord = nullptr;
    }

    if ( _Trace )
    {
        char buffer[Version::MaxStringLength];
        Trace::WriteLine( "%s:", __FUNCTION__ );
        Trace::WriteLine( " - %s: Unit Type = %u; Production App Type = %u (Actual = %u)", ToString( ProductFamily() ),
                            static_cast<uint16_t>(UnitType()), static_cast<uint16_t>(ProductionAppType()), static_cast<uint16_t>(AppType()) );
        Trace::WriteLine( " - App Version = %s", _appVersion.ToString( buffer ) );
        Trace::WriteLine( " - Package Version = %s", _packageVersion.ToString( buffer ) );
    }
}

/// Unique ID of this node.
/// This identifies the node in the boot protocol. It is included here to
/// provide a mapping between boot protocol identifier and normal protocol
/// identifier.
///

GUID32 HamJet::Characteristics::Identity::NodeIdentity::NodeGUID()
{
    return Convert::ToNodeGUID( UnitGUID(), NodeNumber() );
}

GUID28 NodeIdentity::UnitGUID()
{
    // BEWARE - this looks a little weird and may look like a typo - but it is intentional.
    // The intention is to only require ONE successful pass through IsValid() and to then cache
    // that successful result for subsequent calls.
    // So the use of a single '=' is by design - it is meant to be an assignment and not a comparison.
    if ( _environmentIdentityTableIsValid || (_environmentIdentityTableIsValid = IsValid( _penvironmentIdentityTable )) )
    {
        if ( _penvironmentIdentityTable->UnitGUID <= GUID28::Maximum )
        {
            return static_cast<GUID28>(_penvironmentIdentityTable->UnitGUID);
        }
        else
        {
            return HJTypes::GUID28::Invalid;
        }
    }
    // Return the default GUID, but with the MSB to indicate a defaulted GUID
    return static_cast<HJTypes::GUID28>((_defaultGUID & 0x0FFFFFFF) | 0x08000000);
}

AppType NodeIdentity::AppType()
{
    // BEWARE - this looks a little weird and may look like a typo - but it is intentional.
    // The intention is to only require ONE successful pass through IsValid() and to then cache
    // that successful result for subsequent calls.
    // So the use of a single '=' is by design - it is meant to be an assignment and not a comparison.
    if ( _appHeaderIsValid || (_appHeaderIsValid = IsValid( _pappHeader )) )
    {
        return static_cast<HJTypes::AppType>( _pappHeader->AppType );
    }
    return HJTypes::AppType::Unknown;
}

ProductFamily NodeIdentity::ProductFamily()
{
    // BEWARE - this looks a little weird and may look like a typo - but it is intentional.
    // The intention is to only require ONE successful pass through IsValid() and to then cache
    // that successful result for subsequent calls.
    // So the use of a single '=' is by design - it is meant to be an assignment and not a comparison.
    if ( _appHeaderIsValid || (_appHeaderIsValid = IsValid( _pappHeader )) )
    {
        //Trace::WriteLine("%s:", "NodeIdentity.cpp - AppHeader Is Valid");

        return static_cast<HJTypes::ProductFamily>( _pappHeader->ProductFamily );
    }
    //Trace::WriteLine("%s:", "NodeIdentity.cpp - AppHeader Is NOT Valid!");

    return HJTypes::ProductFamily::Unknown;
}

UnitMaturity NodeIdentity::UnitMaturity()
{
    // BEWARE - this looks a little weird and may look like a typo - but it is intentional.
    // The intention is to only require ONE successful pass through IsValid() and to then cache
    // that successful result for subsequent calls.
    // So the use of a single '=' is by design - it is meant to be an assignment and not a comparison.
    if ( _environmentIdentityTableIsValid || (_environmentIdentityTableIsValid = IsValid( _penvironmentIdentityTable )) )
    {
        return (HJTypes::UnitMaturity)_penvironmentIdentityTable->UnitMaturity;
    }
    return HJTypes::UnitMaturity::Unknown;
}

UnitType NodeIdentity::UnitType()
{
    // BEWARE - this looks a little weird and may look like a typo - but it is intentional.
    // The intention is to only require ONE successful pass through IsValid() and to then cache
    // that successful result for subsequent calls.
    // So the use of a single '=' is by design - it is meant to be an assignment and not a comparison.
    if ( _environmentIdentityTableIsValid || (_environmentIdentityTableIsValid = IsValid( _penvironmentIdentityTable )) )
    {
        return static_cast<HJTypes::UnitType>( _penvironmentIdentityTable->UnitType );
    }
    return HJTypes::UnitType::Unknown;
}

AppType NodeIdentity::ProductionAppType()
{
    // BEWARE - this looks a little weird and may look like a typo - but it is intentional.
    // The intention is to only require ONE successful pass through IsValid() and to then cache
    // that successful result for subsequent calls.
    // So the use of a single '=' is by design - it is meant to be an assignment and not a comparison.
    if ( _environmentIdentityTableIsValid || (_environmentIdentityTableIsValid = IsValid( _penvironmentIdentityTable )) )
    {
        return static_cast<HJTypes::AppType>( _penvironmentIdentityTable->ProductionAppType );
    }
    return HJTypes::AppType::Unknown;
}

EnvironmentDescriptor NodeIdentity::LoadedAppEnvironment()
{
    // BEWARE - this looks a little weird and may look like a typo - but it is intentional.
    // The intention is to only require ONE successful pass through IsValid() and to then cache
    // that successful result for subsequent calls.
    // So the use of a single '=' is by design - it is meant to be an assignment and not a comparison.
    if ( _environmentIdentityTableIsValid || (_environmentIdentityTableIsValid = IsValid( _penvironmentIdentityTable )) )
    {
        return static_cast<HJTypes::EnvironmentDescriptor>( _penvironmentIdentityTable->LoadedAppEnvironment );
    }
    return HJTypes::EnvironmentDescriptor::Invalid;
}

const uint8_t* NodeIdentity::UnitPartNumber()
{
    // BEWARE - this looks a little weird and may look like a typo - but it is intentional.
    // The intention is to only require ONE successful pass through IsValid() and to then cache
    // that successful result for subsequent calls.
    // So the use of a single '=' is by design - it is meant to be an assignment and not a comparison.
    if (_environmentIdentityTableIsValid || (_environmentIdentityTableIsValid = IsValid( _penvironmentIdentityTable )))
    {
        return _penvironmentIdentityTable->UnitPartNumber;
    }
    return nullptr;
}

const uint8_t* NodeIdentity::UnitSerialNumber()
{
    // BEWARE - this looks a little weird and may look like a typo - but it is intentional.
    // The intention is to only require ONE successful pass through IsValid() and to then cache
    // that successful result for subsequent calls.
    // So the use of a single '=' is by design - it is meant to be an assignment and not a comparison.
    if (_environmentIdentityTableIsValid || (_environmentIdentityTableIsValid = IsValid( _penvironmentIdentityTable )))
    {
        return _penvironmentIdentityTable->UnitSerialNumber;
    }
    return nullptr;
}

const uint8_t* NodeIdentity::UnitRevision()
{
    // BEWARE - this looks a little weird and may look like a typo - but it is intentional.
    // The intention is to only require ONE successful pass through IsValid() and to then cache
    // that successful result for subsequent calls.
    // So the use of a single '=' is by design - it is meant to be an assignment and not a comparison.
    if (_environmentIdentityTableIsValid || (_environmentIdentityTableIsValid = IsValid( _penvironmentIdentityTable )))
    {
        return _penvironmentIdentityTable->UnitRevision;
    }
    return nullptr;
}

const uint8_t* NodeIdentity::SubAssemblyPartNumber()
{
    // BEWARE - this looks a little weird and may look like a typo - but it is intentional.
    // The intention is to only require ONE successful pass through IsValid() and to then cache
    // that successful result for subsequent calls.
    // So the use of a single '=' is by design - it is meant to be an assignment and not a comparison.
    if (_environmentIdentityTableIsValid || (_environmentIdentityTableIsValid = IsValid( _penvironmentIdentityTable )))
    {
        return _penvironmentIdentityTable->SubAssemblyPartNumber;
    }
    return nullptr;
}

const uint8_t* NodeIdentity::SubAssemblySerialNumber()
{
    // BEWARE - this looks a little weird and may look like a typo - but it is intentional.
    // The intention is to only require ONE successful pass through IsValid() and to then cache
    // that successful result for subsequent calls.
    // So the use of a single '=' is by design - it is meant to be an assignment and not a comparison.
    if (_environmentIdentityTableIsValid || (_environmentIdentityTableIsValid = IsValid( _penvironmentIdentityTable )))
    {
        return _penvironmentIdentityTable->SubAssemblySerialNumber;
    }
    return nullptr;
}

const uint8_t* NodeIdentity::SubAssemblyRevision()
{
    // BEWARE - this looks a little weird and may look like a typo - but it is intentional.
    // The intention is to only require ONE successful pass through IsValid() and to then cache
    // that successful result for subsequent calls.
    // So the use of a single '=' is by design - it is meant to be an assignment and not a comparison.
    if (_environmentIdentityTableIsValid || (_environmentIdentityTableIsValid = IsValid( _penvironmentIdentityTable )))
    {
        return _penvironmentIdentityTable->SubAssemblyRevision;
    }
    return nullptr;
}

/// Check that an Environment Identity Table is valid.
///
bool NodeIdentity::IsValid(const EnvironmentIdentityTable* ptable)
{
    if (ptable == nullptr)
    {
        return false;
    }
    // This check is here because of build configuration in Unit Tests.
    // Unit Tests have -Werror=type-limits which causes an error if you
    // have a conditional that a value is less than of a static const
    // which has been set to 0;
    // i.e. if (precord->Format.Minor < BuildIdentity::FormatMinor)
    // Once BuildIdentity::FormatMinor is no longer 0, this is a reminder
    // that the format check needs to be updated.
    static_assert(EnvironmentIdentityTable::FormatMinor == 0, "BuildIdentity validation requires updating");

    if (ptable->Format.Major != EnvironmentIdentityTable::FormatMajor)
    {
        // Incompatible format - Either a major change (which breaks backward
        // compatiblity) or an older version of the expected major in which
        // we don't know which fields are not populated.
    }
    else if (!IsLengthValid(ptable))
    {
        // Improbable length
    }
    else if (!IsCRCValid(ptable))
    {
        // Invalid record
    }
    else
    {
        // All checks passed
        return true;
    }
    // At least one check failed
    return false;
}

/// Check that a CodeBlockHeader is valid.
///
bool NodeIdentity::IsValid(const CodeBlockHeader* pheader)
{
    if (pheader == nullptr)
    {
        Trace::WriteLine("%s:", "NodeIdentity.cpp - IsValid - pheader == nullptr");
        return false;
    }
    // This check is here because of build configuration in Unit Tests.
    // Unit Tests have -Werror=type-limits which causes an error if you
    // have a conditional that a value is less than of a static const
    // which has been set to 0;
    // i.e. if (pheader->Format.Minor < CodeBlockHeader::FormatMinor)
    // Once CodeBlockHeader::FormatMinor is no longer 0, this is a reminder
    // that the format check needs to be updated.
    static_assert(CodeBlockHeader::FormatMinor == 0, "CodeBlockHeader validation requires updating");

    if (pheader->Format.Major != CodeBlockHeader::FormatMajor)
    {
        // Incompatible format - Either a major change (which breaks backward
        // compatiblity) or an older version of the expected major in which
        // we don't know which fields are not populated.
    }
    else if (!IsLengthValid(pheader))
    {
        // Improbable length
    }
    else if (!IsCRCValid(pheader))
    {
        // Invalid header
    }
    else
    {
        // All checks passed
        return true;
    }
    // At least one check failed
    return false;
}

/// Check that a VersionExtendedData is valid.
///
bool NodeIdentity::IsValid(const VersionExtendedData* pstructure)
{
    if (pstructure == nullptr)
    {
        return false;
    }

    return ((pstructure->VersionBuild == ~(pstructure->VersionBuildMirror)) &&
            (pstructure->VersionStage == ~(pstructure->VersionStageMirror)));
}

/// Check that a PackageVersion is valid.
///
bool NodeIdentity::IsValid(const PackageRecord* precord)
{
    if (precord == nullptr)
    {
        return false;
    }
    // This check is here because of build configuration in Unit Tests.
    // Unit Tests have -Werror=type-limits which causes an error if you
    // have a conditional that a value is less than of a static const
    // which has been set to 0;
    // i.e. if (precord->Format.Minor < PackageRecord::FormatMinor)
    // Once PackageRecord::FormatMinor is no longer 0, this is a reminder
    // that the format check needs to be updated.
    static_assert(PackageRecord::FormatMinor == 0, "PackageRecord validation requires updating");

    if (precord->Format.Major != PackageRecord::FormatMajor)
    {
        // Incompatible format - Either a major change (which breaks backward
        // compatiblity) or an older version of the expected major in which
        // we don't know which fields are not populated.
    }
    else if (!IsLengthValid(precord))
    {
        // Improbable length
    }
    else if (!IsCRCValid(precord))
    {
        // Invalid record
    }
    else
    {
        // All checks passed
        return true;
    }
    // At least one check failed
    return false;
}
