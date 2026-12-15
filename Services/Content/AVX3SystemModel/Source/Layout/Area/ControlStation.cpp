/// A Control Station in the System Model - Will be linked to an Area.
/// Has Lists of OperatingPositions, BackupControlSets, and SupportInterfaces; and is not bound
/// to any Unit.
/// It also has a list of SharedGearboxInputs which are each bound to their own PCU.
///
/// @file ControlStation.cpp
/// @date 16/06/2016
///

//Includes
#include "AVX3SystemModel/Layout/Area/ControlStation.h"
#include "AVX3SystemModel/Layout/Area/Area.h"
#include "AVX3SystemModel/SystemModel.h"

using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types;


// Types
namespace HamJet::Models::SystemModels::AVX3
{

    ControlStation::ControlStation( bool isExternal /*=false*/ ) :
        IsExternal( isExternal ),
        _index( HJTypes::ControlStationIndex::None ),
        _globalIndex( GlobalControlStationIndexNone ),
        _autopilotAllowed( false ),
        _ignoreLock( false ),
        _dpxAllowedFlags(),
        _name( HJTypes::ControlStationName::Unknown ),
        _isInControl( false ),
        _operatingPositionInControlIndex( HJTypes::OperatingPositionIndex::None ),
        _pparent( nullptr )
    { }

    void ControlStation::Tick()
    {
        // Tick ControlStation Source Owners
        TickAll( _sharedGearboxInputs );
        TickAll( _operatingPositions );
        TickAll( _backupControlSets );
        TickAll( _fireFightingControlSets );
        TickAll( _supportInterfaces );
    }

    bool ControlStation::Host( IVisitor<IModelItem&>& visitor )
    {
        bool keepHosting = true;

        // Visit ControlStation sources
        HostInAll( _sharedGearboxInputs, visitor, keepHosting );
        HostInAll( _operatingPositions, visitor, keepHosting );
        HostInAll( _backupControlSets, visitor, keepHosting );
        HostInAll( _fireFightingControlSets, visitor, keepHosting );
        HostInAll( _supportInterfaces, visitor, keepHosting );

        return keepHosting;
    }

    HJTypes::AreaIndex ControlStation::AreaIndex() const
    {
        return ( _pparent != nullptr ) ? _pparent->Index()
                                       : HJTypes::AreaIndex::None;
    }

    bool ControlStation::AutopilotAllowed() const
    {
        // Only allow overrides:
        // - IF The Station is In-Control
        // - FROM the In-Control Operating Position (IF it exists AND has an Operator HMI attached)
        // - IF the Source for ANY External Operating Position is current and valid and not "Not Fitted"
        //   ("Not Fitted" means "No Override" - i.e. use the original value from Binding)
        // Only need to check the External OperatorHMIs as these are the only ones that ever provide Station Overrides (for now...)
        // PENDING: Dual SDU Support: Perhaps the OperatorHMI should be constrained by Role to enforce this?
        // Otherwise we return the original value from Binding
        if ( _isInControl )
        {
            if ( auto* pinControlOperatingPosition = _operatingPositions.ItemIfExists( _operatingPositionInControlIndex );
                 pinControlOperatingPosition != nullptr )
            {
                if ( const auto* poperatorHMI = pinControlOperatingPosition->OperatorHMIWithRole( AVX3Types::OperatorHMIRole::External );
                     poperatorHMI != nullptr )
                {
                    auto autopilotEnable = poperatorHMI->AutopilotIsAllowedOverride().Value( HJTypes::Discrete::Error );
                    if ( IsValid( autopilotEnable ) && (autopilotEnable != HJTypes::Discrete::NotFitted) )
                    {
                        return ( autopilotEnable == HJTypes::Discrete::On );
                    }
                }
            }
        }
        // Return the original value set at Binding
        return _autopilotAllowed;
    }


    void ControlStation::SetParentArea( Area& parent )
    {
        _pparent = &( parent );
        _index = parent.ControlStations().Count();
        parent.ControlStations().Add( *this );
        // Make sure we're only adding it ONCE...
        if ( _globalIndex == GlobalControlStationIndexNone )
        {
            _globalIndex = parent.ParentSystem()->ControlStations().Count();
            parent.ParentSystem()->ControlStations().Add( *this );
        }
    }

}
// namespace HamJet::Models::SystemModels::AVX3
