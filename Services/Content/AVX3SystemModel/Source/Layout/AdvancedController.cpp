/// AdvancedController
/// Owns Sources for Advanced Controls interface, and is bound to an ACU.
///

// Includes
#include "AVX3SystemModel/Layout/AdvancedController.h"
#include "AVX3SystemModel/SystemModel.h"

using namespace HamJet::Models::System;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE::Memory;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types;


// Functions

AdvancedControlInputSources::AdvancedControlInputSources( AVX3PotentialSourceData& groupedSourceData ) :
    SurgeInput( AVX3Types::DiagnosticCode::SurgeInput, groupedSourceData ),
    SwayInput( AVX3Types::DiagnosticCode::SwayInput, groupedSourceData ),
    YawInput( AVX3Types::DiagnosticCode::YawInput, groupedSourceData ),
    ControlInputAllocationMethod ( AVX3Types::DiagnosticCode::ControlInputAllocationMethod, groupedSourceData )
{ }

AdvancedControlSetpointStatusSources::AdvancedControlSetpointStatusSources( AVX3PotentialSourceData& groupedSourceData ) :
    SetpointErrorSurge( AVX3Types::DiagnosticCode::SetpointErrorSurge, groupedSourceData ),
    SetpointErrorSway( AVX3Types::DiagnosticCode::SetpointErrorSway, groupedSourceData ),
    SetpointErrorYaw( AVX3Types::DiagnosticCode::SetpointErrorYaw, groupedSourceData ),
    SetpointDeltaYaw( AVX3Types::DiagnosticCode::SetpointDeltaYaw, groupedSourceData ),
    SetpointType( AVX3Types::DiagnosticCode::SetpointType, groupedSourceData )
{ }

HeadingAndVelocityFeedbackSources::HeadingAndVelocityFeedbackSources( AVX3PotentialSourceData& groupedSourceData ) :
    SurgeVesselVelocityFeedback( AVX3Types::DiagnosticCode::SurgeVelocity, groupedSourceData ),
    SwayVesselVelocityFeedback( AVX3Types::DiagnosticCode::SwayVelocity, groupedSourceData ),
    YawVesselVelocityFeedback( AVX3Types::DiagnosticCode::YawVelocity, groupedSourceData ),
    Heading( AVX3Types::DiagnosticCode::GPSHeading, groupedSourceData )
{ }

GPSStatusSources::GPSStatusSources( AVX3PotentialSourceData& groupedSourceData ) :
    PositionFixStatus( AVX3Types::DiagnosticCode::PositionFixStatus, groupedSourceData ),
    SatelliteCount( AVX3Types::DiagnosticCode::SatelliteCount, groupedSourceData ),
    HDOP( AVX3Types::DiagnosticCode::HDOP, groupedSourceData )
{ }

GPSDynamicsSources::GPSDynamicsSources( AVX3PotentialSourceData& groupedSourceData ):
    NorthVelocity( AVX3Types::DiagnosticCode::GPSNorthVelocity, groupedSourceData ),
    EastVelocity( AVX3Types::DiagnosticCode::GPSEastVelocity, groupedSourceData )
{ }

GPSPositionSources::GPSPositionSources( AVX3PotentialSourceData& groupedSourceData ):
    Latitude( AVX3Types::DiagnosticCode::GPSLatitude, groupedSourceData ),
    Longitude( AVX3Types::DiagnosticCode::GPSLongitude, groupedSourceData )
{ }


AdvancedController::AdvancedController() :
    _inputGroupData(),
    _pinputSources( nullptr ),
    _setpointStatusGroupData(),
    _psetpointStatusSources( nullptr ),
    _vesselVelocityFeedbackGroupData(),
    _pheadingAndVelocityFeedbackSources( nullptr ),
    _gpsStatusGroupData(),
    _pgpsStatusSources( nullptr ),
    _gpsDynamicsGroupData(),
    _pgpsDynamicsSources( nullptr ),
    _gpsPositionGroupData(),
    _pgpsPositionSources( nullptr ),
    _pparentSystem( nullptr ),
    _index( 0 )
{ }


