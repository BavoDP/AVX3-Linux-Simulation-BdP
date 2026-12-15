/// AdvancedController.
/// Owns Sources for Advanced Controls interface; and is bound to an ACU.
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/Source/AutoSource.h"
#include "AVX3Protocol/Protocol.h"
#include "HamRTime/Memory/Heap.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    // Forward declaration of classes referenced by this class
    class Node;
    class SystemModel;


    /// Collection of Advanced Control Input related Sources
    /// Grouped together so they can be added or left out as a group
    struct AdvancedControlInputSources
    {
        AdvancedControlInputSources( AVX3PotentialSourceData& groupedSourceData );

        GroupedAutoSource<HamJet::Types::HJTypes::PercentageBipolar> SurgeInput;
        GroupedAutoSource<HamJet::Types::HJTypes::PercentageBipolar> SwayInput;
        GroupedAutoSource<HamJet::Types::HJTypes::PercentageBipolar> YawInput;
        GroupedAutoSource<HamJet::Types::HJTypes::ControlAllocationMethod> ControlInputAllocationMethod;
    };

    /// Collection of Advanced Control Set-point Status related Sources
    /// Grouped together so they can be added or left out as a group
    struct AdvancedControlSetpointStatusSources
    {
        AdvancedControlSetpointStatusSources( AVX3PotentialSourceData& groupedSourceData );

        GroupedAutoSource<HamJet::Types::HJTypes::DistanceLowBipolar> SetpointErrorSurge;
        GroupedAutoSource<HamJet::Types::HJTypes::DistanceLowBipolar> SetpointErrorSway;
        GroupedAutoSource<HamJet::Types::HJTypes::AngleDegreesBipolarShortish> SetpointErrorYaw;
        GroupedAutoSource<HamJet::Types::HJTypes::AngleDegreesBipolarShortish> SetpointDeltaYaw;
        GroupedAutoSource<HamJet::Types::HJTypes::SetpointType> SetpointType;
    };

    /// Collection of Vessel Heading And Velocity Feedback related Sources
    /// Grouped together so they can be added or left out as a group
    struct HeadingAndVelocityFeedbackSources
    {
        HeadingAndVelocityFeedbackSources( AVX3PotentialSourceData& groupedSourceData );

        GroupedAutoSource<HamJet::Types::HJTypes::VelocityBipolar> SurgeVesselVelocityFeedback;
        GroupedAutoSource<HamJet::Types::HJTypes::VelocityBipolar> SwayVesselVelocityFeedback;
        // Vessel Yaw Velocity Feedback = "Rate Of Turn"
        GroupedAutoSource<HamJet::Types::HJTypes::AngularVelocityBipolar> YawVesselVelocityFeedback;
        GroupedAutoSource<HamJet::Types::HJTypes::AngleDegreesShortish> Heading;
    };

    /// Collection of GPS Status related Sources
    /// Grouped together so they can be added or left out as a group
    struct GPSStatusSources
    {
        GPSStatusSources( AVX3PotentialSourceData& groupedSourceData );

        GroupedAutoSource<HamJet::Types::HJTypes::PositionFixStatus> PositionFixStatus;
        GroupedAutoSource<HamJet::Types::HJTypes::CountShorter> SatelliteCount;
        GroupedAutoSource<HamJet::Types::HJTypes::PercentageLowShort> HDOP;
    };

    /// Collection of GPS Dynamics related Sources
    /// Grouped together so they can be added or left out as a group
    struct GPSDynamicsSources
    {
        GPSDynamicsSources( AVX3PotentialSourceData& groupedSourceData );

        GroupedAutoSource<HamJet::Types::HJTypes::VelocityBipolar> NorthVelocity;
        GroupedAutoSource<HamJet::Types::HJTypes::VelocityBipolar> EastVelocity;
    };

    /// Collection of GPS Position related Sources
    /// Grouped together so they can be added or left out as a group
    struct GPSPositionSources
    {
        GPSPositionSources( AVX3PotentialSourceData& groupedSourceData );

        GroupedAutoSource<HamJet::Types::HJTypes::AngleDegreesBipolarLong> Latitude;
        GroupedAutoSource<HamJet::Types::HJTypes::AngleDegreesBipolarLong> Longitude;
    };


    /// Advanced Controller.
    /// Owns Sources for Advanced Controls interface; and is bound to an ACU.
    ///
    class AdvancedController : public SystemFunction
    {
    public:
        AdvancedController();

        /// @see ISystemFunction::Tick()
        void Tick() override;

        /// Source Owners must host Visitors of IModelItem& for all of the Sources
        /// and other Source Owners they own.
        /// @see ISystemFunction::IHost::Host()
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;

        uint32_t Index() { return _index; }

        // Properties
        // -- None --

        // Sources
        // Input Sources
        Source<HamJet::Types::HJTypes::PercentageBipolar>& SurgeInput();
        Source<HamJet::Types::HJTypes::PercentageBipolar>& SwayInput();
        Source<HamJet::Types::HJTypes::PercentageBipolar>& YawInput();
        Source<HamJet::Types::HJTypes::ControlAllocationMethod>& ControlInputAllocationMethod();
        void AddInputSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfInputSources = sizeof( AdvancedControlInputSources );

        // Set-point Status Sources
        Source<HamJet::Types::HJTypes::DistanceLowBipolar>& SetpointErrorSurge();
        Source<HamJet::Types::HJTypes::DistanceLowBipolar>& SetpointErrorSway();
        Source<HamJet::Types::HJTypes::AngleDegreesBipolarShortish>& SetpointErrorYaw();
        Source<HamJet::Types::HJTypes::AngleDegreesBipolarShortish>& SetpointDeltaYaw();
        Source<HamJet::Types::HJTypes::SetpointType>& SetpointType();
        void AddSetpointStatusSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfSetpointStatusSources = sizeof( AdvancedControlSetpointStatusSources );

        // Vessel Heading And Velocity Feedback Sources
        Source<HamJet::Types::HJTypes::VelocityBipolar>& SurgeVesselVelocityFeedback();
        Source<HamJet::Types::HJTypes::VelocityBipolar>& SwayVesselVelocityFeedback();
        Source<HamJet::Types::HJTypes::AngularVelocityBipolar>& YawVesselVelocityFeedback();
        Source<HamJet::Types::HJTypes::AngleDegreesShortish>& Heading();
        void AddHeadingAndVelocityFeedbackSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfHeadingAndVelocityFeedbackSources = sizeof( HeadingAndVelocityFeedbackSources );

        // GPS Status Sources
        Source<HamJet::Types::HJTypes::PositionFixStatus>& PositionFixStatus();
        Source<HamJet::Types::HJTypes::CountShorter>& SatelliteCount();
        Source<HamJet::Types::HJTypes::PercentageLowShort>& HDOP();
        void AddGPSStatusSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfGPSStatusSources = sizeof( GPSStatusSources );

        // GPS Dynamics Sources
        Source<HamJet::Types::HJTypes::VelocityBipolar>& NorthVelocity();
        Source<HamJet::Types::HJTypes::VelocityBipolar>& EastVelocity();
        void AddGPSDynamicsSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfGPSDynamicsSources = sizeof( GPSDynamicsSources );

        // GPS Position Sources
        Source<HamJet::Types::HJTypes::AngleDegreesBipolarLong>& Latitude();
        Source<HamJet::Types::HJTypes::AngleDegreesBipolarLong>& Longitude();
        void AddGPSPositionSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfGPPositionSources = sizeof( GPSPositionSources );


        void AddAllOptionalSources( HamJet::RTE::Memory::Heap& sourceHeap );
        static const uint32_t SizeOfAllOptionalSources =
            SizeOfInputSources + SizeOfSetpointStatusSources + SizeOfHeadingAndVelocityFeedbackSources +
            SizeOfGPSStatusSources + SizeOfGPSDynamicsSources + SizeOfGPPositionSources;

        // Model
        void SetParentSystem( SystemModel& parentSystem );
        SystemModel* ParentSystem() const { return _pparentSystem; }


        // Source Updaters - Update Sources by processing incoming messages
        // ALL must be 'static' so they are removed if not used!

        /// Update AdvancedControlInput Sources by processing VesselControlInput messages
        /// (expected from ACUControl Nodes)
        static void UpdateAdvancedControlInput( const HamJet::Protocols::AVX3Protocol::VesselControlInput& message,
                                                AVX3::Node* psourceNode, uint8_t sourceNetwork );

        /// Update AdvancedControlSetpointStatus Sources by processing AdvancedControlsSetpointStatus messages
        /// (expected from ACUControl Nodes)
        static void UpdateAdvancedControlSetpointStatus( const HamJet::Protocols::AVX3Protocol::AdvancedControlsSetpointStatus& message,
                                                         AVX3::Node* psourceNode, uint8_t sourceNetwork );

        /// Update HeadingAndVelocityFeedback Sources by processing VesselVelocityFeedback messages
        /// (expected from ACUControl Nodes)
        static void UpdateHeadingAndVelocityFeedback( const HamJet::Protocols::AVX3Protocol::VesselVelocityFeedback& message,
                                                      AVX3::Node* psourceNode, uint8_t sourceNetwork );

        /// Update GPSStatus Sources by processing GPSStatus messages
        /// (expected from ACUControl Nodes)
        static void UpdateGPSStatus( const HamJet::Protocols::AVX3Protocol::GPSStatus& message,
                                     AVX3::Node* psourceNode, uint8_t sourceNetwork );

        /// Update GPSDynamics Sources by processing NorthEastVelocity messages
        /// (expected from ACUControl Nodes)
        static void UpdateGPSDynamics( const HamJet::Protocols::AVX3Protocol::NorthEastVelocity& message,
                                       AVX3::Node* psourceNode, uint8_t sourceNetwork );

        /// Update GPSPosition Sources by processing GeographicCoordinates messages
        /// (expected from ACUControl Nodes)
        static void UpdateGPSPosition( const HamJet::Protocols::AVX3Protocol::GeographicCoordinates& message,
                                       AVX3::Node* psourceNode, uint8_t sourceNetwork );

    private:
        // Triggers

        /// Indicates, to any handlers, that the Advanced Control Input sources have been updated,
        /// or have been 'Ticked'
        ///
        /// @attribute Trigger(AdvancedControlInputUpdated, Function)
        ///
        static void AdvancedControlInputUpdated( AdvancedController& advancedController, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the Advanced Control Set-point Status sources have been updated,
        /// or have been 'Ticked
        ///
        /// @attribute Trigger(AdvancedControlSetpointStatusUpdated, Function)
        ///
        static void AdvancedControlSetpointStatusUpdated( AdvancedController& advancedController, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the Vessel Heading And Velocity Feedback sources have been updated,
        /// or have been 'Ticked
        ///
        /// @attribute Trigger(HeadingAndVelocityFeedbackUpdated, Function)
        ///
        static void HeadingAndVelocityFeedbackUpdated( AdvancedController& advancedController, const SourceEvents& eventFlags );

        /// Indicates, to any handlers, that the GPS Status sources have been updated,
        /// or have been 'Ticked'
        ///
        /// @attribute Trigger(GPSStatusUpdated, Function)
        ///
        static void GPSStatusUpdated( AdvancedController& advancedController, const SourceEvents& eventFlags );


        /// Indicates, to any handlers, that the GPS Dynamics sources have been updated,
        /// or have been 'Ticked'
        ///
        /// @attribute Trigger(GPSDynamicsUpdated, Function)
        ///
        static void GPSDynamicsUpdated( AdvancedController& advancedController, const SourceEvents& eventFlags );


        /// Indicates, to any handlers, that the GPS Position sources have been updated,
        /// or have been 'Ticked'
        ///
        /// @attribute Trigger(GPSPositionUpdated, Function)
        ///
        static void GPSPositionUpdated( AdvancedController& advancedController, const SourceEvents& eventFlags );


        // Properties
        // -- None --

        // Sources
        AVX3PotentialSourceData _inputGroupData;
        AdvancedControlInputSources* _pinputSources;
        AVX3PotentialSourceData _setpointStatusGroupData;
        AdvancedControlSetpointStatusSources* _psetpointStatusSources;
        AVX3PotentialSourceData _vesselVelocityFeedbackGroupData;
        HeadingAndVelocityFeedbackSources* _pheadingAndVelocityFeedbackSources;
        AVX3PotentialSourceData _gpsStatusGroupData;
        GPSStatusSources* _pgpsStatusSources;
        AVX3PotentialSourceData _gpsDynamicsGroupData;
        GPSDynamicsSources* _pgpsDynamicsSources;
        AVX3PotentialSourceData _gpsPositionGroupData;
        GPSPositionSources* _pgpsPositionSources;

        // Model
        SystemModel* _pparentSystem;
        uint32_t _index;

    };

}
