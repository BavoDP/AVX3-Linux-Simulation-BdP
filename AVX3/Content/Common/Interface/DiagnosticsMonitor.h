/// Manages tracking relevant diagnostics and their string-ified values for displaying in the various diagnostic screens
///
///

#pragma once

// Includes
#include "HJTypes/Types.h"
#include "AVX3Types/Types.h"
#include "AVX3SystemModel/SystemModel.h"
#include "HJNetworkComms/NetworkPort.h"
#include "NMEA2000Comms/Requestor.h"
#include "DiagnosticItem.h"

namespace AVX3
{

    class DiagnosticsMonitor
    {
    public:
        static constexpr uint32_t DiagnosticScreenCategoryNone = 0;

        static void Init();

        // This must be kept the same as the tick time below.
        static constexpr uint32_t PollTickInterval = 100;
        /// @attribute Handler(CommandTick, 100)
        ///
        static void Tick();

        /// @attribute Handler(NewNodeRecordLoaded, Function)
        ///
        static void HandleNewNodeRecordLoaded();

        /// Handle an incoming Diagnostic message.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::HJProtocol::PGNumber::PGNValueDiagnostic)
        ///
        static void HandleValueDiagnosticMessage( const HamJet::Protocols::HJProtocol::ValueDiagnostic& diagnosticMsg );

        /// Handle an incoming Diagnostic message.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::HJProtocol::PGNumber::PGNLevelDiagnostic)
        ///
        static void HandleLevelDiagnosticMessage( const HamJet::Protocols::HJProtocol::LevelDiagnostic& diagnosticMsg );

        /// Handle an incoming Diagnostic message.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::HJProtocol::PGNumber::PGNLabel)
        ///
        static void HandleLabelMessage( const HamJet::Protocols::HJProtocol::Label& labelMsg );

        /// Handle an incoming Bootloader Version message.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::HJProtocol::PGNumber::PGNBootloaderVersion)
        ///
        static void HandleBootloaderVersionMessage( const HamJet::Protocols::HJProtocol::BootloaderVersion& bootloaderVersionMsg );

        /// Handle an incoming Software Version message.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNSoftwareVersion)
        ///
        static void HandleSoftwareVersionMessage( const HamJet::Protocols::AVX3Protocol::SoftwareVersion& softwareVersionMsg );

        /// Handle an incoming Package Version message.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::HJProtocol::PGNumber::PGNPackageVersion)
        ///
        static void HandlePackageVersionMessage( const HamJet::Protocols::HJProtocol::PackageVersion& packageVersionMsg );

        /// @attribute Handler(GroupFunctionError, Function)
        ///
        static void HandleRequestError( HamJet::Comms::NMEA2000::GroupFunction* pfunction );

        // PENDING - I MADE IT UP! How many diagnostic items is too many for a list/screen?
        static constexpr uint8_t MaximumDiagnosticItems = 32;
        using DiagnosticItems = HamJet::RTE::Collections::ReferenceVector<DiagnosticItemBase, MaximumDiagnosticItems>;

        /// Return the diagnostic items of a category
        ///
        static DiagnosticItems* RelevantDiagnosticItems( uint32_t categoryToGet,
                                                         HamJet::Types::HJTypes::PropulsionLineLocation location = HamJet::Types::HJTypes::PropulsionLineLocation::Unknown );

        ///  Return the PropulsionLine location of chosen diagnostic items of a category
        ///  This is used when navigating thru Propulsion-Line diagnostics.
        ///
        static HamJet::Types::HJTypes::PropulsionLineLocation Location();

        /// Refresh the diagnostic items of a category.
        /// Some info has to be manually updated
        ///
        static void UpdateRelevantDiagnosticItems( uint32_t categoryToUpdate );

        /// Update node status diagnostics for a node
        ///
        static void UpdateSingleNodeStatus( DiagnosticTextItem& targetGUIDItem,
                                            DiagnosticTextItem& targetOperatingConditionItem,
                                            HamJet::Types::HJTypes::GUID28 nodeGuid,
                                            const HamJet::Types::AVX3Types::OperatingCondition operatingCondition,
                                            const HamJet::Models::SystemModels::AVX3::NodeNetworkInfo* pnetwork0Info,
                                            const HamJet::Models::SystemModels::AVX3::NodeNetworkInfo* pnetwork1Info );

        /// Update operating condition diagnostics for a node
        ///
        static void UpdateSingleNodeOperatingCondition( DiagnosticTextItem& targetOperatingConditionItem,
                                                        const HamJet::Types::AVX3Types::OperatingCondition operatingCondition,
                                                        const HamJet::Models::SystemModels::AVX3::NodeNetworkInfo* pnetwork0Info,
                                                        const HamJet::Models::SystemModels::AVX3::NodeNetworkInfo* pnetwork1Info );

        /// Return the mux owning node for the function provider.
        /// nullptr if not found.
        ///
        static const HamJet::Models::SystemModels::AVX3::Node* GetMuxOwningNodeFromFunctionProvider( HamJet::Models::SystemModels::AVX3::SystemFunction* pfunction );

        /// Set the diagnostics category for the active screen
        ///
        static void SetActiveDiagnosticScreenCategory( uint32_t categoryToSetActive, HamJet::Types::HJTypes::PropulsionLineLocation location = HamJet::Types::HJTypes::PropulsionLineLocation::Unknown );

    private:
        static const bool _Trace = true;

        /// This is a static class
        DiagnosticsMonitor() = delete;

        /// Fetch the NetworkInfo for a currently tracked Propulsion Line Unit
        ///
        /// May return nullptr, if the specified DiagnosticProvider does not exist
        ///
        static const HamJet::Models::SystemModels::AVX3::NodeNetworkInfo* GetNetworkInfo( DiagnosticProvider diagnosticProvider );

        /// Slows down the diagnostics item update rate if
        /// we can't update all items in one cycle time.
        ///
        static void SlowDownUpdateRateIfNeeded( DiagnosticItems& screenItems );

        /// Start the background retrieval of the specified DiagnosticItem
        ///
        static void StartRequestor( DiagnosticItemBase& item );

        /// Clear all diagnostic items on all screens
        ///
        static void ClearScreenItems();

        /// Sets the Propulsion Line location of the active diagnostic items
        ///
        static void SetLocation( HamJet::Types::HJTypes::PropulsionLineLocation location );

        /// Helper function add fitted diagnostic item to items list
        ///
        static void AddFittedDiagnosticItem( DiagnosticsMonitor::DiagnosticItems& screenItems, DiagnosticItemBase& item );

        static bool _initialisedOK;

        static uint32_t _activeDiagnosticScreenCategory;
        static HamJet::Types::HJTypes::PropulsionLineLocation _location;

        /// Background Diagnostic retrieval mechanism
        ///
        static HamJet::Comms::NMEA2000::Requestor _requestor;
        static HamJet::Protocols::HJProtocol::ValueDiagnosticParameterPairs _valueDiagnosticFields;
        static HamJet::Protocols::HJProtocol::LevelDiagnosticParameterPairs _levelDiagnosticFields;
        static HamJet::Protocols::HJProtocol::LabelParameterPairs _labelFields;
        static DiagnosticItemBase* _pcurrentItem;
    };
}
