/// Propulsion-Line I/O Expander.
/// Owns Sources for the I/O Expander interface, and is linked to a PropulsionLine ( which is bound to a Propulsion Control Unit
/// or Combined Control Unit ) and will be bound to its own PCXU.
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
    class PropulsionLine;

    /// Propulsion-Line I/O Expander.
    /// Owns Sources for the I/O Expander interface, and is linked to a PropulsionLine ( which is bound to a Propulsion Control Unit
    /// or Combined Control Unit ) and will be bound to its own PCXU.
    ///
    class IOExpander : public SystemFunction
    {
    public:
        IOExpander();

        /// @see ISystemFunction::Tick()
        void Tick() override;

        /// Source Owners must host Visitors of IModelItem& for all of the Sources
        /// and other Source Owners they own.
        /// @see ISystemFunction::IHost::Host()
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;


        // Properties
        // -- None --

        // Sources
        static constexpr uint32_t NumOfDigitalInputs = HamJet::Protocols::AVX3Protocol::PropulsionLineExtendedDigitalInput::InputIsActiveCapacity;
        const Source<HamJet::Types::HJTypes::Discrete>& DigitalInputIsActive( uint_fast8_t index ) const;

        static constexpr uint32_t NumOfAnalogInputs = HamJet::Protocols::AVX3Protocol::PropulsionLineExtendedAnalogInput::InputsCapacity;
        const Source<HamJet::Types::HJTypes::Signal>& AnalogInput( uint_fast8_t index ) const;

        // Model
        void SetParent( PropulsionLine& parent ) { _pparent = &( parent ); }
        PropulsionLine* Parent() const { return _pparent; }


        // Source Updaters - Update Sources by processing incoming messages
        // ALL must be 'static' so they are removed if not used!

        /// Update Sources by processing PropulsionLineExtendedDigitalInput messages
        /// (expected from PCXUInputOutput Nodes)
        static void Update( const HamJet::Protocols::AVX3Protocol::PropulsionLineExtendedDigitalInput & message,
                            AVX3::Node* psourceNode, uint8_t sourceNetwork );

        /// Update Sources by processing PropulsionLineExtendedAnalogInput messages
        /// (expected from PCXUInputOutput Nodes)
        static void Update( const HamJet::Protocols::AVX3Protocol::PropulsionLineExtendedAnalogInput& message,
                            AVX3::Node* psourceNode, uint8_t sourceNetwork );

    private:
        // Triggers

        /// Indicates, to any handlers, that the Extended Digital Input sources have been updated, or have been 'Ticked'
        ///
        /// @attribute Trigger(ExtendedDigitalInputUpdated, Function)
        ///
        static void ExtendedDigitalInputUpdated( IOExpander& owner, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the Extended Analog Input sources have been updated, or have been 'Ticked'
        ///
        /// @attribute Trigger(ExtendedAnalogInputUpdated, Function)
        ///
        static void ExtendedAnalogInputUpdated( IOExpander& owner, const SourceEvents& eventFlags );


        // Properties
        // -- None --

        // Sources
        // These Sources are mandatory - no need to Add them...
        AVX3PotentialSourceData _digitalInputGroupData;
        GroupedAutoSource<HamJet::Types::HJTypes::Discrete> _digitalInputIsActive[NumOfDigitalInputs];

        AVX3PotentialSourceData _analogInputGroupData;
        GroupedAutoSource<HamJet::Types::HJTypes::Signal> _analogInputs[NumOfAnalogInputs];

        // Model
        PropulsionLine* _pparent;

    };

}
// namespace HamJet::Models::SystemModels::AVX3
