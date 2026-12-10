/// ESIU Control Interface Corvus ESS Model Manager
///
/// Manages the model of the Corvus ESS that an CorvusESS has
///

// Includes
#include <type_traits>
#include "HamRTime/Diagnostics/Trace.h"
#include "SystemModelBase/LostFunctionalityVisitor.h"

#include "ESIUControlInterface.h"
#include "ESIUControlInterfaceParameters.h"
#include "LayoutBinder.h"
#include "OperatingConditionManager.h"

#include "CorvusESSModelManager.h"
#include "Utilities.h"

using namespace HamJet::Comms::Modbus;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Models::System::CorvusESS;
using namespace HamJet::Models::System;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Collections;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;

using namespace AVX3;

namespace
{
    template<typename LayoutT, typename SectionEnumT>
    auto MakeBinder( const LayoutT& layout, SectionEnumT section,
                     HoldingRegisterAddress baseAddress = Zero<HoldingRegisterAddress> )
    {
        // Corvus always use Holding Registers for Read Only.
        return LayoutBinder<LayoutT>{ layout,
                                      ExternalElectricalSystemFunctionSubSection{ static_cast<ExternalElectricalSystemFunctionSubSection::BaseT>( section ) },
                                      true,
                                      baseAddress };
    }

    // Only works with plain, unsigned integer types. Use BaseT to use with a numeric type.
    // Properly handles the case where a+b would exceed the numeric maximum for their type, compared to adding and then checking.
    // If either value is already above the maximum, will also return true (not possible if the maximum is already the numeric limit).
    // Extending this function for signed integers and automatically handling numeric types is possible, but not necessary here.
    template<typename T>
    bool AdditionWouldExceed( T a, T b, T maximum )
    {
        static_assert( std::is_integral_v<T> == true, "This implementation is only correct for unsigned integers" );
        static_assert( std::is_signed_v<T> == false, "This implementation is only correct for unsigned integers" );
        // if a > maximum then we need to check that first, otherwise ( maximum - a ) will underflow.
        // if b > maximum then b > ( maximum - a ) is also guaranteed, for all a. So no need to check b twice.
        return ( a > maximum ) || ( b > ( maximum - a ) );
    }

    void Increment( IPv4Address& address, IPv4Address increment )
    {
        // All IP Addresses are "In Range", the one to watch out for is an increment of
        // 0.0.0.0, which is valid and effectively means "Not Fitted", in which case the IP
        // Address should not be incremented (instead, we'd expect the port to be incremented).
        // So, with no check, the code below does exactly what is intended anyway.
        address.Address0 += increment.Address0;
        address.Address1 += increment.Address1;
        address.Address2 += increment.Address2;
        address.Address3 += increment.Address3;
    }

    void Increment( InternetPort& port, InternetPort increment )
    {
        // It is valid to have a Not Fitted increment, in which case the port will not be incremented,
        // and we'd expect the IP Address to be incremented instead.
        if ( IsInRange( increment ) )
        {
            port = port + increment;
        }
    }


    bool AnyIPAddressWouldExceedMaximum( IPv4Address ipAddress, IPv4Address increment, uint32_t count )
    {
        // The Base address is used for the first BSC, so if there are `count` BSC then we only need to increment `count-1` times
        // to create that many new IP:Port assignments. Each loop is checking if the *next* assignment is valid. So start from 1.
        for ( uint32_t i = 1; i < count; i++ )
        {
            static constexpr uint8_t MaximumIPByteValue = UINT8_MAX;
            if ( AdditionWouldExceed( ipAddress.Address0, increment.Address0, MaximumIPByteValue ) ||
                 AdditionWouldExceed( ipAddress.Address1, increment.Address1, MaximumIPByteValue ) ||
                 AdditionWouldExceed( ipAddress.Address2, increment.Address2, MaximumIPByteValue ) ||
                 AdditionWouldExceed( ipAddress.Address3, increment.Address3, MaximumIPByteValue ) )
            {
                return true;
            }

            Increment( ipAddress, increment );
        }
        // All OK:
        return false;
    }

