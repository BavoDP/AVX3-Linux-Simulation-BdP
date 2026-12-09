/// Manages tracking relevant diagnostics and their string-ified values for displaying in the various diagnostic screens
///
///

#include "DiagnosticsMonitor.h"
#include "SystemModelManager.h"

#include "HJTypes/Types.h"
#include "AVX3Types/Convert.h"
#include "HJDataUtilities/Convert.h"
#include "AVX3SystemModel/Caster.h"

#include "HJNetworkComms/NetworkService.h"
#include "HJIdentity/NodeIdentity.h"

#include "HamRTime/Diagnostics/Trace.h"

using namespace AVX3;
using namespace HamJet::Characteristics::Identity;
using namespace HamJet::Comms::Network;
using namespace HamJet::Comms::NMEA2000;
using namespace HamJet::RTE::Collections;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Models;
using namespace HamJet::Protocols;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;

// Static data

bool DiagnosticsMonitor::_initialisedOK(false);
uint32_t DiagnosticsMonitor::_activeDiagnosticScreenCategory( DiagnosticsMonitor::DiagnosticScreenCategoryNone );
PropulsionLineLocation DiagnosticsMonitor::_location( PropulsionLineLocation::Unknown );

Requestor DiagnosticsMonitor::_requestor;
HJProtocol::ValueDiagnosticParameterPairs DiagnosticsMonitor::_valueDiagnosticFields;
HJProtocol::LevelDiagnosticParameterPairs DiagnosticsMonitor::_levelDiagnosticFields;
HJProtocol::LabelParameterPairs DiagnosticsMonitor::_labelFields;
DiagnosticItemBase* DiagnosticsMonitor::_pcurrentItem = nullptr;

// Class Implementation

void DiagnosticsMonitor::Tick()
{
    if ( !_initialisedOK )
    {
        return;
    }

    // Tick Background Retrievals
    if ( _requestor.State() != GroupFunction::StateType::Running )
    {
        // The requestor is no longer busy - check to see if we have anything to update
        auto* pdiagnosticItems = RelevantDiagnosticItems( _activeDiagnosticScreenCategory, _location );
        if ( pdiagnosticItems != nullptr )
        {
            // Skip ahead of our last item - in this way, we round-robin our diagnostic requests
            // We may find nothing if we have changed ScreenCategories - that's ok!
            // If we have no previous item, just take the first one that's due for an update
            bool skip = ( _pcurrentItem != nullptr );
            for ( auto& iterator : *pdiagnosticItems )
            {
                if ( skip && ( _pcurrentItem == &( iterator.Item() ) ) )
                {
                    skip = false;
                }
                else
                {
                    if ( iterator.Item().PGN() != HJProtocol::PGNumber::PGNumberInvalid &&
                         iterator.Item().DiagnosticFunctionProvider() != DiagnosticProvider::None &&
                         iterator.Item().IsUpdateDue() )
                    {
                        // Found one!
                        _pcurrentItem = &iterator.Item();
                        break;
                    }
                    else
                    {
                        // Skip, this one doesn't need an update (or can't be updated)
                    }
                }
            }

            if ( _pcurrentItem != nullptr )
            {
                StartRequestor( *_pcurrentItem );
            }
        }
        //else,
        //   Nothing to do - there is no active diagnostic list
    }
}

void DiagnosticsMonitor::HandleNewNodeRecordLoaded()
{
    // Go! ( or re-Go! )
    Init();
}

