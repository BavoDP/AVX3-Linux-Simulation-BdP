/// An Area in the System Model.
/// Has a List of ControlStations; and is not bound to any Unit.
///

#pragma once

// Includes
#include "HamRTime/Collections/Vector.h"

#include "AVX3SystemModel/SystemConstraints.h"
#include "AVX3SystemModel/Layout/Area/ControlStation.h"
#include "AVX3SystemModel/Layout/Area/EngineeringStation.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    // Forward declaration of classes referenced by this class
    class SystemModel;


    /// An Area in the System Model.
    /// Has a List of ControlStations, and is not bound to any Unit.
    ///
    class Area : public ISystemFunction
    {
    public:
        Area();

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
        HamJet::Types::HJTypes::AreaIndex Index() const { return _index; }

        // Sources
        // NO Sources...

        // Model
        void SetParentSystem( SystemModel& parentSystem );
        SystemModel* ParentSystem() { return _pparentSystem; }
        const SystemModel* ParentSystem() const { return _pparentSystem; }

        using ControlStationVector = HamJet::RTE::Collections::ReferenceVector<ControlStation, SystemConstraints::MaximumControlStationsPerArea>;
        ControlStationVector& ControlStations() { return _controlStations; }
        const ControlStationVector& ControlStations() const { return _controlStations; }

        using EngineeringStationVector = HamJet::RTE::Collections::ReferenceVector<EngineeringStation, SystemConstraints::MaximumEngineeringStationsPerArea>;
        EngineeringStationVector& EngineeringStations() { return _engineeringStations; }

    private:
        // Properties
        HamJet::Types::HJTypes::AreaIndex _index;

        // Sources
        // NO Sources...

        // Model
        SystemModel* _pparentSystem;

        ControlStationVector _controlStations;
        EngineeringStationVector _engineeringStations;

    };

}
// namespace HamJet::Models::SystemModels::AVX3