    bool AnyPortWouldExceedMaximum( InternetPort port, InternetPort increment, uint32_t count )
    {
        // The Base address is used for the first BSC, so if there are `count` BSC then we only need to increment `count-1` times
        // to create that many new IP:Port assignments. Each loop is checking if the *next* assignment is valid. So start from 1.
        for ( uint32_t i = 1; i < count; i++ )
        {
            // "Not Fitted" (or any other OOR value) is treated by Increment as 0. This lets the Parameter validly be set to either
            // "Not Fitted" or 0 when the Port does not increment (and instead, the IP address is incremented).
            // We need our validation logic to take this into account too, otherwise we will reject valid configurations.
            const auto incrementValue = Utilities::InRangeValueOrFallback( increment, Zero<InternetPort> ).BaseValue();
            if ( AdditionWouldExceed( port.BaseValue(), incrementValue, { InternetPort::Maximum } ) )
            {
                return true;
            }

            Increment( port, increment );
        }
        // All OK:
        return false;
    }

    using UniqueTCPSocketVector = FixedSizeVector<HamJet::Comms::Internet::TCPSocket,
        ESIUControlInterfaceNodeRecord::BindingSection::CorvusESSSection::MaximumBatterySystemControllersCount * 2>;

    bool DetectOverlapAndAddIfNot( IPv4Address ipAddress, InternetPort port, UniqueTCPSocketVector& unique )
    {
        if ( ipAddress != IPv4Address::Invalid && IsInRange( port ) )
        {
            if ( std::any_of( unique.begin(), unique.end(),
                              [=]( const HamJet::Comms::Internet::TCPSocket socket )
                              {
                                  return socket.Address == ipAddress && socket.Port == port;
                              } ) )
            {
                // Overlap!
                return true;
            }
            else
            {
                // Assume this is correctly sized (it had better be): if it's not, it's a programming error, not a data error
                const bool added = unique.Add( { ipAddress, static_cast<uint16_t>( port.BaseValue() ) } );
                _DEBUG_ASSERT_( added );
                // No overlap
                return false;
            }
        }
        // Didn't add, but that's OK
        return false;
    }

    bool AnyIPAddressPortCombinationWouldOverlap( IPv4Address ipAddressA, InternetPort portA,
                                                  IPv4Address ipAddressB, InternetPort portB,
                                                  IPv4Address incrementIPAddress, InternetPort incrementPort,
                                                  uint32_t count )
    {
        // It is difficult to detect by analysis whether there is any overlap.
        // We are effectively searching for overlap between two 2D vectors, but only at discrete points.
        // This would be simpler if only one of the IP or Port could increment, but we do allow both to increment
        // at the same time.
        // 148 bytes, so make it static just to avoid putting it on the stack.
        static UniqueTCPSocketVector unique;
        // It's static, so will only be empty the first time around. Clear out any data from the last time this check ran.
        unique.Clear();

        // This is checking each Address, so we start from 0 and increment the normal `count` times
        for ( uint32_t i = 0; i < count; i++ )
        {
            // We do NOT want short-circuiting
            const bool aOverlaps = DetectOverlapAndAddIfNot( ipAddressA, portA, unique );
            const bool bOverlaps = DetectOverlapAndAddIfNot( ipAddressB, portB, unique );
            if ( aOverlaps || bOverlaps )
            {
                return true;
            }
            Increment( ipAddressA, incrementIPAddress );
            Increment( ipAddressB, incrementIPAddress );
            Increment( portA, incrementPort );
            Increment( portB, incrementPort );
        }
        // All OK:
        return false;
    }
}

