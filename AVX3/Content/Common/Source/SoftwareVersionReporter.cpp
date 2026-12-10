/// Sends out the software version when requested.
///
/// Just a temporary implementation for support app testing!
///

// Includes
#include <stdint.h>

#include "HamRTime/Math/Math.h"
#include "SoftwareVersionReporter.h"
#include "AVX3Protocol/Protocol.h"
#include "HJIdentity/NodeIdentity.h"
// Required as Linux SDUDisplay NodeIdentity does not report Application Software version - it
// really reports the Distribution version. Once this is fixed this dependency will be removed and this
// file can be moved into the Common library rather than being included in each Node App individually.
#include "Generated/VersionNumber.h"


using namespace HamJet::RTE;
using namespace HamJet::Protocols;
using namespace HamJet::Types;
using namespace HamJet::Characteristics;
using namespace HamJet::Comms::Network;


// Class Implementation
namespace AVX3
{
    // PENDING: Remove this once AVX3Protocol::SoftwareVersion is deprecated and support tool uses HJProtocol::ApplicationVersion[Extended]
    bool SoftwareVersionReporter::HandleSoftwareVersionRequest( NetworkPortReference sourceNetwork,
                                                                ISO11783Protocol::Address sourceAddress,
                                                                ISO11783Protocol::AcknowledgementMessage& ack )
    {
        // Set up the Acknowledgement to be a NACK in case the 'send' fails:
        ack.ControlByte = ISO11783Types::AcknowledgementType::NACK;

        // PENDING - this should use the Linux implementation of NodeIdentity rather than this toolchain macro
        // which will require some interface changes.
        // Changes required are:-
        //  - Change LinuxNodeIdentity so that ApplicationVersion() returns actual application version from
        //      the AppHeader instead of the Distribution version (from 'version-sdu')
        //  - Add a DistibutionVersion() interface to NodeIdentity that returns the Distribution version for
        //      Linux (from 'version-sdu' - currently returned by ApplicationVersion())
        //  - RACTL-based projects return nothing for DistributionVersion() / Linux-based projects return
        //      nothing for BootloaderVersion()
        //
#if defined TOOLCHAIN_LINUX_GCC
        // Linux SDUDisplay does versions a little differently
        Identity::Version version = { VERSION_MAJOR, VERSION_MINOR, VERSION_BUILD, VERSION_PATCH, VERSION_STAGE };
#else
        // ALWAYS send what the NodeIdentity gives us - it will handle setting a reasonable default
        // if the AppHeader is invalid
        const Identity::Version& version = Identity::NodeIdentity::ApplicationVersion();
#endif
        // Encode into a response message
        AVX3Protocol::SoftwareVersion msg( version.Patch, version.Major, version.Minor,
                                           Math::Min( AVX3Protocol::SoftwareVersion::MaxBuild, version.Build ),
                                           version.Stage );

        if (NetworkService::Send( &msg, sourceNetwork, sourceAddress ))
        {
            // All good - don't send N/ACK
            return false;
        }
        else
        {
            // Failed to send - send NACK
            return true;
        }
    }

