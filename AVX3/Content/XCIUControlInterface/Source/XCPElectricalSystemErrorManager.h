#pragma once

#include "HJTypes/Types.h"
#include "XCProtocol/Protocol.h"
#include "HamRTime/Collections/List.h"
#include "AVX3SystemModel/Layout/Source/ListSource.h"

namespace AVX3
{
    class XCPElectricalSystemErrorManager
    {
    public:
        using ErrorItemT = HamJet::Models::SystemModels::AVX3::BaseErrorListItem<HamJet::Types::AVX3Types::ElectricalSystemSubCodeKey, HamJet::Types::AVX3Types::ElectricalSystemErrorID>;

        /// Send one of the messages in the queue.
        ///
        /// @attribute Handler(CommandTick, 25)
        ///
        static void Tick();

        /// @attribute Handler(ExternalNetwork0Established, Function)
        ///
        static void HandleExternalNetwork0Established( HamJet::Comms::Network::NetworkPortReference networkReference )
        {
            _networkReference = networkReference;
        }

    private:
        // The maximum number of errors we allow is a bit arbitrary. Currently the ElectricalSystemErrorController can
        // send up to 45 errors per ESIU. So the total number of unique errors would be 90. However, in practice we expect
        // the active number to be much lower.
        // The capacity here was chosen to allow all errors to be sent within 1s, at the current 25ms tick rate.
        static constexpr uint32_t _ErrorListCapacity = 80;
        static constexpr uint32_t _MaxErrorsPerPage = 2;
        static constexpr uint32_t _TicksPerCycle = _ErrorListCapacity / _MaxErrorsPerPage;

        using ErrorListT = HamJet::RTE::Collections::FixedSizeList<ErrorItemT, _ErrorListCapacity>;

        static void BuildErrorList();
        static bool UpdateErrorPage( HamJet::Protocols::XCProtocol::ErrorPage& page, uint32_t pageIndex );

        static ErrorListT _errorList;
        static uint32_t _tickCount;
        static HamJet::Comms::Network::NetworkPortReference _networkReference;
    };
}