const char* CorvusESSModelManager::ParametersAreSupported( const CorvusESSBindingSection& binding, const BSCModbusParameterData& parameters )
{
    // The count and increments are the same for both Primary and Secondary:
    const auto count = binding.BatterySystemControllersCount;
    const auto incrementIPAddress = parameters.IncrementIPAddress;
    const auto incrementPort = parameters.IncrementPort;

    // It is OK to not have an Increment, if there is only 1 BSC:
    if ( ( count > 1 ) && ( incrementIPAddress == IPv4Address::Invalid ) && !IsInRange( incrementPort ) )
    {
        return "Invalid: No IP Address or TCP Port Increment Specified for Corvus ESS Battery System Controllers";
    }

    // Primary:
    {
        auto ipAddress = parameters.BaseIPAddress;
        auto port = parameters.BasePort;

        // It is OK to not have any IP Address, if there are no BSCs
        // This probably isn't a working system, but that isn't our problem to catch here.
        if ( ( count > 0 ) && ( ( ipAddress == IPv4Address::Invalid ) || !IsInRange( port ) ) )
        {
            return "Invalid: Missing Base IP Address and/or TCP Port for Corvus ESS Battery System Controllers";
        }

        if ( AnyIPAddressWouldExceedMaximum( ipAddress, incrementIPAddress, count ) )
        {
            return "Invalid: Corvus ESS Battery System Controller IP Address would exceed the maximum (255)";
        }
        if ( AnyPortWouldExceedMaximum( port, incrementPort, count ) )
        {
            return "Invalid: Corvus ESS Battery System Controller Port would exceed the maximum (65535)";
        }
    }

    // Secondary:
    {
        auto ipAddress = parameters.SecondaryBaseIPAddress;
        auto port = parameters.SecondaryBasePort;

        // It is OK to not have any IP Address, this just means there is no secondary BSC provided.
        // If there is an IP Address, the port should be valid, but that's checked by FS,
        // and isn't our problem to catch (we will handle it elegantly anyway).
        if ( ( ( ipAddress != IPv4Address::Invalid ) && IsInRange( port ) ) )
        {
            if ( AnyIPAddressWouldExceedMaximum( ipAddress, incrementIPAddress, count ) )
            {
                return "Invalid: Corvus ESS Battery System Controller Backup IP Address would exceed the maximum (255)";
            }
            if ( AnyPortWouldExceedMaximum( port, incrementPort, count ) )
            {
                return "Invalid: Corvus ESS Battery System Controller Backup Port would exceed the maximum (65535)";
            }
        }
    }

    // Overlap:
    {
        // We require a unique combination of IP Address and Port for each Modbus TCP Client,
        // as we can't have multiple TCP Clients talking on the same TCP connection.
        // It is perfectly fine for the IP Addresses to be the same, if the ports are different, and vice versa.
        if ( AnyIPAddressPortCombinationWouldOverlap( parameters.BaseIPAddress, parameters.BasePort,
                                                      parameters.SecondaryBaseIPAddress, parameters.SecondaryBasePort,
                                                      parameters.IncrementIPAddress, parameters.IncrementPort,
                                                      count ) )
        {
            return "Invalid: Corvus ESS Battery System Controller IP:Port combination would overlap";
        }
    }

    // All OK
    return nullptr;
}

void CorvusESSModelManager::HandleNewParametersLoaded()
{
    CorvusESSModelManager::Instance().UpdateSystemModel();
}

void CorvusESSModelManager::Tick()
{
    if ( !Exists() )
    {
        return;
    }
    auto& instance = Instance();

    // Tick the interfaces, providing the matching Battery String Group from the model for each interface:
    uint32_t iBSC = 0;
    for ( auto& interface : instance._interfaces )
    {
        auto* pbatteryStringGroup = instance._model.BatteryStringGroups().ItemIfExists( iBSC++ );
        _DEBUG_ASSERT_( pbatteryStringGroup != nullptr );
        if ( pbatteryStringGroup != nullptr )
        {
            interface.Tick( *pbatteryStringGroup );
        }
    }
}

