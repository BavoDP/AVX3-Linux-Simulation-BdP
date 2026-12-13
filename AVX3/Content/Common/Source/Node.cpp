/// A base class for Nodes.
///

// Includes
#include "Node.h"
#include "Pacemaker.h"
#include "MembershipManager.h"
#include "LeadershipManager.h"
#include "VesselIdentityManager.h"
#include "NodeIdentity.h"
#include "AVX3NodeDataStore/NodeDataManager.h"
#include "HJFileSystem/FileSystemManager.h"
#include "AVX3SystemModel/SystemConstraints.h"
#include "HJIdentity/NodeIdentity.h"

using HamJet::DataAccess::FileSystemManager;
using namespace HamJet::Repositories::System::AVX3Node;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Characteristics;
using HamJet::Models::SystemModels::AVX3::SystemConstraints;


namespace AVX3
{
    // Class Implementation
    Node::Node( AVX3Types::Group memberGroup,
                uint8_t nodeRecordVersion /*= 0*/,
                bool isPartOfABPair /*= false*/,
                const HamJet::RTE::Patterns::Function<bool>* pisOverrideable /*= nullptr*/,
                AVX3Types::Group groupToLead /*= AVX3Types::Group::None*/,
                AVX3Types::Group localGroup /*= AVX3Types::Group::None*/ ) :
        _nodeRecordStatus( ErrorNo::ErrorUnknown ),
        _NodeRecordVersion( nodeRecordVersion ),
        _IsPartOfABPair( isPartOfABPair ),
        // The Leader of the Remote Group (the VCUControl or CCUControl Node) is the Registration Node
        // The Leader of the Support Group may also request Registration Data during Unit Replacement
        _IsRegistrationNode( (groupToLead == AVX3Types::Group::Vessel) || (groupToLead == AVX3Types::Group::Support) )
    {
        // Don't know our Binding Key yet - NodeDataManager hasn't been initialised yet..
        MembershipManager::Init( memberGroup, pisOverrideable );
        Pacemaker::Init( Identity::NodeIdentity::UnitGUID(), Identity::NodeIdentity::NodeNumber(), NodeIdentity::NodeType() );
        LeadershipManager::Init( groupToLead, localGroup );
    }

    bool Node::NodeRecordExists()
    {
        return ( Instance()._nodeRecordStatus == ErrorNo::ErrorOK );
    }

    bool Node::NodeRecordVersionFaultIsPresent()
    {
        return ( Instance()._nodeRecordStatus == ErrorNo::ErrorVersion );
    }

    bool Node::NodeRecordContentFaultIsPresent()
    {
        // ErrorNoEntry is not a Fault scenario, and is covered by simply NotParticipating and no SystemKey,
        // ErrorVersion is covered instead by the NodeRecordVersion Fault.
        // All other Errors count as a Content Fault.
        const auto& status = Instance()._nodeRecordStatus;
        return ( status.IsError() &&
                 ( status != ErrorNo::ErrorNoEntry ) &&
                 ( status != ErrorNo::ErrorVersion ) );
    }

    NodeNumber Node::NodeDataNodeNumber()
    {
        // We need to translate some NodeIdentity data into the correct form for use by the NodeDataManager:
        // A/B Pairs of Nodes both have the same Node Record so the NodeDataManager will treat both as 0
        return Instance().IsPartOfABPair() ? NodeNumber( 0 )
                                           : Identity::NodeIdentity::NodeNumber();
    }

    AVX3Types::DesignReference Node::GetBindingDesignReference()
    {
        return Instance().BindingDesignReference();
    }


    const char* Node::NodeRecordContentFailedCheckDescription()
    {
        return Instance()._nodeRecordStatus.What();
    }

    void Node::LoadNodeRecord()
    {
        Instance().LoadAndCheckNodeRecord();

        // Trigger other classes to respond to the new NodeRecord
        // NOTE: Dependent classes expect this to be called EVEN if the NodeRecord is missing or invalid
        NewNodeRecordLoaded();
    }


    BoundNode::BoundNode( AVX3Types::Group memberGroup, uint8_t nodeRecordVersion, bool isPartOfABPair,
                          uint32_t dataRetrievalStandoffTime /*= 0*/,
                          const HamJet::RTE::Patterns::Function<bool>* pisOverrideable /*= nullptr*/,
                          AVX3Types::Group groupToLead /*= AVX3Types::Group::None*/,
                          AVX3Types::Group localGroup /*= AVX3Types::Group::None*/ ) :
        Node( memberGroup, nodeRecordVersion, isPartOfABPair, pisOverrideable, groupToLead, localGroup )
    {
        VesselIdentityManager::Init( *FileSystemManager::NVFileSystem() );

        // The NodeDataManager requires the NodeIdentity PackageVersion for Registration:
        Identity::PackageVersion packageVersion = Identity::NodeIdentity::PackageVersion();
        PackageVersion nodePackageVersion( packageVersion.Set, packageVersion.Build,
                                           packageVersion.Patch, packageVersion.Stage );
        // NOTE that this NO LONGER loads the Node Record!!!
        // Currently, Node::LoadNodeRecord() is triggered by MainTask::InitialiseNodeApp() AFTER the Node App is constructed.
        NodeDataManager::Init( FileSystemManager::NVFileSystem(), nodePackageVersion,
                               IsRegistrationNode(), dataRetrievalStandoffTime );
    }

    void BoundNode::LoadAndCheckNodeRecord()
    {
        _nodeRecordStatus = NodeDataManager::LoadNodeRecord( Identity::NodeIdentity::UnitGUID(), NodeDataNodeNumber(),
                                                             NodeRecordVersion(), NodeRecordStructure() );
        if ( _nodeRecordStatus.IsOK() )
        {
            if ( CheckNodeRecordContent() )
            {
                Key32 thisKey = NodeRecordVesselKey();
                // ALWAYS read the existing Vessel Key so the local cache gets set-up...
                Key32 existingKey = VesselIdentityManager::VesselKey();
                // Only update the NV and pull the Trigger if the Key is good and is DIFFERENT to what we currently have saved...
                if ( (thisKey != existingKey) && IsValid( thisKey ) )
                {
                    VesselIdentityManager::SetVesselKey( thisKey );
                    // Trigger other classes to respond to the change of Vessel
                    NewVesselKeyDetected();
                }
            }
            // else: the _nodeRecordStatus will have been overridden by CheckNodeRecordContent
        }

        Trace::WriteLineIf( _Trace, "%s: NodeRecord %s valid", __FUNCTION__, ( _nodeRecordStatus.IsOK() ? "is" : "is not" ) );
        // Handle any changes required in the Node itself (if overridden)
        HandleNewNodeRecord();
        Trace::WriteLineIf(_Trace, "%s: HandleNewNodeRecord() called", __FUNCTION__);
        // (Re)Build the System Model (if overridden)
        UpdateSystemModel();
        Trace::WriteLineIf(_Trace, "%s: UpdateSystemModel() called", __FUNCTION__);
    }

    AVX3Types::DesignReference BoundNode::BindingDesignReference()
    {
        return NodeDataManager::BindingDesignReference();
    }

}
