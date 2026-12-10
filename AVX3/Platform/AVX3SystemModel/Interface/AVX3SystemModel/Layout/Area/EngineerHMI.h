/// The User HMI attached to an Engineering Station in the System Model - Bound to an SDU.
/// Does not currently contain anything extra than a UserHMI, except the association with an Engineering Station.
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/Area/UserHMI.h"
#include "AVX3Protocol/Protocol.h"
#include "HamRTime/Memory/Heap.h"


// Types
namespace HamJet {
namespace Models {
namespace SystemModels {
namespace AVX3
{
    // Forward declaration of classes referenced by this class
    class Node;
    class EngineeringStation;
    class SystemModel;

    class EngineerHMI : public UserHMI
    {
    public:
        EngineerHMI();

        // Properties
        // None Extra

        // Sources
        // None Extra

        // Model
        void SetParent( EngineeringStation& parent ) { _pparent = &( parent ); }
        EngineeringStation* Parent() const { return _pparent; }
        void AddToModel( SystemModel& model );
        Area* ParentArea() override;

    private:
        // Properties
        // None Extra

        // Sources
        // None Extra

        // Model
        EngineeringStation* _pparent;

    };

}
}
}
}
// namespace HamJet::Models::SystemModels::AVX3