void CorvusESSModelManager::UpdateSystemModel()
{
    if ( ( OperatingConditionManager::OperatingConditionState() != OperatingConditionSTM::State::Stopped ) &&
         ( OperatingConditionManager::OperatingConditionState() != OperatingConditionSTM::State::FunctionalInitialisation ) )
    {
        // We're being asked to update the SystemModel, but we're not Stopped or in Functional-Initialisation.... BAD!
        _DEBUG_ASSERT_( false );
        Trace::WriteLine( "CorvusESSModelManager::UpdateSystemModel() called when not in Stopped or FunctionalInitialisation state!" );
        return;
    }

    // Clear ourselves out
    ClearModel();
    // Build the new Model...

    if ( ESIUControlInterface::NodeRecordExists() &&
         ESIUControlInterface::Binding().CorvusESSIsFitted )
    {
        // Build a new Corvus ESS Model from Binding Data.
        BuildSystemModel();

        for ( auto& interface : _interfaces )
        {
            interface.StartPollingClients();
        }
    }

    CorvusESSModelUpdated();
}

const ModbusTCPClientDiagnostics* CorvusESSModelManager::ClientDiagnostics( DiagnosticInstance instance ) const
{
    const auto* pinterface = _interfaces.ItemIfExists( instance );
    if ( pinterface == nullptr )
    {
        // Out of range Diagnostic Request.
        return nullptr;
    }

    // Note: May still be nullptr in some scenarios
    return static_cast<const ModbusTCPClientDiagnostics*>( pinterface->Active().Client() );
}

bool CorvusESSModelManager::AnyInterfaceCommunicationStatusIs( InterfaceStatus status ) const
{
    return  std::any_of( std::begin( _interfaces ), std::end( _interfaces ),
                         [=]( const RedundantModbusInterface& interface )
                         {
                             return interface.CommunicationStatus() == status;
                         } );
}

bool CorvusESSModelManager::AnyInterfaceConnectionStatusIs( InterfaceStatus status ) const
{
    return  std::any_of( std::begin( _interfaces ), std::end( _interfaces ),
                         [=]( const RedundantModbusInterface& interface )
                         {
                             return interface.ConnectionStatus() == status;
                         } );
}

bool CorvusESSModelManager::AnyInterfaceConnectionReliabilityStatusIs( InterfaceStatus status ) const
{
    return  std::any_of( std::begin( _interfaces ), std::end( _interfaces ),
                         [=]( const RedundantModbusInterface& interface )
                         {
                             return interface.ConnectionReliabilityStatus() == status;
                         } );
}

bool CorvusESSModelManager::AnyInterfaceBSCStatusIs( InterfaceStatus status ) const
{
    return  std::any_of( std::begin( _interfaces ), std::end( _interfaces ),
                         [=]( const RedundantModbusInterface& interface )
                         {
                             return interface.BSCStatus() == status;
                         } );
}

bool CorvusESSModelManager::AnyInterfaceHasBSCCommunications() const
{
    return  std::any_of( std::begin( _interfaces ), std::end( _interfaces ),
                         [=]( const RedundantModbusInterface& interface )
                         {
                             const auto connectionStatus = interface.ConnectionStatus();
                             const auto communicationStatus = interface.CommunicationStatus();
                             return ( connectionStatus != InterfaceStatus::LostFunctionality ) &&
                                    ( communicationStatus != InterfaceStatus::LostFunctionality );
                         } );
}

void CorvusESSModelManager::ClearModel()
{
    _interfaces.Clear();

    // Clear all of the SystemModel's Lists
    _model.Clear();
    // Reset heap
    _modelItemHeap.Clear();
    _modbusClientHeap.Clear();
}

