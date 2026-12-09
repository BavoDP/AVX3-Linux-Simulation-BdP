/// A static class that does the programming operation.
///

#pragma once

// Includes
#include "AppletRunner.h"
#include "ImageLoader.h"
#include "HJTypes/Types.h"
#include "AVX3Types/Types.h"
#include "HJProtocol/Protocol.h"
#include "HJNetworkComms/NetworkPort.h"
#include "HJHAL/uPInternalFlashLayout.h"
#include "HamRTime/Timing/ExpiryTimer.h"

// Types
namespace AVX3
{
    class Programmer
    {
    public:

        /// Start the programming process on the given node
        ///
        static void Start( HamJet::Types::HJTypes::GUID32 nodeGUID, HamJet::Comms::Network::NetworkPortReference networkReference );

        /// Stop the programming process
        ///
        static void Stop();

        /// Resport the progress percentage
        ///
        static HamJet::Types::HJTypes::PercentageShort Progress();

        /// Handle Boot Responses to our Boot Commands.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::HJProtocol::PGNumber::PGNBootMessage)
        ///
        static void HandleBootMessage( const HamJet::Protocols::HJProtocol::BootMessage& message,
            HamJet::Comms::Network::NetworkPortReference sourceNetwork,
            HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        /// Tick to check programming
        /// May result in retries or state change
        static void Tick();

    private:

        static HamJet::Comms::Network::NetworkPortReference _programmingNetwork;
        static HamJet::Types::HJTypes::PercentageShort _progress;
        static uint_fast8_t _totalSectionToProgram;
        static uint_fast8_t _numberOfRetries;
        static HamJet::RTE::Timing::ExpiryTimer _timer;

        // This is slightly more than the total number of sectors in the STM32F3/4
        // and is based off totalFlashCapacity / WriteSize
        static constexpr uint_fast8_t _MaximumNumberOfSectionsToProgram = 130;
        // This is the maximum time allowed in each state or to check the CRC/Program
        // a section of flash
        // based on programming F4:
        // 8192 bytes at 6 bytes per 1 ms ( round up tp 1366 messages * 1ms ) and
        // 3s for sector erase time and
        // write time of 100us per 16 bytes ( round up to 52ms)
        // Plus 5s tolerance (~2 * AppletRunner retries per section before we pull the plug).
        static constexpr uint_fast16_t _TimeOutPerSectionProgrammingInMs = ( ( 1366 * 1 * AppletRunner::SlowFactor ) + 3000 + 52 ) + 5000;
        static constexpr uint_fast16_t _TimeOutPerActionInMs = 500;
        static constexpr uint_fast16_t _TimeOutCheckingCRCInMs = 3000;

        // Allowance for retry.
        // For programming, this is per section.
        static constexpr uint_fast8_t _MaximumNumberOfRetries = 3;

        // Programmer state
        enum class State
        {
            Inactive,
            AttemptSelect,
            AttemptDeselect,
            CheckingCRC,
            Programming,
            Verify,
            Deselected,
            Abort,
            Error
        };
        static State _state;
        static void SetState( State state );

        // Struct to capture the essential info for programming
        struct NodeIdentity
        {
            HamJet::Types::HJTypes::GUID32 NodeGUID = HamJet::Types::HJTypes::GUID32::None;
            HamJet::Types::HJTypes::ProductFamily NodeProductFamily = HamJet::Types::HJTypes::ProductFamily::Unknown;
            HamJet::Types::HJTypes::uPType NodeuPType = HamJet::Types::HJTypes::uPType::Unknown;
            HamJet::Types::AVX3Types::EnvironmentDescriptor NodeEnvDescriptor = HamJet::Types::AVX3Types::EnvironmentDescriptor::Unknown;
            HamJet::Types::AVX3Types::AppType NodeAppType = HamJet::Types::AVX3Types::AppType::Unknown;

            void AssignFromBootMessage( const HamJet::Protocols::HJProtocol::BootMessage& message );
        };
        static NodeIdentity _programmingNodeIdendity;

        using SectorsToBeProgrammed = HamJet::RTE::Collections::FixedSizeList<uint32_t, _MaximumNumberOfSectionsToProgram>;

        // A struct that encapsulates uP and image information for programming a node.
        struct UPProgrammingInfo
        {
            uint32_t WriteSize = 0;
            uint32_t FlashSize = 0;
            uint8_t ExtraProgramInfo[Applet::ExtraProgrammingInfoLength] = {};
            ImageLoader::ImageData ImageData;
            uint32_t CurrentImageAddress;
            uint32_t FlashStartAddress = HamJet::Drivers::uPInternalFlashLayout::STM32F3xxFlashStartAddress;
        };
        static UPProgrammingInfo _uPProgrammingInfo;
        static SectorsToBeProgrammed _sectorsToBeProgrammed;

        /// Send boot message to select the programming node.
        ///
        static void SelectNode();

        /// Setup the Applet to program the programming node.
        ///
        static void ProgramNode();

        /// Send boot message to deselect the programming node.
        /// PENDING: implement retry mechanism if necessary.
        ///
        static void DeselectNode();

        /// Send boot message to check the CRC of the selected node.
        ///
        static void CheckCRC();

        /// Setup uP programming infomation
        /// Return true if uP is supported, otherwise false
        ///
        static bool SetupuPPrgrammingInfo();

        /// Handle and send boot messages needed to check the CRC of the node.
        ///
        static void HandleBootCRCMessages( const HamJet::Protocols::HJProtocol::BootMessage& message );

        /// Handle and send boot messages needed to program node with the new image.
        ///
        static void HandleBootProgrammingMessages( const HamJet::Protocols::HJProtocol::BootMessage& message );

        /// Determing the Applet write size
        /// Returns either the uP write size or the length of the remain data to check
        ///
        static uint32_t DetermineWriteSize();

        /// Return true if the programming node is
        /// our local SDU console node.
        ///
        static bool ProgrammingLocalSDUConsoleNode();
    };
}
