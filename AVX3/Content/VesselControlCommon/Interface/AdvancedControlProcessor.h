/// AdvancedControlProcessor
///
/// Given an AdvancedController system model item, can fill in the X and Y thrust demands in a set of RemotePropulsionVectorDemand messages
/// (one per propulsion line), and can also update a VesselVectorControlCapability message with the thrust-scaling factor applied during the
/// previous demand allocation.
/// Given a list of PropulsionLine system model items can fill in the Surge, Sway and Yaw fields of a VesselVectorFeedback message.
/// Also responsible for (re-)initialising the VesselModel whenever parameters are updated.
///

#pragma once

// Includes
#include "AVX3Protocol/Protocol.h"
#include "AVX3SystemModel/SystemModel.h"


namespace AVX3
{
    // Types

    class AdvancedControlProcessor
    {
    public:

        /// Handle new parameters loaded. Will re-initialise the VesselModel with the updated values.
        ///
        /// @attribute Handler(NewParametersLoaded, Function)
        ///
        static void HandleNewParametersLoaded();

        /// Handle measurements updated. Will re-initialise the VesselModel with the updated values.
        ///
        /// @attribute Handler(MeasurementsUpdated, Function)
        ///
        static void HandleMeasurementsUpdated();

        /// Given an AdvancedController and a List of PropulsionLine system model items,
        /// allocate the jet thrusts and fill in a set of RemotePropulsionVectorDemand messages.
        /// The Location, RequestingRemote, X, and Y fields will all be updated.
        /// If there is a problem such as that the VesselModel has not been initialised with valid problems,
        /// or the AdvancedController sources are non-functional then the demandMessages will NOT be updated.
        ///
        /// @param   pdemandMessages      Pointer to an array of RemotePropulsionVectorDemand messages to be updated.
        ///                               Array size must match the count of propulsion lines passed in.
        /// @param   pgearboxesDemands    Pointer to an array of Propulsion Line Gearbox demands.
        /// @param   demandMessagesCount  Size of the array passed in the first argument
        /// @param   advancedController   AdvancedController system model item, used to read the Surge/Sway/Yaw inputs
        /// @param   propulsionLines      Vector of PropulsionLine system model items
        ///
        /// @return true if the messages are all updated successfully
        ///
        static bool UpdatePropulsionVectorDemandMessages( HamJet::Protocols::AVX3Protocol::RemotePropulsionVectorDemand* pdemandMessages,
                                                          HamJet::Types::HJTypes::GearboxState* pgearboxesDemands,
                                                          uint32_t demandMessagesCount,
                                                          HamJet::Models::SystemModels::AVX3::AdvancedController& advancedController,
                                                          HamJet::Models::SystemModels::AVX3::SystemModel::PropulsionLineVector& propulsionLines );

        /// Update the given VesselVectorCapability message with the thrust-scaling factor used in the
        /// most recent demand allocation (which happens during a call to UpdatePropulsionVectorDemandMessages
        ///
        /// @param   capabilityMessage   Message to be updated
        ///
        static void UpdateVesselVectorCapabilityMessage( HamJet::Protocols::AVX3Protocol::VesselVectorControlCapability& capabilityMessage );

        /// Given a set of PropulsionLine system model items, calculate the vessel thrust
        /// and update the given VesselVectorFeedback message
        /// If there is a problem such as that the VesselModel has not been initialised with valid problems,
        /// or the relevant PropulsionLine Feedback sources are non-functional then the demandMessages will NOT be updated.
        ///
        /// @param   vesselVectorFeedback   Message to be updated.
        /// @param   propulsionLines        Vector of PropulsionLine system model items
        ///
        /// @return true if the message is updated successfully
        ///
        static bool UpdateVectorFeedbackMessage( HamJet::Protocols::AVX3Protocol::VesselVectorFeedback& vesselVectorFeedback,
                                                 HamJet::Models::SystemModels::AVX3::SystemModel::PropulsionLineVector& propulsionLines );

    private:

        static HamJet::Types::HJTypes::ControlAllocationMethod _currentAllocationMethod;
        static HamJet::Types::HJTypes::UnityScalar _lastThrustScalingFactor;

        static void UpdateVesselModel();

    };
}
// namespace AVX3