void CorvusESSModelManager::PrepareModbusInterfaces()
{
    auto primaryIPAddress = ESIUControlInterfaceParameters::BSCBaseIPAddress();
    auto primaryPort = ESIUControlInterfaceParameters::BSCBaseModbusTCPPort();

    auto secondaryIPAddress = ESIUControlInterfaceParameters::BSCSecondaryBaseIPAddress();
    auto secondaryPort = ESIUControlInterfaceParameters::BSCSecondaryBaseModbusTCPPort();

    const auto incrementIPAddress = ESIUControlInterfaceParameters::BSCIncrementIPAddress();
    const auto incrementPort = ESIUControlInterfaceParameters::BSCIncrementModbusTCPPort();


    const auto& corvusESSSection = ESIUControlInterface::Binding().CorvusESS;

    // It is assumed that the interfaces have been cleared before this is called
    _DEBUG_ASSERT_( _interfaces.IsEmpty() );
    for ( uint32_t iBSC = 0; iBSC < corvusESSSection.BatterySystemControllersCount; iBSC++ )
    {
        _interfaces.Add(
            {
                _modbusClientHeap,
                primaryIPAddress, primaryPort,
                secondaryIPAddress, secondaryPort,
                ESIUControlInterfaceParameters::BSCModbusTCPMaximumRequestGap(),
                ESIUControlInterfaceParameters::BSCModbusTCPTargetCycleTime(),
            } );

        Increment( primaryIPAddress, incrementIPAddress );
        Increment( primaryPort, incrementPort );

        Increment( secondaryIPAddress, incrementIPAddress );
        Increment( secondaryPort, incrementPort );
    }
}

void CorvusESSModelManager::BuildSystemModel()
{
    _model.SetScope( ESIUControlInterface::Binding().CorvusESS.Context.Scope );
    Trace::WriteLineIf( _Trace, "Building CorvusESS Model" );

    PrepareModbusInterfaces();

    // Build the Battery Strings
    BatteryStringGroup* pcurrentStringGroup = nullptr;
    ModbusTCPClient* pcurrentClient = nullptr;
    const auto& corvusESSSection = ESIUControlInterface::Binding().CorvusESS;

    for ( uint8_t iString = 0; iString < corvusESSSection.BatteryStringsCount; iString++ )
    {
        const auto& stringBinding = corvusESSSection.BatteryStrings[iString].Binding;

        // Build string groups. Battery strings within a group all have common StringGroup IDs and are co-located
        // in the NodeRecord.
        if ( pcurrentStringGroup == nullptr || stringBinding.BatteryString.StringGroup != pcurrentStringGroup->StringGroupIndex() )
        {
            // We need a new string group, see if we can make one.
            // Setting to nullptr will be a no-op if the current string group was already nullptr,
            // but is needed for the case where we've encountered a new StringGroupIndex for the next block to handle failures properly.
            pcurrentStringGroup = nullptr;
            pcurrentClient = nullptr;

            // Each StringGroup is controlled by a separate BatterySystemController, so we should have a client for each StringGroup.
            const auto stringGroupIndex = stringBinding.BatteryString.StringGroup.BaseValue();
            if ( auto* pinterface = _interfaces.ItemIfExists( stringGroupIndex );
                 pinterface == nullptr )
            {
                Trace::WriteLineIf( _Trace, "Failed to acquire Modbus client, index %d exceeds maximum clients", stringGroupIndex );
                _DEBUG_ASSERT_( false );
            }
            else if ( auto* pprimaryClient = pinterface->PrimaryClient();
                      pprimaryClient == nullptr )
            {
                Trace::WriteLineIf( _Trace, "Failed to acquire Modbus client, no IP or Port for Corvus BSC index %d", stringGroupIndex );
                _DEBUG_ASSERT_( false );
            }
            else
            {
                // Construct a BatteryStringGroup, which will also construct the BSC.
                if ( IsGen1Interface() )
                {
                    pcurrentStringGroup = BuildGen1BatteryStringGroup( stringBinding.BatteryString.StringGroup, *pprimaryClient );
                }
                else if ( IsGen4Interface() )
                {
                    // Note: Secondary Client is optionally fitted, we don't need to check.
                    pcurrentStringGroup = BuildGen4BatteryStringGroup( stringBinding.BatteryString.StringGroup, *pprimaryClient,
                                                                       pinterface->SecondaryClient() );

                    if ( pcurrentStringGroup != nullptr )
                    {
                        auto* pstack = BuildGen4BatteryStack( stringGroupIndex, *pprimaryClient );
                        if ( pstack != nullptr )
                        {
                            _model.AddBatteryStack( *pstack );
                            pcurrentStringGroup->AddBatteryStack( *pstack );
                        }
                    }
                }
                if ( pcurrentStringGroup != nullptr )
                {
                    // We only set this if the current string group successfully built.
                    // It is set to the primary client, only the primary client is used for building individual strings
                    pcurrentClient = pprimaryClient;

                    _model.AddBatteryStringGroup( *pcurrentStringGroup );
                    Trace::WriteLineIf( _Trace, "Add Battery String Group %d", pcurrentStringGroup->StringGroupIndex() );
                }
            }
        }

        // Now, using the string group that may be newly created, or created in an earlier loop:
        // From the logic above, it should be impossible for pcurrentStringGroup to be non-null, with no matching pcurrentClient
        _DEBUG_ASSERT_( ( pcurrentStringGroup != nullptr ) == ( pcurrentClient != nullptr ) );
        if ( ( pcurrentStringGroup != nullptr ) && ( pcurrentClient != nullptr ) )
        {
            BatteryString* pbatteryString = nullptr;
            if ( IsGen1Interface() )
            {
                pbatteryString = BuildGen1BatteryString( iString, *pcurrentClient, pcurrentStringGroup->BatterySystemController() );
            }
            else if ( IsGen4Interface() )
            {
                pbatteryString = BuildGen4BatteryString( iString, *pcurrentClient, pcurrentStringGroup->BatterySystemController() );
            }

            if ( pbatteryString != nullptr )
            {
                _model.AddBatteryString( *pcurrentStringGroup, *pbatteryString );
                Trace::WriteLineIf( _Trace, "Add Battery String" );
            }
        }
    }
}

