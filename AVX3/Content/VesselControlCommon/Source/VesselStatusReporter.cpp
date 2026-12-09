/// A class to periodically report the Vessel Status
///

// Includes
#include "VesselStatusReporter.h"
#include "VesselControlParameters.h"

#include "RateLimitedSender.h"
#include "Node.h"
#include "SystemModelManager.h"
#include "LeadershipManager.h"
#include "OperatingConditionManager.h"

#include "AVX3NodeDataStore/NodeDataManager.h"
#include "AVX3SystemModel/Caster.h"

using namespace AVX3;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types::AVX3Types;
using HamJet::Protocols::AVX3Protocol::VesselStatus;
using HamJet::Types::AVX3Types::RegistrationStatus;
using HamJet::Repositories::System::AVX3Node::NodeDataManager;


// Local Data
bool VesselStatusReporter::_registrationIsRequired( false );


// Class Implementation
bool VesselStatusReporter::RegistrationIsRequired()
{
    return _registrationIsRequired;
}

void VesselStatusReporter::SendVesselStatus()
{
    if ( !OperatingConditionManager::IsOperational() )
    {
        return;
    }

    // Leave as Unknown if no Node Record exists.
    VesselStatus message( RegistrationStatus::Unknown );
    _registrationIsRequired = false;

    if ( AVX3::Node::NodeRecordExists() )
    {
        if ( DEPRECATEDVesselControlParameters::IsExemptFromRegistration() )
        {
            message.RegistrationStatus = RegistrationStatus::NotFitted;
        }
        else if ( NodeDataManager::RegistrationIsRequired() )
        {
            message.RegistrationStatus = NodeDataManager::CumulativeRegistrationUpdateDataIsAvailable() ?
                                         RegistrationStatus::UpdateRequired :
                                         RegistrationStatus::RegistrationRequired;
            _registrationIsRequired = true;
        }
        else
        {
            message.RegistrationStatus = RegistrationStatus::UpToDate;
            // If the Peer is reporting the Registration Required fault then we have a mismatch
            // The Notification stack will still do its job and raise the Notification, but once we get into
            // the SDU it will help the user if we report this case correctly.
            if ( SystemModelManager::Instance().PeerRemoteController() != nullptr )
            {
                auto& peer = *SystemModelManager::Instance().PeerRemoteController();
                auto* pboundUnit = peer.BoundUnit();
                if ( pboundUnit != nullptr )
                {
                    auto* pvcu = Caster::Cast<VesselControlUnit>( pboundUnit );
                    auto* pccu = Caster::Cast<CombinedControlUnit>( pboundUnit );
                    if ( pvcu != nullptr )
                    {
                        if ( ( pvcu->ControlNode().FaultIsPresent( VCUControlFaultFlagID::RegistrationRequired ) ) )
                        {
                            message.RegistrationStatus = RegistrationStatus::Mismatch;
                        }
                    }
                    else if ( pccu != nullptr )
                    {
                        if ( ( pccu->ControlNodeA().FaultIsPresent( CCUControlFaultFlagID::RegistrationRequired ) ) ||
                             ( pccu->ControlNodeB().FaultIsPresent( CCUControlFaultFlagID::RegistrationRequired ) ) )
                        {
                            message.RegistrationStatus = RegistrationStatus::Mismatch;
                        }
                    }
                    else
                    {
                        // WTF??? We probably have some work to do here...
                        _DEBUG_ASSERT_INFO_( false, "Unrecognised type of Peer Remote Controller Unit!" );
                    }
                }
                // else peer Remote Controller not bound to a unit - node may be missing
            }
        }
    }

    if ( LeadershipManager::IsLeading( Group::Vessel ) )
    {
        static RateLimitedSender _sender;
        // No on change detection for now, 1s tick is more than enough
        _sender.Send( &message );
    }
}