Source<PercentageBipolar>& AdvancedController::SurgeInput()
{
    _TRACE_ASSERT_( _pinputSources != nullptr );
    return _pinputSources->SurgeInput;
}

Source<PercentageBipolar>& AdvancedController::SwayInput()
{
    _TRACE_ASSERT_( _pinputSources != nullptr );
    return _pinputSources->SwayInput;
}

Source<PercentageBipolar>& AdvancedController::YawInput()
{
    _TRACE_ASSERT_( _pinputSources != nullptr );
    return _pinputSources->YawInput;
}

Source<ControlAllocationMethod>& AdvancedController::ControlInputAllocationMethod()
{
    _TRACE_ASSERT_( _pinputSources != nullptr );
    return _pinputSources->ControlInputAllocationMethod;
}

Source<DistanceLowBipolar>& AdvancedController::SetpointErrorSurge()
{
    _TRACE_ASSERT_( _psetpointStatusSources != nullptr );
    return _psetpointStatusSources->SetpointErrorSurge;
}

Source<DistanceLowBipolar>& AdvancedController::SetpointErrorSway()
{
    _TRACE_ASSERT_( _psetpointStatusSources != nullptr );
    return _psetpointStatusSources->SetpointErrorSway;
}

Source<AngleDegreesBipolarShortish>& AdvancedController::SetpointErrorYaw()
{
    _TRACE_ASSERT_( _psetpointStatusSources != nullptr );
    return _psetpointStatusSources->SetpointErrorYaw;
}

Source<AngleDegreesBipolarShortish>& AdvancedController::SetpointDeltaYaw()
{
    _TRACE_ASSERT_( _psetpointStatusSources != nullptr );
    return _psetpointStatusSources->SetpointDeltaYaw;
}

Source<SetpointType>& AdvancedController::SetpointType()
{
    _TRACE_ASSERT_( _psetpointStatusSources != nullptr );
    return _psetpointStatusSources->SetpointType;
}

Source<VelocityBipolar>& AdvancedController::SurgeVesselVelocityFeedback()
{
    _TRACE_ASSERT_( _pheadingAndVelocityFeedbackSources != nullptr );
    return _pheadingAndVelocityFeedbackSources->SurgeVesselVelocityFeedback;
}

Source<VelocityBipolar>& AdvancedController::SwayVesselVelocityFeedback()
{
    _TRACE_ASSERT_( _pheadingAndVelocityFeedbackSources != nullptr );
    return _pheadingAndVelocityFeedbackSources->SwayVesselVelocityFeedback;
}

Source<AngularVelocityBipolar>& AdvancedController::YawVesselVelocityFeedback()
{
    _TRACE_ASSERT_( _pheadingAndVelocityFeedbackSources != nullptr );
    return _pheadingAndVelocityFeedbackSources->YawVesselVelocityFeedback;
}

Source<AngleDegreesShortish>& AdvancedController::Heading()
{
    _TRACE_ASSERT_( _pheadingAndVelocityFeedbackSources != nullptr );
    return _pheadingAndVelocityFeedbackSources->Heading;
}

Source<PositionFixStatus>& AdvancedController::PositionFixStatus()
{
    _TRACE_ASSERT_( _pgpsStatusSources != nullptr );
    return _pgpsStatusSources->PositionFixStatus;
}

Source<CountShorter>& AdvancedController::SatelliteCount()
{
    _TRACE_ASSERT_( _pgpsStatusSources != nullptr );
    return _pgpsStatusSources->SatelliteCount;
}

Source<PercentageLowShort>& AdvancedController::HDOP()
{
    _TRACE_ASSERT_( _pgpsStatusSources != nullptr );
    return _pgpsStatusSources->HDOP;
}

Source<VelocityBipolar>& AdvancedController::NorthVelocity()
{
    _TRACE_ASSERT_( _pgpsDynamicsSources != nullptr );
    return _pgpsDynamicsSources->NorthVelocity;
}

