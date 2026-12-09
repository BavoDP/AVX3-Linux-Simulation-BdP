/// CCUControl-specific HMI
///

#pragma once

// Includes
#include "Node.h"
#include "GPIOIndicator.h"
#include "CombinedControlModelManager.h"
#include "BusStatus.h"
#include "AVX3NodeRecords/CCUControlNodeRecord.h"
#include "Generated/CCUControlDiagnostics.h"

#include "RecordedAddressesReporter.h"

#include "HJNetworkComms/NetworkPort.h"
#include "HJNetworkComms/NetworkService.h"


namespace AVX3
{
    // Types
    class CCUControl : public LeaderNode<DualNetworkMaximumNodes,
                                         CombinedControlModelManager,
                                         CCUControlDiagnostics>
    {
    public:
        /// Initialise node specific behaviour and HMI
        ///
        CCUControl();

        /// @see Node::NetworkStackDependentInit
        ///
        void NetworkStackDependentInit() override;

        /// Given a reference to the Binding Section of this Node's NodeRecord,
        /// and a Location, return the PropulsionLineBinding matching the Location.
        /// Returns a null pointer if the Location is not in the Node Record.
        ///
        static const CCUControlNodeRecord::BindingSection::PropulsionLineSection::PropulsionControllerData* FindPropulsionLine(
            const CCUControlNodeRecord::BindingSection& binding,
            HamJet::Types::HJTypes::PropulsionLineLocation location );

        /// Get a reference to the Binding Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static CCUControlNodeRecord::BindingSection& Binding();

        /// Get a reference to the Configuration Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static CCUControlNodeRecord::ConfigurationSection& Configuration();

        /// Get a pointer to the Context Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static CCUControlNodeRecord::ContextSection& Context();

        /// Get a reference to the Parameters Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static CCUControlNodeRecord::ParametersSection& Parameters();

        /// Get a reference to the ExpectedUnits Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static CCUControlNodeRecord::ExpectedUnitsSection& ExpectedCrossBusUnits();

        /// Read the last-polled position of the "Jet Position" switch.
        ///
        static HamJet::Types::HJTypes::PropulsionLineLocation LocationFromPositionSwitch()
        {
            return _lastReadPosition;
        }

        /// Returns if the switch is set to Single, which is not defined in HJTypes::PropulsionLineLocation
        ///
        static bool PositionSwitchIsSetToSingleJet()
        {
            return _positionSwitchIsSetToSingleJet;
        }

        /// Poll the "Jet Position" Switch, and take any appropriate house-keeping actions.
        /// Whenever this gets read and we're NOT Operational it will also update the CAN Ring Driver for its expected bridging 'Status' based on
        /// the Position Switch. This allows the switches to all get set correctly on an unbound system without needing to power-cycle.
        ///
        /// @attribute Handler(CommandTick, 100)
        ///
        static void CheckJetPositionSwitch();

        /// @attribute Handler(JetSetupCommandThyself, Function)
        static void JetSetupCommandThyself( uint32_t pgn, const HamJet::Protocols::BaseProtocol::BaseParameterPairs& parameterPairs,
                                            HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

        static bool GetRecordedAddresses( HamJet::Drivers::HWMap::CANPort port,
                                          uint8_t portIndex,
                                          HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                          RecordedAddressesReporter::AddressArray& recordedAddresses,
                                          uint8_t& recordedAddressesCount );

        static uint8_t GetCrossBusAddresses( BusStatus::AddressArray& recordedAddresses );


        /// Handle a request for the Unit Context
        ///
        /// @param sourceNetwork    The network on which the request was received
        /// @param sourceAddress    The source Address of the request
        /// @param ack              A reference to the acknowledgement message to be filled out by the function
        /// @return                 Whether or not to send the acknowledgement.
        ///
        /// @attribute Handler(Request, HamJet::Protocols::AVX3Protocol::PGNumber::PGNUnitContext)
        ///
        static bool HandleUnitContextRequest( HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                              HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                              HamJet::Protocols::ISO11783Protocol::AcknowledgementMessage& ack );

    protected:
        /// @see Node::NodeRecordStructure
        ///
        HamJet::Data::Utilities::IPackable& NodeRecordStructure() override { return _nodeRecord; }

        /// @see Node::CheckNodeRecordContent
        ///
        bool CheckNodeRecordContent() override;

        /// @see Node::NodeRecordVesselKey
        ///
        HamJet::Types::HJTypes::Key32 NodeRecordVesselKey() override;

        /// @see Node::HandleNewNodeRecord
        ///
        void HandleNewNodeRecord() override;

    private:
        /// CCUControl specific function to determine whether the node is override-able or not
        static bool IsOverrideable();
        static const HamJet::RTE::Patterns::Function<bool> _IsOverrideableFunction;

        static HamJet::Types::HJTypes::PropulsionLineLocation _lastReadPosition;

        /// Node Record
        CCUControlNodeRecord _nodeRecord;


        static HamJet::Types::HJTypes::PropulsionLineLocation ReadJetPositionSwitch();
        static bool _positionSwitchIsSetToSingleJet;

    };

}
// namespace AVX3