void DiagnosticsMonitor::SlowDownUpdateRateIfNeeded( DiagnosticItems & screenItems )
{
    // The required cycle time is the time required to go through the list
    // when all items are due for an update. We need to take away one on the
    // item count because the first update item is only due for update after the
    // last tick on the list. For example: two items in total and the update
    // intervals are 100ms. Update is ticked per 100ms:
    // ---T1(update item1)----T2(update item2)----T1(update item1)---
    // item1 is due for an update shortly after item2 gets updated. In this case, the
    // required cycle time is 100 * ( 2 - 1 ) = 100ms.
    int32_t requiredCycleTime = PollTickInterval * ( screenItems.Count() - 1 );

    // Find the minimum update interval out of all items.
    int32_t minimumInterval = DiagnosticItemBase::SlowestUpdateInterval;
    for ( auto& iterator : screenItems )
    {
        int32_t interval = iterator.Item().GetUpdateInterval();
        if ( interval < minimumInterval )
        {
            minimumInterval = interval;
        }
    }

    // Can't update all items in time!
    if ( ( minimumInterval > 0 ) && ( minimumInterval < requiredCycleTime ) )
    {
        for ( auto& iterator : screenItems )
        {
            // We only need to fix the shortest board(s) of a barrel.
            DiagnosticItemBase& item = iterator.Item();
            if ( item.GetUpdateInterval() == minimumInterval )
            {
                // Need a longer update interval in order to fit all items into one complete cycle time.
                int32_t interval = item.GetUpdateInterval() * requiredCycleTime / minimumInterval;
                // Round up to the nearest tick.
                item.SetUpdateInterval( interval + ( interval % PollTickInterval ) );
            }
        }
    }
}

void DiagnosticsMonitor::StartRequestor( DiagnosticItemBase& item )
{
    _DEBUG_ASSERT_INFO_( item.DiagnosticFunctionProvider() != DiagnosticProvider::None, "you should only call StartRequestor() for retrievable items" );
    _DEBUG_ASSERT_( _requestor.State() != GroupFunction::StateType::Running );

    const SystemModels::AVX3::NodeNetworkInfo* pnetworkInfo = GetNetworkInfo( item.DiagnosticFunctionProvider() );

    if ( _requestor.State() == GroupFunction::StateType::Running ||
         item.DiagnosticFunctionProvider() == DiagnosticProvider::None ||
         pnetworkInfo == nullptr )
    {
        // Illegal parameters or Illegal state or unknown node
        return;
    }

    // Prepare the parameter fields for the PGN we are going to request
    BaseProtocol::BaseParameterPairs* pfields = nullptr;
    switch ( item.PGN() )
    {
        case HJProtocol::PGNumber::PGNValueDiagnostic:
        {
            _DEBUG_ASSERT_( item.DiagnosticCode() != AVX3Types::DiagnosticCode::None );
            _DEBUG_ASSERT_( IsValid( item.DiagnosticCode() ) );

            _valueDiagnosticFields.Clear();
            _valueDiagnosticFields.Diagnostic.SetValue( ( DiagnosticCode )item.DiagnosticCode() );
            pfields = &_valueDiagnosticFields;
        }
        break;

        case HJProtocol::PGNumber::PGNLevelDiagnostic:
        {
            _DEBUG_ASSERT_( item.DiagnosticCode() != AVX3Types::DiagnosticCode::None );
            _DEBUG_ASSERT_( IsValid( item.DiagnosticCode() ) );

            _levelDiagnosticFields.Clear();
            _levelDiagnosticFields.Diagnostic.SetValue( ( DiagnosticCode )item.DiagnosticCode() );
            pfields = &_levelDiagnosticFields;
        }
        break;

        case HJProtocol::PGNumber::PGNLabel:
        {
            _DEBUG_ASSERT_( item.LabelType() != LabelType::Invalid );

            _labelFields.Clear();
            _labelFields.LabelType.SetValue( item.LabelType() );
            pfields = &_labelFields;
        }
        break;

        case HJProtocol::PGNumber::PGNBootloaderVersion:
        case AVX3Protocol::PGNumber::PGNSoftwareVersion:
        case HJProtocol::PGNumber::PGNPackageVersion:
            // Nothing to prep - carry on
            break;

        default:
            _DEBUG_ASSERT_INFO_( false, "PGN not supported by BackgroundRetriever" );
    }

    NetworkPort* port = NetworkService::Port( pnetworkInfo->NetworkID );

    Trace::WriteLineIf( _Trace, "%s: %u:%d", __FUNCTION__, pnetworkInfo->NetworkID, pnetworkInfo->Address );
    _requestor.Start( item.PGN(), *port, pnetworkInfo->NetworkID, pnetworkInfo->Address, pfields );
}

