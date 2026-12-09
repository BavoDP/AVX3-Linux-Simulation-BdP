/// The User HMI attached to an Operating Position in the System Model - Bound to a SDU.
/// Owns Sources for Gearbox, Alarm, and Illumination Control.
///
/// Separated from the Operating Position so that only those that care about the HMI need to
/// support the Sources for it. Anything that just wants the Operating Position as a holder for
/// Control Sets doesn't need to include these Sources.
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/Area/UserHMI.h"
#include "AVX3Protocol/Protocol.h"
#include "HamRTime/Memory/Heap.h"
#include "AVX3SystemModel/SystemConstraints.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    // Forward declaration of classes referenced by this class
    class Node;
    class OperatingPosition;
    class ControlStation;
    class SystemModel;

    using LocationTargetedButtonSource = Source<HamJet::Types::HJTypes::ButtonState, HamJet::Types::HJTypes::PropulsionLineLocation>;
    using LocationTargetedButtonAutoSource = LocationTargetedAutoSource<HamJet::Types::HJTypes::ButtonState>;

    /// This collection contains Sources of type ButtonState, for handling physical Console Inputs
    struct ParallelHybridConsoleInputSources
    {
        ParallelHybridConsoleInputSources( AVX3PotentialSourceData & groupedSourceData );

        // These can't be made Discrete Buttons, even though they may be updated with Discrete values in some cases.
        // In other cases, these are updated by the full Button State enum, so the Source and any handlers need to
        // be able to handle the full range of possible states.
        GroupedAutoSource<HamJet::Types::HJTypes::ButtonState> AutomaticInput;
        GroupedAutoSource<HamJet::Types::HJTypes::ButtonState> ElectricInput;
        GroupedAutoSource<HamJet::Types::HJTypes::ButtonState> BoostInput;
        GroupedAutoSource<HamJet::Types::HJTypes::ButtonState> DieselInput;
        GroupedAutoSource<HamJet::Types::HJTypes::ButtonState> GenerationInput;
    };

    /// This collection contains Sources of type Discrete, for handling virtual buttons from SDU menus, and Associated Operator HMIs
    /// where the state is forwarded from XCP.
    struct ParallelHybridInputSources
    {
        ParallelHybridInputSources( AVX3PotentialSourceData & groupedSourceData );

        GroupedAutoSource<HamJet::Types::HJTypes::Discrete> AutomaticInput;
        GroupedAutoSource<HamJet::Types::HJTypes::Discrete> ElectricInput;
        GroupedAutoSource<HamJet::Types::HJTypes::Discrete> BoostInput;
        GroupedAutoSource<HamJet::Types::HJTypes::Discrete> DieselInput;
        GroupedAutoSource<HamJet::Types::HJTypes::Discrete> GenerationInput;
    };

    struct SeriesHybridInputSources
    {
        SeriesHybridInputSources( AVX3PotentialSourceData& groupedSourceData );

        // There are no physical buttons currently driving the Series Hybrid Inputs:
        // it's either via an SDU menu which emulates it via a VirtualDiscreteButton, or via an XCIU where XCProtocol uses Discrete values.
        // So these Sources and any handlers can take full advantage of the limited range of states for these inputs.
        GroupedAutoSource<HamJet::Types::HJTypes::Discrete> ElectricInput;
        GroupedAutoSource<HamJet::Types::HJTypes::Discrete> GensetNominalInput;
        GroupedAutoSource<HamJet::Types::HJTypes::Discrete> GensetMaximumInput;
        GroupedAutoSource<HamJet::Types::HJTypes::Discrete> DieselInput;
    };

    /// Collection of ElectricalSystem Input Sources
    /// Grouped together so they can be added or left out as a group
    struct ElectricalSystemControlInputSources
    {
        ElectricalSystemControlInputSources( AVX3PotentialSourceData& groupedSourceData );

        static constexpr uint32_t ElectricalSystemCount = SystemConstraints::MaximumElectricalSystems;

        // There are no physical buttons currently driving the Electrical System Control Inputs:
        // it's either via an SDU menu which emulates it via a VirtualDiscreteButton, or via an XCIU where XCProtocol uses Discrete values.
        // So these Sources and any handlers can take full advantage of the limited range of states for these inputs.
        GroupedAutoSource<HamJet::Types::HJTypes::Discrete> ClearElectricalSystemFaultsInput[ElectricalSystemCount];
        // PENDING - These Shore Charging sources *could* be in their own group and only be fitted
        // on vessels with shore charging, however they only take up 40 bytes here, and the overhead of adding another
        // optional source group OperatorHMI adds 16 bytes RAM plus extra code-size (which *everyone* has to pay, even non-electric/hybrid)
        // so I think it's better to "waste" 40 bytes on electric/hybrids without shore charging rather than adding 16 bytes to
        // all non-electric vessels.
        GroupedAutoSource<HamJet::Types::HJTypes::Discrete> ShoreChargingStartInput;
        GroupedAutoSource<HamJet::Types::HJTypes::Discrete> ShoreChargingStopInput;
        GroupedAutoSource<HamJet::Types::HJTypes::Discrete> ElectricalSystemStopInput[ElectricalSystemCount];
        GroupedAutoSource<HamJet::Types::HJTypes::Discrete> ElectricalSystemSwitchboardStartInput[ElectricalSystemCount];
        GroupedAutoSource<HamJet::Types::HJTypes::Discrete> ElectricalSystemGensetStartInput[ElectricalSystemCount];
        GroupedAutoSource<HamJet::Types::HJTypes::Discrete> BeginGensetWarmUpInput[ElectricalSystemCount];
        GroupedAutoSource<HamJet::Types::HJTypes::Discrete> CancelGensetWarmUpInput[ElectricalSystemCount];
    };

    /// Collection of Alarm Reset sources
    /// Grouped together so they can be added or left out as a group
    struct AlarmResetSources
    {
        AlarmResetSources( AVX3PotentialSourceData& groupedSourceData );

        GroupedAutoSource<HamJet::Types::AVX3Types::NotificationID> ID;
        GroupedAutoSource<HamJet::Types::AVX3Types::NotificationSubCodeKey> SubCode;
    };

    /// Collection of Station Override Sources
    /// Grouped together so they can be added or left out as a group
    struct StationOverrideSources
    {
        StationOverrideSources( AVX3PotentialSourceData& groupedSourceData );

        GroupedAutoSource<HamJet::Types::HJTypes::PercentageShort> IdleAdjustmentOverride;
        GroupedAutoSource<HamJet::Types::HJTypes::Discrete> AutopilotIsAllowedOverride;
    };

    /// Collection of Remote Backup Control Input Sources
    /// Grouped together so they can be added or left out as a group
    struct RemoteBackupInputSources
    {
        RemoteBackupInputSources( AVX3PotentialSourceData& groupedSourceData );

        GroupedAutoSource<HamJet::Types::HJTypes::ButtonState> OnOffPort;
        GroupedAutoSource<HamJet::Types::HJTypes::ButtonState> OnOffStarboard;
        GroupedAutoSource<HamJet::Types::HJTypes::ButtonState> OnOffAll;
        GroupedAutoSource<HamJet::Types::HJTypes::ButtonState> ZeroSpeed;
        GroupedAutoSource<HamJet::Types::HJTypes::ButtonState> Idle;
        GroupedAutoSource<HamJet::Types::HJTypes::ButtonState> RPMIncrement;
        GroupedAutoSource<HamJet::Types::HJTypes::ButtonState> RPMDecrement;
        GroupedAutoSource<HamJet::Types::HJTypes::ButtonState> SteeringIncrement;
        GroupedAutoSource<HamJet::Types::HJTypes::ButtonState> SteeringDecrement;
        GroupedAutoSource<HamJet::Types::HJTypes::ButtonState> ReverseIncrement;
        GroupedAutoSource<HamJet::Types::HJTypes::ButtonState> ReverseDecrement;
    };


    /// The User HMI attached to an Operating Position in the System Model - Bound to a SDU.
    /// Owns Sources for Gearbox, Alarm, and Illumination Control.
    ///
    class OperatorHMI : public UserHMI
    {
    public:
        /// A Role must be provided
        ///
        OperatorHMI() = delete;

        /// Create an OperatorHMI that fulfils the provided Role
        ///
        explicit OperatorHMI( HamJet::Types::AVX3Types::OperatorHMIRole role );

        /// @see ISystemFunction::Tick()
        void Tick() override;

        /// Source Owners must host Visitors of IModelItem& for all of the Sources
        /// and other Source Owners they own.
        /// @see ISystemFunction::IHost::Host()
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;


        // Properties
        const HamJet::Types::AVX3Types::OperatorHMIRole Role;

        // Sources
        // These Sources are mandatory - no need to Add it (if you don't want it, why have this SourceOwner???)
        Source<uint64_t>& AlarmAcknowledgement() { return _alarmAcknowledgement; }

        // Note this Source function MAY return 'nullptr' if 'instance' is invalid or not bound!
        LocationTargetedButtonSource* GearboxInput( uint32_t instance );
        // Note this Source function MAY return 'nullptr' if 'target' is invalid or not bound!
        LocationTargetedButtonSource* GearboxInput( HamJet::Types::HJTypes::PropulsionLineLocation target );
        void AddGearboxInputSource( HamJet::RTE::Memory::Heap& sourceHeap,
                                    HamJet::Types::HJTypes::PropulsionLineLocation target );
        static const uint32_t SizeOfGearboxInputSource = sizeof( LocationTargetedButtonAutoSource );
        // For Remote System Control, if we have > 4 Gearboxes, then we need 2 SDUs. Therefore we will use 2 OperatorHMIs - one bound
        // to each SDU - with a maximum of 4 Gearbox Inputs used in each.
        // For External System Control, one XCIU will provide Gearbox Inputs for ALL Gearboxes via ONE OperatorHMI.
        static const uint_fast8_t MaximumGearboxInputs = SystemConstraints::MaximumGearboxInputsPerOperatingPosition;
        static const uint32_t SizeOfAllGearboxInputSources = SizeOfGearboxInputSource * MaximumGearboxInputs;

        // Parallel Hybrid Console Inputs (re-used for External Hybrid too)
        // These serve the same purpose as the Parallel Hybrid Inputs below, but they are populated via the HybridButtonInput
        // PG. It's necessary to use separate sources for each, otherwise button presses can be missed depending on the timing
        // of incoming messages.
        const Source<HamJet::Types::HJTypes::ButtonState>& ParallelHybridElectricConsoleInput() const;
        const Source<HamJet::Types::HJTypes::ButtonState>& ParallelHybridAutomaticConsoleInput() const;
        const Source<HamJet::Types::HJTypes::ButtonState>& ParallelHybridBoostConsoleInput() const;
        const Source<HamJet::Types::HJTypes::ButtonState>& ParallelHybridDieselConsoleInput() const;
        const Source<HamJet::Types::HJTypes::ButtonState>& ParallelHybridGenerationConsoleInput() const;

        // Parallel Hybrid Inputs, not from a physical Console button input, but a virtual button (from an SDU menu) or forwarded from XCP:
        const Source<HamJet::Types::HJTypes::Discrete>& ParallelHybridAutomaticInput() const;
        const Source<HamJet::Types::HJTypes::Discrete>& ParallelHybridElectricInput() const;
        const Source<HamJet::Types::HJTypes::Discrete>& ParallelHybridBoostInput() const;
        const Source<HamJet::Types::HJTypes::Discrete>& ParallelHybridDieselInput() const;
        const Source<HamJet::Types::HJTypes::Discrete>& ParallelHybridGenerationInput() const;

        // Series Hybrid Inputs:
        const Source<HamJet::Types::HJTypes::Discrete>& SeriesHybridElectricInput() const;
        const Source<HamJet::Types::HJTypes::Discrete>& SeriesHybridGensetNominalInput() const;
        const Source<HamJet::Types::HJTypes::Discrete>& SeriesHybridGensetMaximumInput() const;
        const Source<HamJet::Types::HJTypes::Discrete>& SeriesHybridDieselInput() const;

        // We provide two sets of sources for the parallel hybrid inputs. One is populated via the ElectricAndHybridButtonInput PG
        // and the other is populated via the HybridButtonInput PG.
        // We expect to have only Parallel or Series input sources. SizeOfHybridInputSources is defined with this expectation.
        void AddParallelHybridInputSources( HamJet::RTE::Memory::Heap& sourceHeap );
        void AddParallelHybridConsoleInputSources( HamJet::RTE::Memory::Heap& sourceHeap );
        void AddSeriesHybridInputSources( HamJet::RTE::Memory::Heap& sourceHeap );

        static constexpr uint32_t SizeOfHybridInputSources = HamJet::Data::Utilities::Maximum(
            sizeof( ParallelHybridConsoleInputSources ) + sizeof( ParallelHybridInputSources ),
            sizeof( SeriesHybridInputSources ) );

        // An Associated Operator HMI is similar, but never has the Console input sources.
        static constexpr uint32_t SizeOfAssociatedOperatorHMIHybridInputSources = HamJet::Data::Utilities::Maximum(
            sizeof( ParallelHybridInputSources ), sizeof( SeriesHybridInputSources ) );

        // Electrical System Control Input
        const Source<HamJet::Types::HJTypes::Discrete>& ClearElectricalSystemFaultsInput( uint32_t index ) const;
        const Source<HamJet::Types::HJTypes::Discrete>& ShoreChargingStartInput() const;
        const Source<HamJet::Types::HJTypes::Discrete>& ShoreChargingStopInput() const;
        const Source<HamJet::Types::HJTypes::Discrete>& ElectricalSystemStopInput( uint32_t index ) const;
        const Source<HamJet::Types::HJTypes::Discrete>& ElectricalSystemSwitchboardStartInput( uint32_t index ) const;
        const Source<HamJet::Types::HJTypes::Discrete>& ElectricalSystemGensetStartInput( uint32_t index ) const;
        const Source<HamJet::Types::HJTypes::Discrete>& BeginGensetWarmUpInput( uint32_t index ) const;
        const Source<HamJet::Types::HJTypes::Discrete>& CancelGensetWarmUpInput( uint32_t index ) const;
        void AddElectricalSystemControlInputSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfElectricalSystemControlInputSources = sizeof( ElectricalSystemControlInputSources );

        /// Because whether the Input Sources for Parallel/Series Hybrid and Electrical System Control are added
        /// depends both on Propulsion Type and the level of support implemented in different Node Apps (corner cutting),
        /// it becomes hard to implement and maintain this check correctly and safely outside this class.
        ///
        /// Reminder: A Source is Dysfunctional if there is something wrong with its Functionality.
        /// Disabled Sources are not Functional, but they aren't Dysfunctional either.
        ///
        /// This only considers Source Groups that have actually been added, and is always safe to call.
        ///
        bool AnyElectricAndHybridInputSourcesAreDysfunctional() const;

        // Alarm Reset
        const Source<HamJet::Types::AVX3Types::NotificationID>& AlarmResetID() const;
        const Source<HamJet::Types::AVX3Types::NotificationSubCodeKey>& AlarmResetSubCode() const;
        void AddAlarmResetSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfAlarmResetSources = sizeof( AlarmResetSources );


        // NOTE that there is no 'Updated' Trigger for any Station Override Sources. They are expected to only be read on-demand as-required.
        const Source<HamJet::Types::HJTypes::PercentageShort>& IdleAdjustmentOverride() const;
        const Source<HamJet::Types::HJTypes::Discrete>& AutopilotIsAllowedOverride() const;
        void AddStationOverrideSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfStationOverrideSources = sizeof( StationOverrideSources );
        // Due to the way GearboxInput Sources need to be 'Targeted', there is no 'AddAllOptionalSources()'
        // function for the OperatingPosition Model

        Source<HamJet::Types::HJTypes::ButtonState>& OnOffPort();
        Source<HamJet::Types::HJTypes::ButtonState>& OnOffStarboard();
        Source<HamJet::Types::HJTypes::ButtonState>& OnOffAll();
        Source<HamJet::Types::HJTypes::ButtonState>& ZeroSpeed();
        Source<HamJet::Types::HJTypes::ButtonState>& Idle();
        Source<HamJet::Types::HJTypes::ButtonState>& RPMIncrement();
        Source<HamJet::Types::HJTypes::ButtonState>& RPMDecrement();
        Source<HamJet::Types::HJTypes::ButtonState>& SteeringIncrement();
        Source<HamJet::Types::HJTypes::ButtonState>& SteeringDecrement();
        Source<HamJet::Types::HJTypes::ButtonState>& ReverseIncrement();
        Source<HamJet::Types::HJTypes::ButtonState>& ReverseDecrement();
        void AddRemoteBackupInputSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfRemoteBackupInputSources = sizeof( RemoteBackupInputSources );

        // Due to the way GearboxInput Sources need to be 'Targeted', there is no 'AddAllOptionalSources()' function for
        // the OperatorHMI System Function
        // static const uint32_t SizeOfAllOptionalSources


        // Model
        void SetParent( OperatingPosition& parent ) { _pparentOperatingPosition = &(parent); }

        OperatingPosition* ParentOperatingPosition() const { return _pparentOperatingPosition; }
        ControlStation* ParentControlStation() const;
        void AddToModel( SystemModel& model);
        Area* ParentArea() override;

        // Source Updaters - Update Sources by processing incoming messages
        // ALL must be 'static' so they are removed if not used!

        /// DEPRECATED: Remaining in place for FPH branch in lieu of merging the Content change.
        /// To be removed once the Content change is merged.
        /// Update RemoteGearboxInput and/or HybridInput Sources by processing RemoteButtonInput messages
        /// (expected from SDUConsole Nodes)
        static void UpdateRemoteButtonInput( const HamJet::Protocols::AVX3Protocol::RemoteButtonInput& message,
                                              AVX3::Node* psourceNode, uint8_t sourceNetwork );

        /// Update AlarmAcknowledgement Sources by processing AlarmAcknowledge messages
        /// (expected from SDUConsole AND SDUDisplay Nodes)
        static void UpdateAlarmAcknowledgement( const HamJet::Protocols::AVX3Protocol::AlarmAcknowledge& message,
                                                AVX3::Node* psourceNode, uint8_t sourceNetwork );

        /// Update StationOverride Sources by processing StationOverride messages
        /// (expected from XCIUControlInterface Nodes)
        /// NOTE that there is no 'Updated' Trigger for any Station Override Sources. They are expected to only be read on-demand as-required.
        static void UpdateStationOverrides( const HamJet::Protocols::AVX3Protocol::StationOverrides& message,
                                            AVX3::Node* psourceNode, uint8_t sourceNetwork );

        /// Update RemoteBackupButtonInput-related Sources by processing RemoteBackupButtonInput messages
        /// (expected from SDUDisplay Nodes)
        static void UpdateRemoteBackupInputSources( const HamJet::Protocols::AVX3Protocol::RemoteBackupButtonInput& message,
                                                    AVX3::Node* psourceNode, uint8_t sourceNetwork );

        /// Update Gearbox button Input Sources by processing OperatorHMIButtonInput messages
        /// (expected from SDUConsole Nodes)
        static void UpdateOperatorHMIButtonInput( const HamJet::Protocols::AVX3Protocol::OperatorHMIButtonInput& message,
                                                  AVX3::Node* psourceNode, uint8_t sourceNetwork );

        /// Update Hybrid button Input Sources by processing HybridButtonInput messages
        /// (expected from SDUConsole Nodes)
        static void UpdateHybridButtonInput( const HamJet::Protocols::AVX3Protocol::HybridButtonInput& message,
                                             AVX3::Node* psourceNode, uint8_t sourceNetwork );

        /// Update Electric And Hybrid button Input Sources by processing ElectricAndHybridButtonInput messages
        /// (expected from SDUDisplay and/or XCIUControlInterface Nodes)
        static void UpdateElectricAndHybridButtonInput( const HamJet::Protocols::AVX3Protocol::ElectricAndHybridButtonInput& message,
                                                        AVX3::Node* psourceNode, uint8_t sourceNetwork );

        /// Update Alarm Reset related Sources by processing AlarmReset messages
        /// (expected from XCIUControlInterface Nodes - and maybe SDUDisplay one day?)
        static void UpdateAlarmReset( const HamJet::Protocols::AVX3Protocol::AlarmReset& message,
                                      AVX3::Node* psourceNode, uint8_t sourceNetwork );

    private:

        // Triggers

        /// Indicates, to any handlers, that remote gearbox buttons have been updated,
        /// or have been 'Ticked'
        ///
        /// @attribute Trigger(RemoteGearboxInputUpdated, Function)
        ///
        static void RemoteGearboxInputUpdated( OperatorHMI& operatorHMI, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the SDU Console's hybrid buttons have been updated,
        /// or have been 'Ticked'
        ///
        /// @attribute Trigger(HybridConsoleInputUpdated, Function)
        ///
        static void HybridConsoleInputUpdated( OperatorHMI& operatorHMI, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that hybrid buttons have been updated,
        /// or have been 'Ticked'
        ///
        /// @attribute Trigger(HybridInputUpdated, Function)
        ///
        static void HybridInputUpdated( OperatorHMI& operatorHMI, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that electrical system control buttons have been updated,
        /// or have been 'Ticked'
        ///
        /// @attribute Trigger(ElectricalSystemControlInputUpdated, Function)
        ///
        static void ElectricalSystemControlInputUpdated( OperatorHMI& operatorHMI, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the Alarm Acknowledgement source has been updated,
        /// or has been 'Ticked'
        ///
        /// @attribute Trigger(AlarmAcknowledgementUpdated, Function)
        ///
        static void AlarmAcknowledgementUpdated( OperatorHMI& operatorHMI, const SourceEvents& eventFlags );

        //
        // NOTE that there is no 'Updated' Trigger for any Station Override Sources. They are expected to only be read on-demand as-required.
        //

        /// Indicates, to any handlers, that the Remote Backup Input button sources have been updated,
        /// or have been 'Ticked'
        ///
        /// @attribute Trigger(RemoteBackupInputsUpdated, Function)
        ///
        static void RemoteBackupInputsUpdated( OperatorHMI& operatorHMI, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the Alarm Reset sources have been updated,
        /// or have been 'Ticked'
        ///
        /// @attribute Trigger(AlarmResetUpdated, Function)
        ///
        static void AlarmResetUpdated( OperatorHMI& operatorHMI, const SourceEvents& eventFlags );

        // Properties
        // None Extra

        // Sources
        LocationTargetedButtonAutoSource* _pgearboxInputs[MaximumGearboxInputs];

        AVX3PotentialSourceData _hybridInputSourcesGroupData;

        // We have two sets of input sources for Parallel Hybrid mode inputs. One originates from the SDU soft buttons,
        // and is sent by the SDU Console nodes. The other comes from either the mode selection menu on the SDU Display,
        // or the EHDU, so will be sent by either the SDUDisplay node or the XCIUControlInterface.
        ParallelHybridConsoleInputSources* _pparallelHybridConsoleInputSources;
        ParallelHybridInputSources* _pparallelHybridInputSources;

        SeriesHybridInputSources* _pseriesHybridInputSources;

        AVX3PotentialSourceData _electricalSystemControlInputSourcesGroupData;
        ElectricalSystemControlInputSources* _pelectricalSystemControlInputSources;

        AVX3PotentialSourceData _alarmResetSourcesGroupData;
        AlarmResetSources* _palarmResetSources;

        AVX3PotentialSourceData _stationOverrideGroupData;
        StationOverrideSources* _pstationOverrideSources;

        AVX3PotentialSourceData _remoteBackupInputGroupData;
        RemoteBackupInputSources* _premoteBackupInputSources;

        // These Sources are mandatory - no need to Add them...
        AutoSource<uint64_t> _alarmAcknowledgement;

        // Model
        OperatingPosition* _pparentOperatingPosition;

};

}
// namespace HamJet::Models::SystemModels::AVX3