bool CorvusESSModelManager::InterfaceHasStatus( const BatteryStringGroupCycler& cycler, const InterfaceStatus status )
{
    if ( !HamJet::Types::IsValid( cycler.Scope() ) )
    {
        return false;
    }
    // We don't intend to support multiple Energy Storage Systems on a single ESIU, but if we ever did, this code would need to change.
    if ( cycler.Scope() != _model.Scope() )
    {
        // Should never happen, but just in case:
        _DEBUG_ASSERT_( false );
        return false;
    }
    // Interfaces are ordered in line with the String Group instances
    if ( const auto* pinterface = _interfaces.ItemIfExists( cycler.StringGroup() );
         pinterface != nullptr )
    {
        return ( pinterface->ConnectionStatus() == status ||
                 pinterface->CommunicationStatus() == status ||
                 pinterface->BSCStatus() == status );
    }

    return false;
}

bool CorvusESSModelManager::InterfaceRedundancyLost( const BatteryStringGroupCycler& cycler )
{
    return InterfaceHasStatus( cycler, InterfaceStatus::LostRedundancy );
}

bool CorvusESSModelManager::InterfaceFunctionalityLost( const BatteryStringGroupCycler& cycler )
{
    return InterfaceHasStatus( cycler, InterfaceStatus::LostFunctionality );
}

bool CorvusESSModelManager::IsGen1Interface()
{
    if ( ESIUControlInterface::NodeRecordExists() )
    {
        return ESIUControlInterface::Binding().CorvusESS.Context.ModbusInterfaceVersion == CorvusESSTypes::ModbusInterfaceVersion::Gen1;
    }
    return false;
}

bool CorvusESSModelManager::IsGen4Interface()
{
    if ( ESIUControlInterface::NodeRecordExists() )
    {
        return ESIUControlInterface::Binding().CorvusESS.Context.ModbusInterfaceVersion == CorvusESSTypes::ModbusInterfaceVersion::Gen4;
    }
    return false;
}