    // PENDING: Remove this once HJProtocol::ApplicationVersion is deprecated and support tool uses HJProtocol::ApplicationVersionExtended
    bool SoftwareVersionReporter::HandleApplicationVersionRequest( NetworkPortReference sourceNetwork,
                                                                   ISO11783Protocol::Address sourceAddress,
                                                                   ISO11783Protocol::AcknowledgementMessage& ack )
    {
        // Set up the Acknowledgement to be a NACK in case the 'send' fails:
        ack.ControlByte = ISO11783Types::AcknowledgementType::NACK;

// PENDING - this should use the Linux implementation of NodeIdentity rather than this toolchain macro
// which will require some interface changes.
// Changes required are:-
//  - Change LinuxNodeIdentity so that ApplicationVersion() returns actual application version from
//      the AppHeader instead of the Distribution version (from 'version-sdu')
//  - Add a DistibutionVersion() interface to NodeIdentity that returns the Distribution version for
//      Linux (from 'version-sdu' - currently returned by ApplicationVersion())
//  - RACTL-based projects return nothing for DistributionVersion() / Linux-based projects return
//      nothing for BootloaderVersion()
//
#if defined TOOLCHAIN_LINUX_GCC
        // Linux SDUDisplay does versions a little differently
        Identity::Version version = { VERSION_MAJOR, VERSION_MINOR, VERSION_BUILD, VERSION_PATCH, VERSION_STAGE };
#else
        // ALWAYS send what the NodeIdentity gives us - it will handle setting a reasonable default
        // if the AppHeader is invalid
        const Identity::Version& version = Identity::NodeIdentity::ApplicationVersion();
#endif
        // Encode into a response message
        HJProtocol::ApplicationVersion msg( Math::Min( HJProtocol::ApplicationVersion::MaxMajor, version.Major ),
                                            Math::Min( HJProtocol::ApplicationVersion::MaxMinor, version.Minor ),
                                            Math::Min( HJProtocol::ApplicationVersion::MaxBuild, version.Build ),
                                            version.Stage,
                                            Math::Min<uint8_t>( HJTypes::PatchNumberShort::Maximum, version.Patch ) );

        if ( NetworkService::Send( &msg, sourceNetwork, sourceAddress ) )
        {
            // All good - don't send N/ACK
            return false;
        }
        else
        {
            // Failed to send - send NACK
            return true;
        }
    }

    // PENDING: Remove this once HJProtocol::BootloaderVersion is deprecated and support tool uses HJProtocol::BootloaderVersionExtended
    bool SoftwareVersionReporter::HandleBootloaderVersionRequest( NetworkPortReference sourceNetwork,
                                                                  ISO11783Protocol::Address sourceAddress,
                                                                  ISO11783Protocol::AcknowledgementMessage& ack )
    {
        // Set up the Acknowledgement to be a NACK in case the 'send' fails:
        ack.ControlByte = ISO11783Types::AcknowledgementType::NACK;

// PENDING - this should use the Linux implementation of NodeIdentity rather than this toolchain macro
// which will require some interface changes.
// Changes required are:-
//  - Change LinuxNodeIdentity so that ApplicationVersion() returns actual application version from
//      the AppHeader instead of the Distribution version (from 'version-sdu')
//  - Add a DistibutionVersion() interface to NodeIdentity that returns the Distribution version for
//      Linux (from 'version-sdu' - currently returned by ApplicationVersion())
//  - RACTL-based projects return nothing for DistributionVersion() / Linux-based projects return
//      nothing for BootloaderVersion()
//
#if defined TOOLCHAIN_LINUX_GCC
        // Linux SDU Display does versions a little differently - this is really the Distribution
        // version (from file 'version-sdu'), but we'll report it as Bootloader Version as Linux
        // doesn't really have that.
        // ALWAYS send what the NodeIdentity gives us - it will handle setting a reasonable default
        // if the ApplicationHeader is invalid
        const Identity::Version& version = Identity::NodeIdentity::ApplicationVersion();
#else
        // ALWAYS send what the NodeIdentity gives us - it will handle setting a reasonable default
        // if the BootHeader is invalid
        const Identity::Version& version = Identity::NodeIdentity::BootloaderVersion();
#endif
        // Encode into a response message
        HJProtocol::BootloaderVersion msg( Math::Min( HJProtocol::BootloaderVersion::MaxMajor, version.Major ),
                                           Math::Min( HJProtocol::BootloaderVersion::MaxMinor, version.Minor ),
                                           Math::Min( HJProtocol::BootloaderVersion::MaxBuild, version.Build ),
                                           version.Stage,
                                           Math::Min<uint8_t>( HJTypes::PatchNumberShort::Maximum, version.Patch ) );


        if ( NetworkService::Send( &msg, sourceNetwork, sourceAddress ) )
        {
            // All good - don't send N/ACK
            return false;
        }
        else
        {
            // Failed to send - send NACK
            return true;
        }
    }

