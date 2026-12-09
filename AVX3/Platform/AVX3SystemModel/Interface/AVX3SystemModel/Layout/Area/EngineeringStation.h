/// An Engineering Station in the System Model - Will be linked to an Area.
/// Has Lists of EngineerHMIs and SupportInterfaces, and is not bound to any Unit.
///

#pragma once

// Includes
#include "HJTypes/Types.h"
#include "AVX3SystemModel/SystemConstraints.h"
#include "AVX3SystemModel/Layout/ExternalInterfaces/SupportInterface.h"
#include "AVX3SystemModel/Layout/Area/EngineerHMI.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    // Forward declaration of classes referenced by this class
    class Area;

    class EngineeringStation : public ISystemFunction
    {
    public:
        EngineeringStation();

        /// @see ISystemFunction::Tick()
        void Tick() override;

        /// Source Owners must host Visitors of IModelItem& for all of the Sources
        /// and other Source Owners they own.
        /// @see ISystemFunction::IHost::Host()
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;

        /// Abstract Source Owner - not directly bound to any Unit.
        /// @see ISystemFunction::BoundUnit
        const Unit* BoundUnit() const override { return nullptr; }


        // Properties
        HamJet::Types::HJTypes::EngineeringStationIndex Index() const { return _index; }
        using GlobalEngineeringStationIndex = uint_fast8_t;
        static constexpr GlobalEngineeringStationIndex GlobalEngineeringStationIndexNone = UINT8_MAX;
        GlobalEngineeringStationIndex GlobalIndex() const { return _globalIndex; }

        void SetRole( HamJet::Types::HJTypes::EngineeringStationRole role ) { _role = role; }
        HamJet::Types::HJTypes::EngineeringStationRole Role() const { return _role; }

        // State
        // -- None --

        // Sources
        // NO Sources...

        // Model
        void SetParentArea( Area& parent );
        Area* ParentArea() const { return _pparent; }

        void LinkSourceOwner( AVX3::SupportInterface& supportInterface );
        AVX3::SupportInterface* SupportInterface() { return _psupportInterface; }

        void LinkSourceOwner( AVX3::EngineerHMI& engineerHMI );
        AVX3::EngineerHMI* EngineerHMI() { return _pengineerHMI; }

    private:
        // Triggers
        // -- None --

        // Properties
        HamJet::Types::HJTypes::EngineeringStationIndex _index;
        uint8_t _globalIndex;

        HamJet::Types::HJTypes::EngineeringStationRole _role;

        // State
        // -- None --

        // Sources
        // NO Sources...

        // Model
        Area* _pparent;

        AVX3::SupportInterface* _psupportInterface;
        AVX3::EngineerHMI* _pengineerHMI;

    };

}