BatteryStringGroup* CorvusESSModelManager::BuildGen1BatteryStringGroup( uint8_t stringGroupIndex, ModbusTCPClient& client )
{
    const auto& corvusESSSection = ESIUControlInterface::Binding().CorvusESS;

    if ( corvusESSSection.Gen1BatterySystemControllerIsFitted &&
         stringGroupIndex < corvusESSSection.BatterySystemControllersCount )
    {
        auto& bscBinding = corvusESSSection.BatterySystemControllers[stringGroupIndex].Binding.BatterySystemController;

        auto layoutBinder = MakeBinder( corvusESSSection.Gen1BatterySystemController.Layout,
                                        CorvusESSTypes::BatterySystemControllerSubSections::Layout,
                                        bscBinding.BaseAddress );

        auto* bsc = new( _modelItemHeap ) BatterySystemController( bscBinding.GlobalIndex, layoutBinder, client );

        if ( bsc != nullptr )
        {
            // No Backup Battery System Controller for Gen1
            return new( _modelItemHeap ) BatteryStringGroup( stringGroupIndex, *bsc, nullptr );
        }
        else
        {
            Trace::WriteLine( "Error: Failed to build Corvus Gen1 BSC." );
            _DEBUG_ASSERT_( false );
            return nullptr;
        }
    }
    else
    {
        Trace::WriteLine( "Error: CorvusGen1 system is fitted but Gen1 BSC was not fitted." );
        _DEBUG_ASSERT_( false );
        return nullptr;
    }
}

BatteryStringGroup* AVX3::CorvusESSModelManager::BuildGen4BatteryStringGroup( uint8_t stringGroupIndex, ModbusTCPClient& client, ModbusTCPClient* psecondaryClient )
{
    const auto& corvusESSSection = ESIUControlInterface::Binding().CorvusESS;

    if ( corvusESSSection.Gen4BatterySystemControllerIsFitted &&
         stringGroupIndex < corvusESSSection.BatterySystemControllersCount )
    {
        auto& bscBinding = corvusESSSection.BatterySystemControllers[stringGroupIndex].Binding.BatterySystemController;

        auto layoutBinder = MakeBinder( corvusESSSection.Gen4BatterySystemController.Layout,
                                        CorvusESSTypes::BatterySystemControllerSubSections::Layout,
                                        bscBinding.BaseAddress );
        auto faultsLayoutBinder = MakeBinder( corvusESSSection.Gen4BatterySystemController.FaultsLayout,
                                              CorvusESSTypes::BatterySystemControllerSubSections::Faults,
                                              bscBinding.FaultsAddress );

        auto* bsc = new( _modelItemHeap ) BatterySystemController( bscBinding.GlobalIndex, layoutBinder, faultsLayoutBinder, client );

        if ( bsc != nullptr )
        {
            // If we have a secondary Client, use that as the initial client for a BackupBatterySystemController.
            // When we switch the active interface, we will swap which client is used for the main and backup model items.
            auto* pbackup = ( psecondaryClient != nullptr ) ?
                new( _modelItemHeap ) BackupBatterySystemController( bscBinding.GlobalIndex, layoutBinder, *psecondaryClient ) :
                nullptr;

            return new( _modelItemHeap ) BatteryStringGroup( stringGroupIndex, *bsc, pbackup );
        }
        else
        {
            Trace::WriteLine( "Error: Failed to build Corvus Gen4 BSC." );
            _DEBUG_ASSERT_( false );
            return nullptr;
        }
    }
    else
    {
        Trace::WriteLine( "Error: CorvusGen4 system is fitted but Gen4 BSC was not fitted." );
        _DEBUG_ASSERT_( false );
        return nullptr;
    }
}

