/// Manages the Parameters and Configuration from the Node Record for the other classes in this Node.
///

#pragma once

// Includes
#include "ISO11783Protocol/ProtocolDefinitions.h"
#include "ISO11783Comms/AddressClaimSTM.h"
#include "HJTypes/Types.h"


// Types
namespace AVX3
{
    class XCIUControlInterfaceParameters
    {
    public:
        static void Init();

        // NOTE that all Function Instances are 1-based for XCP!
        static uint_fast8_t XCIInstance();
        static HamJet::Types::HJTypes::ControlStationName XCIName();
        static HamJet::Types::HJTypes::VesselPropulsionType PropulsionType();

        static bool IsArbitraryAddressCapable();
        static HamJet::Protocols::ISO11783Protocol::Address LowestAddress();
        static HamJet::Protocols::ISO11783Protocol::Address HighestAddress();
        static HamJet::Protocols::ISO11783Protocol::Address PreferredXCIAddress();
        static HamJet::Protocols::ISO11783Protocol::Address PreferredStationAddress( uint_fast8_t globalIndex );
        static HamJet::Protocols::ISO11783Protocol::Address PreferredWaterjetAddress( HamJet::Types::HJTypes::PropulsionLineLocation location );
        static HamJet::Protocols::ISO11783Protocol::Address PreferredEngineAddress( HamJet::Types::HJTypes::PropulsionLineLocation location );
        static HamJet::Protocols::ISO11783Protocol::Address AssociatedOperatorHMISourceAddress( uint_fast8_t globalOperatingPositionIndex );
        static HamJet::Protocols::ISO11783Protocol::Address PreferredElectricalSystemAlarmControllerAddress();

        static HamJet::Comms::ISO11783::AddressClaimSTM::Mode AddressClaimMode();

        static HamJet::Types::HJTypes::PercentageUnipolar ThrottleOutputEngageLimit( HamJet::Types::HJTypes::PropulsionLineLocation location );
        static HamJet::Types::HJTypes::PercentageUnipolar ThrottleOutputDisengageLimit( HamJet::Types::HJTypes::PropulsionLineLocation location );

        /// ThreeAxisControl Parameters
        static HamJet::Types::HJTypes::SignalBipolar ZeroInputDeadband();

        /// CAN Termination of External Bus
        static HamJet::Types::HJTypes::Discrete CAN1Termination();
        static HamJet::Types::HJTypes::Discrete CAN2Termination();

        static HamJet::Types::HJTypes::Velocity EHDUInterfaceVesselSpeedThreshold();

    private:
        // Private constructor as this is a static class
        XCIUControlInterfaceParameters() = delete;

        /// @attribute Trigger(NewParametersLoaded, Function)
        ///
        static void NewParametersLoaded();

    };

}
// namespace AVX3
