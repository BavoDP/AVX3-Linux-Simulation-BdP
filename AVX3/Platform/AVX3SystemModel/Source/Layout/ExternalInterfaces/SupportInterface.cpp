/// A Support Interface in the System Model - Will be linked to a Control Station.
/// Owns a Source for a Wi-Fi Access Point; and is bound to a SDU.
///

// Includes
#include "AVX3SystemModel/Layout/ExternalInterfaces/SupportInterface.h"
#include "AVX3SystemModel/Layout/Area/ControlStation.h"
#include "AVX3SystemModel/Layout/Area/EngineeringStation.h"
#include "AVX3SystemModel/Caster.h"

using namespace HamJet::Models::System;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types::AVX3Types;


// Functions
namespace HamJet {
namespace Models {
namespace SystemModels {
namespace AVX3
{

    SupportInterface::SupportInterface() :
        _wifiAccessPoint( DiagnosticCode::WifiAccessPoint ),
        _pparentControlStation( nullptr ),
        _pparentEngineeringStation( nullptr )
    { }

    void SupportInterface::Tick()
    {
        // Tick SupportInterface sources
        SourceEvents eventFlags;
        _wifiAccessPoint.Tick( eventFlags );
        // NOTE: There was no 'Updated' call for this in the previous implementation...
        PullUpdatedTriggerIfRelevant<SupportInterface>( WifiAccessPointUpdated, *this, eventFlags );
    }

    bool SupportInterface::Host( IVisitor<IModelItem&>& visitor )
    {
        bool keepHosting = true;

        // Visit SupportInterface sources
        keepHosting = visitor.Visit( _wifiAccessPoint );

        return keepHosting;
    }

    void SupportInterface::SetParent( ControlStation& parent )
    {
        _DEBUG_ASSERT_( _pparentEngineeringStation == nullptr );
        if ( _pparentEngineeringStation == nullptr )
        {
            _pparentControlStation = &( parent );
            parent.SupportInterfaces().Add( *this );
        }
    }

    void SupportInterface::SetParent( EngineeringStation& parent )
    {

        _DEBUG_ASSERT_( _pparentControlStation == nullptr );
        if ( _pparentControlStation == nullptr )
        {
            _pparentEngineeringStation = &( parent );
        }
    }

    // Source Updaters - Update Sources by processing incoming messages

    void SupportInterface::UpdateWifiAccessPoint( const SDUDisplayStatus& message,
                                                  AVX3::Node* psourceNode, uint8_t sourceNetwork )
    {
        auto* psourceOwner = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().SupportInterface()
                                                        : nullptr;
        if ( psourceOwner != nullptr )
        {
            // No Leaders for SDU Display - process ALL Updates...
            // Update Sources (using the message Network Reference as Source 'Identifier')
            SourceEvents eventFlags;

            psourceOwner->_wifiAccessPoint.Update( message.WifiAccessPoint, sourceNetwork, eventFlags );
            // Notify users of potential changes
            PullUpdatedTriggerIfRelevant<SupportInterface>( WifiAccessPointUpdated, *psourceOwner, eventFlags );
        }
    }

}
}
}
}
// namespace HamJet::Models::SystemModels::AVX3