BatteryString* CorvusESSModelManager::BuildGen1BatteryString( uint8_t stringIndex, ModbusTCPClient& client, const BatterySystemController& controller )
{
    const auto& corvusESSSection = ESIUControlInterface::Binding().CorvusESS;

    if ( corvusESSSection.Gen1BatteryStringIsFitted &&
         stringIndex < corvusESSSection.BatteryStringsCount )
    {
        auto& stringBinding = corvusESSSection.BatteryStrings[stringIndex].Binding.BatteryString;

        const auto& stringLayout = corvusESSSection.Gen1BatteryString.Layout;
        auto layoutBinder = MakeBinder( corvusESSSection.Gen1BatteryString.Layout,
                                        CorvusESSTypes::BatteryStringSubSections::Layout,
                                        stringBinding.BaseAddress );

        return new( _modelItemHeap ) BatteryString( stringBinding.GlobalIndex, layoutBinder, client, controller );
    }
    else
    {
        Trace::WriteLine( "Error: CorvusGen1 system is fitted but Gen1 battery string was not fitted." );
        _DEBUG_ASSERT_( false );
        return nullptr;
    }
}

BatteryString* CorvusESSModelManager::BuildGen4BatteryString( uint8_t stringIndex, ModbusTCPClient& client, const BatterySystemController& controller )
{
    const auto& corvusESSSection = ESIUControlInterface::Binding().CorvusESS;
    if ( corvusESSSection.Gen4BatteryStringIsFitted &&
         stringIndex < corvusESSSection.BatteryStringsCount )
    {
        auto& stringBinding = corvusESSSection.BatteryStrings[stringIndex].Binding.BatteryString;

        const auto& stringLayout = corvusESSSection.Gen4BatteryString.Layout;
        auto layoutBinder = MakeBinder( corvusESSSection.Gen4BatteryString.Layout,
                                        CorvusESSTypes::BatteryStringSubSections::Layout,
                                        stringBinding.BaseAddress );

        // Gen4 has string-level faults, which are stored in a separate layout.
        const auto& faultsLayout = corvusESSSection.Gen4BatteryString.FaultsLayout;
        auto faultsBinder = MakeBinder( corvusESSSection.Gen4BatteryString.FaultsLayout,
                                        CorvusESSTypes::BatteryStringSubSections::Faults,
                                        stringBinding.FaultsAddress );
         return new( _modelItemHeap ) BatteryString( stringBinding.GlobalIndex, layoutBinder, faultsBinder, client, controller );
    }
    else
    {
        Trace::WriteLine( "Error: CorvusGen4 system is fitted but Gen4 battery string was not fitted." );
        _DEBUG_ASSERT_( false );
        return nullptr;
    }
}

BatteryStack* CorvusESSModelManager::BuildGen4BatteryStack( uint8_t stringGroupIndex, ModbusTCPClient& client )
{
    const auto& corvusESSSection = ESIUControlInterface::Binding().CorvusESS;
    if ( corvusESSSection.Gen4BatterySystemControllerIsFitted &&
         stringGroupIndex < corvusESSSection.BatterySystemControllersCount )
    {
        auto& bsc = corvusESSSection.BatterySystemControllers[stringGroupIndex];
        if ( bsc.BatteryStackIsFitted )
        {
            if ( corvusESSSection.Gen4BatteryStackIsFitted )
            {
                const auto& stackBinding = bsc.BatteryStack.Binding;

                auto layoutBinder = MakeBinder( corvusESSSection.Gen4BatteryStack.Layout,
                                                CorvusESSTypes::BatteryStackSubSections::Layout,
                                                stackBinding.BaseAddress );
                return new( _modelItemHeap ) BatteryStack( stackBinding.GlobalIndex, layoutBinder, client );
            }
            else
            {
                _DEBUG_ASSERT_INFO_( false, "Battery Stack is fitted but Gen4 Battery Stack Layout is not." );
            }
        }
        else
        {
            return nullptr;
        }
    }
    return nullptr;
}

bool CorvusESSModelManager::LostFunctionality()
{
    if ( OperatingConditionManager::IsOperational() )
    {
        // Using the Visitor pattern as implemented in the system model
        LostFunctionalityVisitor visitor;
        _model.Host( visitor );

        _dyfunctionalSourceID = visitor.LostSourceID();

        return visitor.LostFunctionality();
    }
    else
    {
        return false;
    }
}