Source<VelocityBipolar>& AdvancedController::EastVelocity()
{
    _TRACE_ASSERT_( _pgpsDynamicsSources != nullptr );
    return _pgpsDynamicsSources->EastVelocity;
}

Source<AngleDegreesBipolarLong>& AdvancedController::Latitude()
{
    _TRACE_ASSERT_( _pgpsPositionSources != nullptr );
    return _pgpsPositionSources->Latitude;
}

Source<AngleDegreesBipolarLong>& AdvancedController::Longitude()
{
    _TRACE_ASSERT_( _pgpsPositionSources != nullptr );
    return _pgpsPositionSources->Longitude;
}


void AdvancedController::AddInputSources( Heap& sourceHeap )
{
    _pinputSources = new( sourceHeap ) AdvancedControlInputSources( _inputGroupData );
}

void AdvancedController::AddSetpointStatusSources( Heap& sourceHeap )
{
    _psetpointStatusSources = new( sourceHeap ) AdvancedControlSetpointStatusSources( _setpointStatusGroupData );
}

void AdvancedController::AddHeadingAndVelocityFeedbackSources( Heap& sourceHeap )
{
    _pheadingAndVelocityFeedbackSources = new( sourceHeap ) HeadingAndVelocityFeedbackSources( _vesselVelocityFeedbackGroupData );
}

void AdvancedController::AddGPSStatusSources( Heap& sourceHeap )
{
    _pgpsStatusSources = new( sourceHeap ) GPSStatusSources( _gpsStatusGroupData );
}

void AdvancedController::AddGPSDynamicsSources( Heap& sourceHeap )
{
    _pgpsDynamicsSources = new(sourceHeap) GPSDynamicsSources( _gpsDynamicsGroupData );
}

void AdvancedController::AddGPSPositionSources( Heap& sourceHeap )
{
    _pgpsPositionSources = new(sourceHeap) GPSPositionSources( _gpsPositionGroupData );
}

void AdvancedController::AddAllOptionalSources( Heap& sourceHeap )
{
    AddInputSources( sourceHeap );
    AddSetpointStatusSources( sourceHeap );
    AddHeadingAndVelocityFeedbackSources( sourceHeap );
    AddGPSStatusSources( sourceHeap );
    AddGPSDynamicsSources( sourceHeap );
    AddGPSPositionSources( sourceHeap );
}