void DiagnosticsMonitor::HandleValueDiagnosticMessage( const HJProtocol::ValueDiagnostic& diagnosticMsg )
{
    // Is this a response to a running Request?
    if ( ( _requestor.State() == GroupFunction::StateType::Running ) &&
         ( _pcurrentItem != nullptr ) &&
         ( _pcurrentItem->PGN() == HJProtocol::PGNumber::PGNValueDiagnostic ) &&
         ( _valueDiagnosticFields.Diagnostic.GetValue() == diagnosticMsg.Diagnostic ) )
    {
        _pcurrentItem->AssignReading( diagnosticMsg.Reading );
        _requestor.Done();
    }
}

void DiagnosticsMonitor::HandleLevelDiagnosticMessage( const HJProtocol::LevelDiagnostic& diagnosticMsg )
{
    // Is this a response to a running Request?
    if ( ( _requestor.State() == GroupFunction::StateType::Running ) &&
         ( _pcurrentItem != nullptr ) &&
         ( _pcurrentItem->PGN() == HJProtocol::PGNumber::PGNLevelDiagnostic ) &&
         ( _levelDiagnosticFields.Diagnostic.GetValue() == diagnosticMsg.Diagnostic ) )
    {
        _pcurrentItem->AssignReading( diagnosticMsg.Reading );
        _requestor.Done();
    }
}

void DiagnosticsMonitor::HandleLabelMessage( const HJProtocol::Label& labelMsg )
{
    // Is this a response to a running Request?
    if ( ( _requestor.State() == GroupFunction::StateType::Running ) &&
         ( _pcurrentItem != nullptr ) &&
         ( _pcurrentItem->PGN() == HJProtocol::PGNumber::PGNLabel ) &&
         ( _labelFields.LabelType.GetValue() == labelMsg.LabelType ) )
    {
        char buffer[DiagnosticItemBase::MaxValueLabelSize];
        Convert::BlobToString( buffer, labelMsg.Text );
        _pcurrentItem->SetValueText( buffer );
        _requestor.Done();
    }
}

void DiagnosticsMonitor::HandleBootloaderVersionMessage( const HJProtocol::BootloaderVersion& bootloaderVersionMsg )
{
    // Is this a response to a running Request?
    if ( ( _requestor.State() == GroupFunction::StateType::Running ) &&
         ( _pcurrentItem != nullptr ) &&
         ( _pcurrentItem->PGN() == HJProtocol::PGNumber::PGNBootloaderVersion ) )
    {
        char versionString[Version::MaxStringLength];
        Version::FieldsToString( versionString, bootloaderVersionMsg.Major, bootloaderVersionMsg.Minor, bootloaderVersionMsg.Build,
                                                bootloaderVersionMsg.PatchNumber, bootloaderVersionMsg.Stage );
        _pcurrentItem->SetValueText( versionString );

        _requestor.Done();
    }
}

void DiagnosticsMonitor::HandleSoftwareVersionMessage( const AVX3Protocol::SoftwareVersion& softwareVersionMsg )
{
    // Is this a response to a running Request?
    if ( ( _requestor.State() == GroupFunction::StateType::Running ) &&
         ( _pcurrentItem != nullptr ) &&
         ( _pcurrentItem->PGN() == AVX3Protocol::PGNumber::PGNSoftwareVersion ) )
    {
        char versionString[Version::MaxStringLength];
        Version::FieldsToString( versionString, softwareVersionMsg.Major, softwareVersionMsg.Minor, softwareVersionMsg.Build,
                                                softwareVersionMsg.PatchNumber, (VersionStage)softwareVersionMsg.Stage );
        _pcurrentItem->SetValueText( versionString );

        _requestor.Done();
    }
}

void DiagnosticsMonitor::HandlePackageVersionMessage( const HJProtocol::PackageVersion& packageVersionMsg )
{
    // Is this a response to a running Request?
    if ( ( _requestor.State() == GroupFunction::StateType::Running ) &&
         ( _pcurrentItem != nullptr ) &&
         ( _pcurrentItem->PGN() == HJProtocol::PGNumber::PGNPackageVersion ) )
    {
        char versionString[PackageVersion::MaxStringLength];
        uint8_t patch = ( packageVersionMsg.PatchNumber == PatchNumberShort::NotFitted ) ? PackageVersion::PatchNotFitted
                                                                                         : (uint8_t)packageVersionMsg.PatchNumber;
        PackageVersion::FieldsToString( versionString, packageVersionMsg.Set,
                                        packageVersionMsg.Build, patch, packageVersionMsg.Stage );
        _pcurrentItem->SetValueText( versionString );

        _requestor.Done();
    }
}


