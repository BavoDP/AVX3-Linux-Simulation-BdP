#pragma once

#include "DanfossECSTypes/Types.h"
#include "HJDataUtilities/Discretionary.h"

namespace HamJet::Models::System::DanfossECS
{
    using DiscretionaryTemperature = HamJet::Data::Utilities::Discretionary<HamJet::Types::DanfossECSTypes::Temperature>;

    class IConverter
    {

    public:

        // V1 Only
        virtual DiscretionaryTemperature HighestTemperature() const = 0;

        // V2 Only
        virtual DiscretionaryTemperature JunctionTemperature() const = 0;
        virtual DiscretionaryTemperature BasePlateTemperature() const = 0;

        // Model
        virtual HamJet::Types::HJTypes::OperationalStatus OperationalStatus() const = 0;
        virtual bool HasFault() const = 0;
        virtual bool IsInLocal() const = 0;

        /// Returns:
        ///    - On if the fuse is OK, with no known fault
        ///    - Off if the fuse has a fault (is open circuit)
        ///    - NotFitted if the registers to determine the fuse state are not fitted
        ///    - Error if the registers are fitted but the value cannot be determined (e.g. due to a communication error)
        ///
        /// Note - Fuse faults are recorded both in Status and Fault registers.
        /// The Status flag will clear as soon as the fuse is healed, but the Fault flag will latch until the fuse
        /// is healed AND the latched fault is cleared by a Danfoss component reset.
        /// This function uses the Status flag to determine the fuse state, so will show the instantaneous state.
        /// HasFault() and Alarms based off the Fault registers however will continue to show a fault until the latched fault is cleared.
        /// http://hamctl/trac/ticket/10507
        ///
        virtual HamJet::Types::HJTypes::Discrete FuseState() const = 0;

        virtual HamJet::Types::HJTypes::MonitoredStatus JunctionTemperatureStatus() const = 0;
        virtual HamJet::Types::HJTypes::MonitoredStatus BasePlateTemperatureStatus() const = 0;
        virtual HamJet::Types::HJTypes::MonitoredStatus HighestTemperatureStatus() const = 0;

        /// Disconnector State
        /// Only really relevant to Propulsion Inverters, but putting a default implementation
        /// in the base class allows us to treat all converters the same when populating EHDU status messages
        ///
        virtual HamJet::Types::HJTypes::SwitchState DisconnectorState() const { return HamJet::Types::HJTypes::SwitchState::NotFitted; }
    };
}