void AdvancedController::Tick()
{
    // Tick AdvancedController sources
    if ( _pinputSources != nullptr )
    {
        SourceEvents eventFlags;
        _pinputSources->SurgeInput.Tick( eventFlags );
        _pinputSources->SwayInput.Tick( eventFlags );
        _pinputSources->YawInput.Tick( eventFlags );
        _pinputSources->ControlInputAllocationMethod.Tick( eventFlags );
        // Always Tick the PotentialSourceData LAST!
        _inputGroupData.Tick();

        PullUpdatedTriggerIfRelevant<AdvancedController>( AdvancedControlInputUpdated, *this, eventFlags );
    }
    if ( _psetpointStatusSources != nullptr )
    {
        SourceEvents eventFlags;
        _psetpointStatusSources->SetpointErrorSurge.Tick( eventFlags );
        _psetpointStatusSources->SetpointErrorSway.Tick( eventFlags );
        _psetpointStatusSources->SetpointErrorYaw.Tick( eventFlags );
        _psetpointStatusSources->SetpointDeltaYaw.Tick( eventFlags );
        _psetpointStatusSources->SetpointType.Tick( eventFlags );
        // Always Tick the PotentialSourceData LAST!
        _setpointStatusGroupData.Tick();

        PullUpdatedTriggerIfRelevant<AdvancedController>( AdvancedControlSetpointStatusUpdated, *this, eventFlags );
    }
    if ( _pheadingAndVelocityFeedbackSources != nullptr )
    {
        SourceEvents eventFlags;
        _pheadingAndVelocityFeedbackSources->SurgeVesselVelocityFeedback.Tick( eventFlags );
        _pheadingAndVelocityFeedbackSources->SwayVesselVelocityFeedback.Tick( eventFlags );
        _pheadingAndVelocityFeedbackSources->YawVesselVelocityFeedback.Tick( eventFlags );
        _pheadingAndVelocityFeedbackSources->Heading.Tick( eventFlags );
        // Always Tick the GroupedSourceData LAST!
        _vesselVelocityFeedbackGroupData.Tick();

        PullUpdatedTriggerIfRelevant<AdvancedController>( HeadingAndVelocityFeedbackUpdated, *this, eventFlags );
    }
    if ( _pgpsStatusSources != nullptr )
    {
        SourceEvents eventFlags;
        _pgpsStatusSources->PositionFixStatus.Tick( eventFlags );
        _pgpsStatusSources->SatelliteCount.Tick( eventFlags );
        _pgpsStatusSources->HDOP.Tick( eventFlags );
        // Always Tick the PotentialSourceData LAST!
        _gpsStatusGroupData.Tick();

        PullUpdatedTriggerIfRelevant<AdvancedController>( GPSStatusUpdated, *this, eventFlags );
    }
    if ( _pgpsDynamicsSources != nullptr )
    {
        SourceEvents eventFlags;
        _pgpsDynamicsSources->NorthVelocity.Tick( eventFlags );
        _pgpsDynamicsSources->EastVelocity.Tick( eventFlags );
        // Always Tick the PotentialSourceData LAST!
        _gpsDynamicsGroupData.Tick();

        PullUpdatedTriggerIfRelevant<AdvancedController>( GPSDynamicsUpdated, *this, eventFlags );
    }
    if ( _pgpsPositionSources != nullptr )
    {
        SourceEvents eventFlags;
        _pgpsPositionSources->Latitude.Tick( eventFlags );
        _pgpsPositionSources->Longitude.Tick( eventFlags );
        // Always Tick the PotentialSourceData LAST!
        _gpsPositionGroupData.Tick();

        PullUpdatedTriggerIfRelevant<AdvancedController>( GPSPositionUpdated, *this, eventFlags );
    }
}

bool AdvancedController::Host( IVisitor<IModelItem&>& visitor )
{
    // Visit AdvancedController sources
    return  ( ( _pinputSources == nullptr ) ||
              ( visitor.Visit( _pinputSources->SurgeInput ) &&
                visitor.Visit( _pinputSources->SwayInput ) &&
                visitor.Visit( _pinputSources->YawInput ) &&
                visitor.Visit( _pinputSources->ControlInputAllocationMethod ) ) ) &&
            ( ( _psetpointStatusSources == nullptr ) ||
              ( visitor.Visit( _psetpointStatusSources->SetpointErrorSurge ) &&
                visitor.Visit( _psetpointStatusSources->SetpointErrorSway ) &&
                visitor.Visit( _psetpointStatusSources->SetpointErrorYaw ) &&
                visitor.Visit( _psetpointStatusSources->SetpointDeltaYaw ) &&
                visitor.Visit( _psetpointStatusSources->SetpointType ) ) ) &&
            ( ( _pheadingAndVelocityFeedbackSources == nullptr ) ||
              ( visitor.Visit( _pheadingAndVelocityFeedbackSources->SurgeVesselVelocityFeedback ) &&
                visitor.Visit( _pheadingAndVelocityFeedbackSources->SwayVesselVelocityFeedback ) &&
                visitor.Visit( _pheadingAndVelocityFeedbackSources->YawVesselVelocityFeedback ) &&
                visitor.Visit( _pheadingAndVelocityFeedbackSources->Heading ) ) ) &&
            ( ( _pgpsStatusSources == nullptr ) ||
              ( visitor.Visit( _pgpsStatusSources->PositionFixStatus ) &&
                visitor.Visit( _pgpsStatusSources->SatelliteCount ) &&
                visitor.Visit( _pgpsStatusSources->HDOP ) ) ) &&
            ( ( _pgpsDynamicsSources == nullptr) ||
              ( visitor.Visit( _pgpsDynamicsSources->NorthVelocity ) &&
                visitor.Visit( _pgpsDynamicsSources->EastVelocity ) ) ) &&
            ( ( _pgpsPositionSources == nullptr) ||
              ( visitor.Visit( _pgpsPositionSources->Latitude ) &&
                visitor.Visit( _pgpsPositionSources->Longitude ) ) );
}

