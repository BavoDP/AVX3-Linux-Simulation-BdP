#include "HJECSModel/ServerSide.h"
#include "HJECSModel/Binding.h"
#include "HJDataUtilities/Utilities.h"
#include "HJInternetComms/FixedSizeTCPServer.h"
#include "HJDataUtilities/Convert.h"

using namespace HamJet::Models::System::HJECS::Server;

using namespace HamJet::Models::System::HJECS::Binding;

using namespace HamJet::Comms::Modbus;
using namespace HamJet::Comms::Internet;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;

namespace
{
    static constexpr uint32_t _MaximumClientCount = 1;
    static constexpr HamJet::Comms::Internet::TCPSocket::PortNumber _Port = 502;
    static constexpr auto _AddressSpace = HamJet::Comms::Modbus::ModbusTCPServer::AddressSpaceConfiguration::Sparse;

    // Group together the Modbus TCP Server and the raw TCP Server lifetimes,
    // so that construction and destruction happen cleanly and in the right order.
    struct FixedSizeModbusTCPServer
    {
        FixedSizeModbusTCPServer() :
            _tcpServer( _Port ),
            _modbus( _tcpServer, _AddressSpace )
        {}

        HamJet::Comms::Modbus::ModbusTCPServer& Get() { return _modbus; }

    private:
        HamJet::Comms::Internet::FixedSizeTCPServer<_MaximumClientCount> _tcpServer;
        HamJet::Comms::Modbus::ModbusTCPServer _modbus;
    };

    class ElectricalSystemControllerBinder : public ElectricalSystemController::Binder
    {
    public:
        HamJet::Models::System::ModbusSourceBinding BindRegister( ElectricalSystemController::BindingFields field ) const override
        {
            const auto& binding = Default::ElectricalSystemControllerBinding;
            switch ( field )
            {
                case ElectricalSystemController::BindingFields::ECSLiveCounter:
                    return { false, binding.ECSLiveCounter, 0 };
                case ElectricalSystemController::BindingFields::VersionMajor:
                    return { false, binding.VersionMajor, 0 };
                case ElectricalSystemController::BindingFields::VersionMinor:
                    return { false, binding.VersionMinor, 0 };
                case ElectricalSystemController::BindingFields::VersionPatch:
                    return { false, binding.VersionPatch, 0 };
                case ElectricalSystemController::BindingFields::AVXLiveCounter:
                    return { false, binding.AVXLiveCounter, 0 };
                default:
                    return HamJet::Models::System::ModbusSourceBinding{ false };
            }
        }
    };

    struct Version
    {
        HJTypes::ValidatedUInt16 Major;
        HJTypes::ValidatedUInt16 Minor;
        HJTypes::ValidatedUInt16 Patch;
    };

    const Version version
    {
        .Major = HJTypes::ValidatedUInt16::FromConstant( 255 ),
        .Minor = HJTypes::ValidatedUInt16::FromConstant( 0 ),
        .Patch = HJTypes::ValidatedUInt16::FromConstant( 3 )
    };

    void Example()
    {
        // Build Model:
        HJECSModel model;
        ElectricalSystem electricalSystem{ HJTypes::ElectricalSystemScope::Port };
        ElectricalSystemControllerBinder binder{};
        FixedSizeModbusTCPServer server;
        ElectricalSystemController esc{ binder, server.Get() };

        electricalSystem.AddElectricalSystemController( esc );
        model.AddElectricalSystem( electricalSystem );


        // Populate the Sources, using the mutable model:
        {
            // We just made the model so we know this is valid.
            // Real applications should be a bit more cautious:
            auto& esc = *( model.System( 0 )->Controller( 0 ) );

            // Sources are updated by calling Set:
            esc.VersionMajor().Set( version.Major );
            esc.VersionMinor().Set( version.Minor );
            esc.VersionPatch().Set( version.Patch );

            // We can also access the Value directly.
            // We can do things like increment our live counter by both getting and setting, if we wanted to.
            // In the application we'd usually store it separately, this just shows we have full access:
            auto& liveCounter = esc.ECSLiveCounter();
            liveCounter.Set( AddWithWrap( liveCounter.Value(), HJTypes::ValidatedUInt16::FromConstant( 1 ) ) );

            // We can also call Set on Sinks, but it's called "Reset" to make it less likely that a Server application
            // mistakes a Sink for a Source and sets it inappropriately.
            esc.AVXLiveCounter().Reset( Zero<HJTypes::ValidatedUInt16> );
        }


        // We have access to values with a const model, especially our Sinks which we will only
        // need to access as const most of the time:
        {
            const auto& constModel = model;
            // Real applications should be a bit more cautious:
            const auto& esc = *( constModel.System( 0 )->Controller( 0 ) );

            // We can read back out the value of our Sources:
            Version reported
            {
                .Major = esc.VersionMajor().Value(),
                .Minor = esc.VersionMinor().Value(),
                .Patch = esc.VersionPatch().Value(),
            };

            // We can check the value of Sinks that may have been written to by Clients:
            const auto& liveCounter = esc.AVXLiveCounter();
            HJTypes::ValidatedUInt16 avxLiveCounter = liveCounter.Value();

            if ( !liveCounter.IsFitted() )
            {
                // We were still able to access the value, and we can Set it, but it's not exposed via the Server to any Clients.
                // This can toggle functionality: given consistent Binding we know that the Client is not configured to use this Sink,
                // and given inconsistent Binding there's nothing we can do about it anyway.
                // In this scenario for example, we should probably not trigger AVX live counter expiry.
            }
        }
    }
}