    // PENDING: Remove this once HJProtocol::PackageVersion is deprecated and support tool uses HJProtocol::PackageVersionExtended
    bool SoftwareVersionReporter::HandlePackageVersionRequest( NetworkPortReference sourceNetwork,
                                                               ISO11783Protocol::Address sourceAddress,
                                                               ISO11783Protocol::AcknowledgementMessage& ack )
    {
        // Set up the Acknowledgement to be a NACK in case the 'send' fails:
        ack.ControlByte = ISO11783Types::AcknowledgementType::NACK;

        // ALWAYS send what the NodeIdentity gives us - it will handle setting a reasonable default if the PackageRecord is invalid
        // NOTE that if there is no Package Patch Number, it will be set to 0xFF (as a FILL byte)
        const Identity::PackageVersion& package = Identity::NodeIdentity::PackageVersion();
        HJTypes::PatchNumberShort patch = package.Patch;
        if ( package.Patch == Identity::PackageVersion::PatchNotFitted )
        {
            patch = HJTypes::PatchNumberShort::NotFitted;
        }
        else if ( package.Patch > HJTypes::PatchNumberShort::Maximum )
        {
            patch = HJTypes::PatchNumberShort::OutOfRange;
        }
        else
        {
            // Leave as 'package.Patch'
        }

        HJProtocol::PackageVersion msg( package.Set,
                                        Math::Min( HJProtocol::PackageVersion::MaxBuild, package.Build ),
                                        package.Stage,
                                        patch );

        if ( NetworkService::Send( &msg, sourceNetwork, sourceAddress ) )
        {
            // All good - don't send N/ACK
            return false;
        }
        else
        {
            // Failed to send - send NACK
            return true;
        }
    }


    bool SoftwareVersionReporter::HandleApplicationVersionExtendedRequest( NetworkPortReference sourceNetwork,
                                                                           ISO11783Protocol::Address sourceAddress,
                                                                           ISO11783Protocol::AcknowledgementMessage& ack )
    {
        // Set up the Acknowledgement to be a NACK in case the 'send' fails:
        ack.ControlByte = ISO11783Types::AcknowledgementType::NACK;

        // PENDING - this should use the Linux implementation of NodeIdentity rather than this toolchain macro
        // which will require some interface changes.
        // Changes required are:-
        //  - Change LinuxNodeIdentity so that ApplicationVersion() returns actual application version from
        //      the AppHeader instead of the Distribution version (from 'version-sdu')
        //  - Add a DistibutionVersion() interface to NodeIdentity that returns the Distribution version for
        //      Linux (from 'version-sdu' - currently returned by ApplicationVersion())
        //  - RACTL-based projects return nothing for DistributionVersion() / Linux-based projects return
        //      nothing for BootloaderVersion()
        //
#if defined TOOLCHAIN_LINUX_GCC
        // Linux SDUDisplay does versions a little differently
        Identity::Version version = { VERSION_MAJOR, VERSION_MINOR, VERSION_BUILD, VERSION_PATCH, VERSION_STAGE };
#else
        // ALWAYS send what the NodeIdentity gives us - it will handle setting a reasonable default
        // if the AppHeader is invalid
        const Identity::Version& version = Identity::NodeIdentity::ApplicationVersion();
#endif
        // Encode into a response message
        HJProtocol::ApplicationVersionExtended msg( Math::Min( HJProtocol::ApplicationVersionExtended::MaxMajor, version.Major ),
                                                    Math::Min( HJProtocol::ApplicationVersionExtended::MaxMinor, version.Minor ),
                                                    Math::Min<uint8_t>( HJTypes::PatchNumber::Maximum, version.Patch ),
                                                    Math::Min( HJProtocol::ApplicationVersionExtended::MaxBuild, version.Build ),
                                                    version.Stage );

        if ( NetworkService::Send( &msg, sourceNetwork, sourceAddress ) )
        {
            // All good - don't send N/ACK
            return false;
        }
        else
        {
            // Failed to send - send NACK
            return true;
        }
    }