void AdvancedController::SetParentSystem( SystemModel& parentSystem )
{
    _pparentSystem = &( parentSystem );
    _index = parentSystem.AdvancedControllers().Count();
    parentSystem.AdvancedControllers().Add( *this );
}


// Source Updaters - Update Sources by processing incoming messages

void AdvancedController::UpdateAdvancedControlInput( const VesselControlInput& message,
                                                     Node* psourceNode, uint8_t sourceNetwork )
{
    auto* psourceOwner = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().AdvancedController()
                                                    : nullptr;
    if ( (psourceOwner != nullptr) && (psourceOwner->_pinputSources != nullptr) )
    {
        // Update Source (using the message Network Reference as Source 'Identifier')
        SourceEvents eventFlags;

        psourceOwner->_pinputSources->SurgeInput.Update( message.Surge, sourceNetwork, eventFlags );
        psourceOwner->_pinputSources->SwayInput.Update( message.Sway, sourceNetwork, eventFlags );
        psourceOwner->_pinputSources->YawInput.Update( message.Yaw, sourceNetwork, eventFlags );
        psourceOwner->_pinputSources->ControlInputAllocationMethod.Update( message.ControlAllocationMethod, sourceNetwork, eventFlags );

        // Notify users of changes
        PullUpdatedTriggerIfRelevant<AdvancedController>( AdvancedControlInputUpdated, *psourceOwner, eventFlags );
    }
}

void AdvancedController::UpdateAdvancedControlSetpointStatus( const AdvancedControlsSetpointStatus& message,
                                                              Node* psourceNode, uint8_t sourceNetwork )
{
    auto* psourceOwner = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().AdvancedController()
                                                    : nullptr;
    if ( (psourceOwner != nullptr) && (psourceOwner->_psetpointStatusSources != nullptr) )
    {
        // Update Source (using the message Network Reference as Source 'Identifier')
        SourceEvents eventFlags;

        psourceOwner->_psetpointStatusSources->SetpointErrorSurge.Update( message.SetpointErrorSurge, sourceNetwork, eventFlags );
        psourceOwner->_psetpointStatusSources->SetpointErrorSway.Update( message.SetpointErrorSway, sourceNetwork, eventFlags );
        psourceOwner->_psetpointStatusSources->SetpointErrorYaw.Update( message.SetpointErrorYaw, sourceNetwork, eventFlags );
        psourceOwner->_psetpointStatusSources->SetpointDeltaYaw.Update( message.SetpointDeltaYaw, sourceNetwork, eventFlags );
        psourceOwner->_psetpointStatusSources->SetpointType.Update( message.SetpointType, sourceNetwork, eventFlags );

        // Notify users of changes
        PullUpdatedTriggerIfRelevant<AdvancedController>( AdvancedControlSetpointStatusUpdated, *psourceOwner, eventFlags );
    }
}

