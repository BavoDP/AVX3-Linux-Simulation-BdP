/// The User HMI Bound to an SDU.
/// Not specifically attached to any System Function, it is up to derived classes to do that.
/// Owns Sources for Clearing Electrical Faults (Optional), and Illumination Control.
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
    class Area;
    class OperatingPosition;
    class SystemModel;

    class UserHMI : public SystemFunction
    {
    public:
        UserHMI();

        /// @see ISystemFunction::Tick()
        void Tick() override;

        /// Source Owners must host Visitors of IModelItem& for all of the Sources
        /// and other Source Owners they own.
        /// @see ISystemFunction::IHost::Host()
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;

        // Properties
        // Note that this index is "global" among ALL Types of UserHMIs
        uint_fast8_t GlobalIndex() const { return _globalIndex; }

        // This Source is mandatory - no need to add it (if you don't want it, why have this SourceOwner???)
        Source<HamJet::Types::HJTypes::IncDec>& IlluminationInput() { return _illuminationInput; }

        // Model
        // Must be provided by derived classes.
        virtual Area* ParentArea() = 0;

        // Source Updaters - Update Sources by processing incoming messages
        // ALL must be 'static' so they are removed if not used!

        /// Update IlluminationInput Sources by processing IlluminationInput messages
        /// (expected from SDUConsole Nodes)
        static void UpdateIlluminationInput( const HamJet::Protocols::AVX3Protocol::IlluminationInput& message,
                                                AVX3::Node* psourceNode, uint8_t sourceNetwork );

    protected:
        /// Should be explicitly called by deriving classes
        /// Returns true if it added, false if it has already been added.
        bool AddToModel( SystemModel& model );

    private:
        // Triggers

        /// Indicates, to any handlers, that the Illumination Input source has been updated,
        /// or has been 'Ticked'
        ///
        /// @attribute Trigger(IlluminationInputUpdated, Function)
        ///
        static void IlluminationInputUpdated( UserHMI& userHMI, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the CLear Electrical System Faults Sequence source has been updated,
        /// or has been 'Ticked'
        ///
        /// @attribute Trigger(ClearElectricalSystemFaultsInputUpdated, Function)
        ///
        static void ClearElectricalSystemFaultsInputUpdated( UserHMI& userHMI, const SourceEvents& eventFlags );

        // Helper functions
        static UserHMI* GetUserHMI( AVX3::Node* psourceNode );

        // Properties
        uint8_t _globalIndex;

        // These Sources are mandatory - no need to Add them...
        AutoSource<HamJet::Types::HJTypes::IncDec> _illuminationInput;

        // Model
        // None yet... Must be provided by derived classes.

    };

}
