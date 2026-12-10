/// Main start up for all AVX3 node applications.
///
/// Owns the OS, HAL and Idle and Main Tasks.
///
/// Must be platform independent (ARM and Win32 at a minimum)
/// and AVX3 system application independent.
///

// Includes
#include "IdleTask.h"
#include "MainTask.h"
#include "OperatingConditionManager.h"
#include "Generated/CommonVersionNumber.h"

#include "HamRTime/OSAL.h"
#include "HamRTime/Threading/Thread.h"
#include "HamRTime/Threading/IdleThread.h"
#include "HJHAL/HAL.h"

#include "HJIdentity/CodeBlockHeader.h"
#include "HJIdentity/PackageRecord.h"
#include "HJIdentity/Version.h"

#include "HJTypes/Types.h"

using AVX3::IdleTask;
using AVX3::MainTask;
using AVX3::OperatingConditionManager;

using HamJet::RTE::OSAL;
using HamJet::RTE::Patterns::Function;
using HamJet::Drivers::HAL;

using namespace HamJet::RTE::Threading;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::Types::HJTypes;


// Local data

// Constant data

// Global data
/// Fall-back data structures used for everything except embedded Release builds.
/// Always kept by linker.
namespace HamJet::Characteristics::Identity
{

    LOCATE_IN_SECTION(const CodeBlockHeader bootHeader, .boot_header) =
    {
        CodeBlockHeader::FormatMinor,
        CodeBlockHeader::FormatMajor,

        sizeof(CodeBlockHeader),

        // CRC Value
        0xFFFFFFFF,
        // End Address for CRC calculation.
        // Meaningless for this dummy Header.
        (uint32_t)&__boot_code_end__,

        // Base Address of this structure
        (uint32_t)&bootHeader,

        // Bootloader Version :
        // Patch; Major; Minor;
        0, 0, 0,

        // Product Family
        (uint8_t)(HamJet::Types::HJTypes::ProductFamily::HJGeneric),

        // Pad1
        0xFF,

        // Application Type
        (uint16_t)(HamJet::Types::HJTypes::AppType::Invalid),

        // Environment Compatibility
        (uint16_t)(HamJet::Types::HJTypes::EnvironmentDescriptor::Invalid),
        (uint16_t)(HamJet::Types::HJTypes::EnvironmentDescriptor::Invalid),
        (uint16_t)(HamJet::Types::HJTypes::EnvironmentDescriptor::Invalid),
        (uint16_t)(HamJet::Types::HJTypes::EnvironmentDescriptor::Invalid),
        (uint16_t)(HamJet::Types::HJTypes::EnvironmentDescriptor::Invalid),
        (uint16_t)(HamJet::Types::HJTypes::EnvironmentDescriptor::Invalid),
        (uint16_t)(HamJet::Types::HJTypes::EnvironmentDescriptor::Invalid),
        (uint16_t)(HamJet::Types::HJTypes::EnvironmentDescriptor::Invalid),
        (uint16_t)(HamJet::Types::HJTypes::EnvironmentDescriptor::Invalid),
        (uint16_t)(HamJet::Types::HJTypes::EnvironmentDescriptor::Invalid),
        (uint16_t)(HamJet::Types::HJTypes::EnvironmentDescriptor::Invalid),
        (uint16_t)(HamJet::Types::HJTypes::EnvironmentDescriptor::Invalid),
        (uint16_t)(HamJet::Types::HJTypes::EnvironmentDescriptor::Invalid),
        (uint16_t)(HamJet::Types::HJTypes::EnvironmentDescriptor::Invalid),
        (uint16_t)(HamJet::Types::HJTypes::EnvironmentDescriptor::Invalid),
        (uint16_t)(HamJet::Types::HJTypes::EnvironmentDescriptor::Invalid),

        // Application Part Number
        "",

        // Pad2
        0xFF, 0xFF,

        // Code Start Address
        (uint32_t)&__boot_code_start__,
    };

    LOCATE_IN_SECTION(const VersionExtendedData bootVersionExtendedData, .boot_version_extended_data) =
    {
        (uint32_t)VersionStage::InDevelopment, (uint32_t)(~(uint32_t)VersionStage::InDevelopment),
        (uint32_t)0, (uint32_t)~(0)
    };

    // NOTE: Win32 Node Identity ALWAYS sees this as 'Valid' - no matter what.
    // It can be overwritten by ImageBuilder as a post-Build operation to install a 'proper' Package Record.
    // ARM code sees this as 'Invalid' and REQUIRES a 'proper' Package Record to be added after Build.
    LOCATE_IN_SECTION(const PackageRecord packageRecord, .package_record) =
    {
        PackageRecord::FormatMinor,
        PackageRecord::FormatMajor,

        sizeof(PackageRecord),

        // CRC Value
        0xFFFFFFFF,
        // End Address for CRC calculation.
        // Meaningless for this dummy Header.
        (uint32_t)&__package_record_end__,

        // Base Address of this structure
        (uint32_t)&packageRecord,

        // Application CRC
        0xFFFFFFFF,

        // Package Version:
        // Build; Set; Stage; Patch
        0, DEFAULT_PACKAGE_SET, (uint8_t)VersionStage::InDevelopment, DEFAULT_PACKAGE_PATCH,

        // Package Part Number
        "",

        // Fill
        0xFF, 0xFF
    };
}
// namespace HamJet::Characteristics::Identity

namespace
{
    // Note that the section is declared by the linker for the target, this is just to keep MSVC builds happy.
    DECLARE_SECTION( .bss2, read, write )

    LOCATE_IN_SECTION( HamJet::RTE::Diagnostics::CheckableStack<AVX3::MainTask::StackSize> mainThreadStack, .bss2 );
}

namespace AVX3
{
    uint16_t MainThreadStackFree()
    {
        return StackChecker::BytesFree( &mainThreadStack );
    }

    void MainThreadStackCheck()
    {
        _TRACE_ASSERT_( !StackChecker::CheckGuards( &mainThreadStack ) );
    }
}

int main()
{
    OperatingConditionManager::Init();

    // Some operating systems (RACTL for one) demand that an IdleThread be created
    // before any use of any OS features (such as eventing) are used. We have
    // experienced Bus Handler Faults when hardware interrupts were being triggered,
    // setting RTE events which faulted because no tasks were set to handle them.
    // This has not been enforced in the OSAL::Init() because it is too specific to
    // enforce on ALL operating systems.
    IdleThread* pidleThread = IdleThread::Create(*new Function<void>(&IdleTask::Start));

    // Always give the operating system a chance to initialise.
    OSAL::Init();

    // Must initialise the MainTask first to create the event group for HAL and IdleTask to load events onto.
    MainTask::Init();

    HAL::Init(MainTask::pEventGroup);

    OperatingConditionManager::HardwareInitialised();

    IdleTask::Init(MainTask::pEventGroup);

    // Start our threads.
    Thread0* pmainThread = Thread0::Create(*new Function<void>(&MainTask::Start), &mainThreadStack);
    pmainThread->Start("Main", ThreadPriority::Highest);

    // Drop Idle to lowest priority now that Main has started.
    pidleThread->SetPriority(ThreadPriority::Lowest);
    pidleThread->Run();

    // IdleTask prevents us from getting here! Starting an IdleThread consumes the
    // current context, as opposed to executing in a separate context.

    return 0;
}