void AdvancedController::UpdateHeadingAndVelocityFeedback( const VesselVelocityFeedback& message,
                                                           Node* psourceNode, uint8_t sourceNetwork )
{
    auto* psourceOwner = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().AdvancedController()
                                                    : nullptr;
    if ( ( psourceOwner != nullptr ) && ( psourceOwner->_pheadingAndVelocityFeedbackSources != nullptr ) &&
         // We are only interested in the 'Controlled Vessel Origin' reference frame...
         ( message.Reference == AVX3Types::FrameReference::ControlledVesselOrigin ) )
    {
        // Update Source (using the message Network Reference as Source 'Identifier')
        SourceEvents eventFlags;

        psourceOwner->_pheadingAndVelocityFeedbackSources->SurgeVesselVelocityFeedback.Update( message.Surge, sourceNetwork, eventFlags );
        psourceOwner->_pheadingAndVelocityFeedbackSources->SwayVesselVelocityFeedback.Update( message.Sway, sourceNetwork, eventFlags );
        psourceOwner->_pheadingAndVelocityFeedbackSources->YawVesselVelocityFeedback.Update( message.Yaw, sourceNetwork, eventFlags );
        psourceOwner->_pheadingAndVelocityFeedbackSources->Heading.Update( message.Heading, sourceNetwork, eventFlags );

        // Notify users of changes
        PullUpdatedTriggerIfRelevant<AdvancedController>( HeadingAndVelocityFeedbackUpdated, *psourceOwner, eventFlags );
    }
}

void AdvancedController::UpdateGPSStatus( const GPSStatus& message,
                                          Node* psourceNode, uint8_t sourceNetwork )
{
    auto* psourceOwner = ( psourceNode != nullptr ) ? psourceNode->BaseUnit().AdvancedController()
                                                    : nullptr;
    if ( (psourceOwner != nullptr) && (psourceOwner->_pgpsStatusSources != nullptr) )
    {
        // Update Source (using the message Network Reference as Source 'Identifier')
        SourceEvents eventFlags;

        psourceOwner->_pgpsStatusSources->PositionFixStatus.Update( message.FixStatus, sourceNetwork, eventFlags );
        psourceOwner->_pgpsStatusSources->SatelliteCount.Update( message.SatelliteCount, sourceNetwork, eventFlags );
        psourceOwner->_pgpsStatusSources->HDOP.Update( message.HDOP, sourceNetwork, eventFlags );

        // Notify users of changes
        PullUpdatedTriggerIfRelevant<AdvancedController>( GPSStatusUpdated, *psourceOwner, eventFlags );
    }
}

void AdvancedController::UpdateGPSDynamics( const NorthEastVelocity& message,
                                            Node* psourceNode, uint8_t sourceNetwork )
{
    auto* psourceOwner = (psourceNode != nullptr) ? psourceNode->BaseUnit().AdvancedController()
                                                  : nullptr;
    if ( (psourceOwner != nullptr) && (psourceOwner->_pgpsDynamicsSources != nullptr) )
    {
        // Update Source (using the message Network Reference as Source 'Identifier')
        SourceEvents eventFlags;

        psourceOwner->_pgpsDynamicsSources->NorthVelocity.Update( message.NorthVelocity, sourceNetwork, eventFlags );
        psourceOwner->_pgpsDynamicsSources->EastVelocity.Update( message.EastVelocity, sourceNetwork, eventFlags );

        // Notify users of changes
        PullUpdatedTriggerIfRelevant<AdvancedController>( GPSDynamicsUpdated, *psourceOwner, eventFlags );
    }
}

void AdvancedController::UpdateGPSPosition( const GeographicCoordinates& message,
                                            Node* psourceNode, uint8_t sourceNetwork )
{
    auto* psourceOwner = (psourceNode != nullptr) ? psourceNode->BaseUnit().AdvancedController()
                                                  : nullptr;
    if ( (psourceOwner != nullptr) && (psourceOwner->_pgpsPositionSources != nullptr) )
    {
        // Update Source (using the message Network Reference as Source 'Identifier')
        SourceEvents eventFlags;

        psourceOwner->_pgpsPositionSources->Latitude.Update( message.Latitude, sourceNetwork, eventFlags );
        psourceOwner->_pgpsPositionSources->Longitude.Update( message.Longitude, sourceNetwork, eventFlags );

        // Notify users of changes
        PullUpdatedTriggerIfRelevant<AdvancedController>( GPSPositionUpdated, *psourceOwner, eventFlags );
    }
}

