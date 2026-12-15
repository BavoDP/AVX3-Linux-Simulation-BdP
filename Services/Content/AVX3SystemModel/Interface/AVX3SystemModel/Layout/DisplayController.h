/// DisplayController.
/// Owns Sources for Display Control; and is bound to a SDU.
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/Source/AutoSource.h"
#include "AVX3Protocol/Protocol.h"
#include "HamRTime/Memory/Heap.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    // Forward declaration of classes referenced by this class
    class Node;
    class SystemModel;


    /// Collection of Display Button State related Sources
    /// Grouped together so they can be added or left out as a group
    struct DisplayButtonStateSources
    {
        DisplayButtonStateSources( AVX3PotentialSourceData& groupedSourceData );

        GroupedAutoSource<HamJet::Types::HJTypes::ButtonState> NavUpInput;
        GroupedAutoSource<HamJet::Types::HJTypes::ButtonState> NavDownInput;
        GroupedAutoSource<HamJet::Types::HJTypes::ButtonState> NavSelectInput;
        GroupedAutoSource<HamJet::Types::HJTypes::ButtonState> AlarmAckOrSilenceInput;
        GroupedAutoSource<HamJet::Types::HJTypes::ButtonState> SoftButtonInputs[HamJet::Protocols::AVX3Protocol::RemoteButtonInput::BoundButtonCapacity];
    };

    /// Collection of Display Button Availability related Sources
    /// Grouped together so they can be added or left out as a group
    struct DisplayButtonAvailabilitySources
    {
        DisplayButtonAvailabilitySources( AVX3PotentialSourceData& groupedSourceData );

        GroupedAutoSource<HamJet::Types::HJTypes::Discrete> NavUpAvailability;
        GroupedAutoSource<HamJet::Types::HJTypes::Discrete> NavDownAvailability;
        GroupedAutoSource<HamJet::Types::HJTypes::Discrete> NavSelectAvailability;
        GroupedAutoSource<HamJet::Types::HJTypes::Discrete> SoftButtonAvailability[HamJet::Protocols::AVX3Protocol::RemoteButtonInput::BoundButtonCapacity];
    };

    /// DisplayController.
    /// Owns Sources for Display Control, and is bound to a SDU by Unit GUID.
    /// Can only be bound in the System model of an SDU to its local counterparts.
    ///
    class DisplayController : public LocalFunction
    {
    public:
        DisplayController();

        /// @see ISystemFunction::Tick()
        void Tick() override;

        /// Source Owners must host Visitors of IModelItem& for all of the Sources
        /// and other Source Owners they own.
        /// @see ISystemFunction::IHost::Host()
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;


        // Properties
        static const uint32_t SoftButtonCount = HamJet::Protocols::AVX3Protocol::RemoteButtonInput::BoundButtonCapacity;

        // Sources
        // Button Input Sources
        Source<HamJet::Types::HJTypes::ButtonState>& NavUpInput();
        Source<HamJet::Types::HJTypes::ButtonState>& NavDownInput();
        Source<HamJet::Types::HJTypes::ButtonState>& NavSelectInput();
        Source<HamJet::Types::HJTypes::ButtonState>& AlarmAckOrSilenceInput();
        // NOTE: SoftButtonInput Source function will _TRACE_ASSERT_ if index is invalid!
        Source<HamJet::Types::HJTypes::ButtonState>& SoftButtonInput( uint32_t index );
        void AddButtonInputSources( HamJet::RTE::Memory::Heap& sourceHeap );
        bool ButtonStateSourcesExist() { return ( _pbuttonStateSources != nullptr ); };
        static const uint32_t SizeOfButtonInputSources = sizeof( DisplayButtonStateSources );

        // Button Availability Sources
        Source<HamJet::Types::HJTypes::Discrete>& NavUpAvailability();
        Source<HamJet::Types::HJTypes::Discrete>& NavDownAvailability();
        Source<HamJet::Types::HJTypes::Discrete>& NavSelectAvailability();
        // NOTE: SoftButtonAvailability Source function will _TRACE_ASSERT_ if index is invalid!
        Source<HamJet::Types::HJTypes::Discrete>& SoftButtonAvailability( uint32_t index );
        void AddButtonAvailabilitySources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfButtonAvailabilitySources = sizeof( DisplayButtonAvailabilitySources );

        void AddAllOptionalSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfAllOptionalSources =
                SizeOfButtonInputSources + SizeOfButtonAvailabilitySources;

        // Model
        void SetParentSystem( SystemModel& parentSystem );
        SystemModel* ParentSystem() const { return _pparentSystem; }


        // Source Updaters - Update Sources by processing incoming messages
        // ALL must be 'static' so they are removed if not used!

        /// Update DisplayButtonInputs Sources by processing OperatorHMIButtonInput messages
        /// (expected from SDUConsole Nodes)
        static void UpdateDisplayButtonInputs( const HamJet::Protocols::AVX3Protocol::OperatorHMIButtonInput& message,
                                               AVX3::Node* psourceNode, uint8_t sourceNetwork );

        /// Update DisplayButtonInputs Sources by processing HybridButtonInput messages
        /// (expected from SDUConsole Nodes)
        static void UpdateDisplayButtonInputs( const HamJet::Protocols::AVX3Protocol::HybridButtonInput& message,
                                               AVX3::Node* psourceNode, uint8_t sourceNetwork );

        /// Update DisplayButtonAvailability Sources by processing SDUDisplayStatus messages
        /// (expected from SDUDisplay Nodes)
        static void UpdateDisplayButtonAvailability( const HamJet::Protocols::AVX3Protocol::SDUDisplayStatus& message,
                AVX3::Node* psourceNode, uint8_t sourceNetwork );

    private:
        // Triggers

        /// @attribute Trigger(DisplayButtonInputsUpdated, Function)
        ///
        static void DisplayButtonInputsUpdated( DisplayController& displayController, const SourceEvents& eventFlags );

        /// @attribute Trigger(DisplayButtonAvailabilityUpdated, Function)
        ///
        static void DisplayButtonAvailabilityUpdated( DisplayController& displayController, const SourceEvents& eventFlags );

        /// Helper function
        ///
        static void UpdateButtonInputs( HamJet::Types::HJTypes::ButtonState upButton, HamJet::Types::HJTypes::ButtonState downButton,
                                        HamJet::Types::HJTypes::ButtonState selectButton, HamJet::Types::HJTypes::ButtonState alarmButton,
                                        const HamJet::Types::HJTypes::ButtonState( &softButton )[HamJet::Protocols::AVX3Protocol::RemoteButtonInput::BoundButtonCapacity],
                                        AVX3::Node* psourceNode, uint8_t sourceNetwork );

        // Properties
        // -- None --

        // Sources
        AVX3PotentialSourceData _buttonStateGroupData;
        DisplayButtonStateSources* _pbuttonStateSources;
        AVX3PotentialSourceData _availabilityGroupData;
        DisplayButtonAvailabilitySources* _pbuttonAvailabilitySources;

        // Model
        SystemModel* _pparentSystem;

    };

}
