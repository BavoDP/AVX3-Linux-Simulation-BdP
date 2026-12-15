/// An Operating Position in the System Model - Will be linked to a Control Station.
/// Has Lists of RemoteControlSets.
/// Can also serve as a parent for the Operator HMI Source Owner.
///

// Includes
#include "AVX3SystemModel/Layout/Area/OperatingPosition.h"
#include "AVX3SystemModel/SystemModel.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::RTE::Patterns;

// Functions
namespace
{
    bool RoleMatches( const HamJet::Models::SystemModels::AVX3::OperatorHMI& operatorHMI,
                      const HamJet::Types::AVX3Types::OperatorHMIRole& role )
    {
        return ( operatorHMI.Role == role );
    }
}

namespace HamJet::Models::SystemModels::AVX3
{

    OperatingPosition::OperatingPosition() :
        _index( HamJet::Types::HJTypes::OperatingPositionIndex::None ),
        _pparent( nullptr ),
        _nstandardControlSets( 0 ),
        _nthreeAxisControlSets( 0 ),
        _ntargetedControlSets( 0 ),
        _nnavigationControlSets( 0 ),
        _fifiIsAllowed( false ),
        _associatedOperatorHMIIsFitted( false ),
        _passociatedOperatorHMI( nullptr )
    { }


    void OperatingPosition::Tick()
    {
        TickAll( _operatorHMIs );
        TickAll( _remoteControlSets );
        TickAll( _notificationIndicators );

        if ( _passociatedOperatorHMI != nullptr )
        {
            _passociatedOperatorHMI->Tick();
        }
    }

    bool OperatingPosition::Host( IVisitor<IModelItem&>& visitor )
    {
        // Visit OperatorHMI sources (if they exist)
        bool keepHosting = true;
        HostInAll( _operatorHMIs, visitor, keepHosting );
        HostInAll( _remoteControlSets, visitor, keepHosting );
        HostInAll( _notificationIndicators, visitor, keepHosting );

        if ( _passociatedOperatorHMI != nullptr )
        {
            keepHosting = keepHosting && _passociatedOperatorHMI->Host( visitor );
        }

        return keepHosting;
    }

    void OperatingPosition::AddOperatorHMI( OperatorHMI& operatorHMI )
    {
        if ( _operatorHMIs.Add( operatorHMI ) )
        {
            operatorHMI.SetParent( *this );
        }
    }

    void OperatingPosition::AddNotificationIndicator( NotificationIndicator& notificationIndicator )
    {
        if ( _notificationIndicators.Add( notificationIndicator ) )
        {
            notificationIndicator.SetParent( *this );
        }
    }

    void OperatingPosition::SetParentControlStation( ControlStation& parent )
    {
        _pparent = &( parent );
        _index = parent.OperatingPositions().Count();
        parent.OperatingPositions().Add( *this );
        for ( const auto& operatorHMI : _operatorHMIs )
        {
            operatorHMI.Item().AddToModel( *( parent.ParentArea()->ParentSystem() ) );
        }
        for ( const auto& notificationIndicator : _notificationIndicators )
        {
            notificationIndicator.Item().AddToModel( *( parent.ParentArea()->ParentSystem() ) );
        }

        if ( _passociatedOperatorHMI != nullptr )
        {
            _passociatedOperatorHMI->AddToModel( *( parent.ParentArea()->ParentSystem() ) );
        }
    }

    void OperatingPosition::AddStandardControlSet( StandardControlSet& controlSet )
    {
        _DEBUG_ASSERT_( _nthreeAxisControlSets == 0 );
        if ( _remoteControlSets.Add( controlSet ) )
        {
            _nstandardControlSets++;
        }
    }

    void OperatingPosition::AddThreeAxisControlSet( ThreeAxisControlSet& controlSet )
    {
        if ( _remoteControlSets.Add( controlSet ) )
        {
            _nthreeAxisControlSets++;
        }
    }

    void OperatingPosition::AddTargetedControlSet( TargetedControlSet& controlSet )
    {
        if ( _remoteControlSets.Add( controlSet ) )
        {
            _ntargetedControlSets++;
        }
    }

    void OperatingPosition::AddNavigationControlSet( NavigationControlSet& controlSet )
    {
        if ( _remoteControlSets.Add( controlSet ) )
        {
            _nnavigationControlSets++;
        }
    }


    const OperatorHMI* OperatingPosition::OperatorHMIWithRole( HamJet::Types::AVX3Types::OperatorHMIRole role ) const
    {
        return _operatorHMIs.Find( RoleMatches, role );
    }
}