    bool SoftwareVersionReporter::HandleBootloaderVersionExtendedRequest( NetworkPortReference sourceNetwork,
                                                                          ISO11783Protocol::Address sourceAddress,
                                                                          ISO11783Protocol::AcknowledgementMessage& ack )
    {
        // Set up the Acknowledgement to be a NACK in case the 'send' fails:
        ack.ControlByte = ISO11783Types::AcknowledgementType::NACK;

        // PENDING - this should use the Linux implementation of NodeIdentity rather than this toolchain macro
        // which will require some interface changes.
        // Changes required are:-
        //  - Change LinuxNodeIdentity so that ApplicationVersion() returns actual application version from
        //      the AppHeader instead of the Distribution version (from 'version-sdu')
        //  - Add a DistibutionVersion() interface to NodeIdentity that returns the Distribution version for
        //      Linux (from 'version-sdu' - currently returned by ApplicationVersion())
        //  - RACTL-based projects return nothing for DistributionVersion() / Linux-based projects return
        //      nothing for BootloaderVersion()
        //
#if defined TOOLCHAIN_LINUX_GCC
        // Linux SDU Display does versions a little differently - this is really the Distribution
        // version (from file 'version-sdu'), but we'll report it as Bootloader Version as Linux
        // doesn't really have that.
        // ALWAYS send what the NodeIdentity gives us - it will handle setting a reasonable default
        // if the ApplicationHeader is invalid
        const Identity::Version& version = Identity::NodeIdentity::ApplicationVersion();
#else
        // ALWAYS send what the NodeIdentity gives us - it will handle setting a reasonable default
        // if the BootHeader is invalid
        const Identity::Version& version = Identity::NodeIdentity::BootloaderVersion();
#endif
        // Encode into a response message
        HJProtocol::BootloaderVersionExtended msg( Math::Min( HJProtocol::BootloaderVersionExtended::MaxMajor, version.Major ),
                                                   Math::Min( HJProtocol::BootloaderVersionExtended::MaxMinor, version.Minor ),
                                                   Math::Min<uint8_t>( HJTypes::PatchNumber::Maximum, version.Patch ),
                                                   Math::Min( HJProtocol::BootloaderVersionExtended::MaxBuild, version.Build ),
                                                   version.Stage );

        if ( NetworkService::Send( &msg, sourceNetwork, sourceAddress ) )
        {
            // All good - don't send N/ACK
            return false;
        }
        else
        {
            // Failed to send - send NACK
            return true;
        }
    }

    bool SoftwareVersionReporter::HandlePackageVersionExtendedRequest( NetworkPortReference sourceNetwork,
                                                                       ISO11783Protocol::Address sourceAddress,
                                                                       ISO11783Protocol::AcknowledgementMessage& ack )
    {
        // Set up the Acknowledgement to be a NACK in case the 'send' fails:
        ack.ControlByte = ISO11783Types::AcknowledgementType::NACK;

        // ALWAYS send what the NodeIdentity gives us - it will handle setting a reasonable default if the PackageRecord is invalid
        // NOTE that if there is no Package Patch Number, it will be set to 0xFF (as a FILL byte)
        const Identity::PackageVersion& package = Identity::NodeIdentity::PackageVersion();
        HJProtocol::PackageVersionExtended msg( package.Set,
                                                Math::Min( HJProtocol::PackageVersionExtended::MaxBuild, package.Build ),
                                                package.Stage,
                                                package.Patch <= HJTypes::PatchNumber::Maximum ? package.Patch
                                                                                               : HJTypes::PatchNumber::NotFitted );

        if ( NetworkService::Send( &msg, sourceNetwork, sourceAddress ) )
        {
            // All good - don't send N/ACK
            return false;
        }
        else
        {
            // Failed to send - send NACK
            return true;
        }
    }

}
// namespace AVX3