void DiagnosticsMonitor::HandleRequestError( GroupFunction* pfunction )
{
    if ( pfunction == &_requestor )
    {
        // FAILED! Woe!
        _requestor.Cancel();
    }
}

void DiagnosticsMonitor::UpdateSingleNodeStatus( DiagnosticTextItem& targetGUIDItem,
                                                 DiagnosticTextItem& targetOperatingConditionItem, GUID28 nodeGuid,
                                                 const AVX3Types::OperatingCondition operatingCondition,
                                                 const SystemModels::AVX3::NodeNetworkInfo* pnetwork0Info,
                                                 const SystemModels::AVX3::NodeNetworkInfo* pnetwork1Info )
{
    targetGUIDItem.SetValueFromValueType( nodeGuid );

    UpdateSingleNodeOperatingCondition( targetOperatingConditionItem, operatingCondition, pnetwork0Info, pnetwork1Info );
}

void DiagnosticsMonitor::UpdateSingleNodeOperatingCondition( DiagnosticTextItem& targetOperatingConditionItem,
                                                             const AVX3Types::OperatingCondition operatingCondition,
                                                             const SystemModels::AVX3::NodeNetworkInfo* pnetwork0Info,
                                                             const SystemModels::AVX3::NodeNetworkInfo* pnetwork1Info )
{
    bool presentOn0 = false;
    bool presentOn1 = false;

    if ( ( pnetwork0Info != nullptr ) && ( pnetwork1Info != nullptr ) )
    {
        // Dual Network node, so check present on both networks
        presentOn0 = pnetwork0Info->Present;
        presentOn1 = pnetwork1Info->Present;
    }
    else if ( pnetwork0Info != nullptr )
    {
        // Single network node
        presentOn0 = pnetwork0Info->Present;
    }
    else
    {
        // Carry on
    }

    if ( ( pnetwork0Info == nullptr ) && ( pnetwork1Info == nullptr ) )
    {
        // Can't get network info for either node, fallback to unknown
        targetOperatingConditionItem.SetValueText( "Unknown" );
    }
    else if ( presentOn0 || presentOn1 )
    {
        // If present on either network will have a detectable operating condition
        targetOperatingConditionItem.SetValueFromEnumType( operatingCondition, true );
    }
    else
    {
        // It's gone
        targetOperatingConditionItem.SetValueText( "Lost" );
    }
}

const SystemModels::AVX3::Node* DiagnosticsMonitor::GetMuxOwningNodeFromFunctionProvider( SystemModels::AVX3::SystemFunction* pfunction )
{
    const SystemModels::AVX3::Node* pnode = nullptr;
    if ( ( pfunction != nullptr ) &&
        ( pfunction->BoundUnit() != nullptr ) )
    {
        pnode = pfunction->BoundUnit()->MuxOwningNode();
    }

    return pnode;
}

void DiagnosticsMonitor::SetActiveDiagnosticScreenCategory( uint32_t categoryToSetActive, PropulsionLineLocation location /* = PropulsionLineLocation::Unknown */)
{
    SetLocation( location );
    if ( _activeDiagnosticScreenCategory != categoryToSetActive )
    {
        _activeDiagnosticScreenCategory = categoryToSetActive;

        // Clean up. Get ready for new diagnostic category.
        _requestor.Cancel();
        _pcurrentItem = nullptr;
    }
}

void DiagnosticsMonitor::SetLocation( PropulsionLineLocation location )
{
    _location = location;
}

void DiagnosticsMonitor::AddFittedDiagnosticItem( DiagnosticsMonitor::DiagnosticItems& screenItems, DiagnosticItemBase& item )
{
    if ( item.IsFitted() )
    {
        screenItems.Add( item );
    }
}

PropulsionLineLocation DiagnosticsMonitor::Location()
{
    return _location;
}
