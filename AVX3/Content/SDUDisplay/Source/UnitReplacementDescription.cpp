/// A helper class for generating strings for the Unit Replacement submenus
///

#include "UnitReplacementDescription.h"
#include "DisplayModelManager.h"
#include "Utilities.h"
#include "AVX3NodeDataStore/NodeDataManager.h"
#include "HJIdentity/NodeIdentity.h"
#include "HamRTime/Utilities/StringHelper.h"

using namespace AVX3;
using namespace AVX3::Utilities;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;
using namespace HamJet::RTE::Utilities;
using HamJet::Characteristics::Identity::NodeIdentity;
using HamJet::Repositories::System::AVX3Node::NodeDataManager;


UnitReplacementDescription::UnitReplacementDescription()
{
    SetToDefault();
}

void UnitReplacementDescription::SetToDefault()
{
    StringHelper::Copy( _buffer, _BufferSize, _DefaultString );
}

void UnitReplacementDescription::ConfigureForMissingUnit( AVX3Types::UnitType unitType,
                                                          AVX3Types::UnitFunction unitFunction,
                                                          GUID28 unitGUID,
                                                          SystemContext systemContext,
                                                          NetworkContext networkContext )
{
    if ( IsControlStationBased( systemContext ) )
    {
        if ( IsPropulsionLineBased( networkContext ) )
        {
            // Eg: Fore Dck Port Out BIU [1...789]
            StringHelper::Format( _buffer, _BufferSize,
                                  "%s %s %s [%s]",
                                  FriendlyControlStationString( systemContext ),
                                  FriendlyPropulsionLineString( networkContext ),
                                  ToString( unitType ), Utilities::ToFriendlySerialNumberString( unitGUID ) );
        }
        else
        {
            if ( unitGUID == NodeIdentity::UnitGUID() )
            {
                // This is possible if this SDU has been moved to another Bus but hasn't been fully connected to both Networks.
                // Eg: This Fore Dck SDU [1...789]
                StringHelper::Format( _buffer, _BufferSize,
                                      "This %s %s [%s]",
                                      FriendlyControlStationString( systemContext ),
                                      ToString( unitType ), Utilities::ToFriendlySerialNumberString( unitGUID ) );

            }
            else
            {
                // Eg: Fore Dck T-DLU [1...789]
                StringHelper::Format( _buffer, _BufferSize,
                                      "%s %s%s [%s]",
                                      FriendlyControlStationString( systemContext ),
                                      FriendlyUnitFunctionPrefix( unitType, unitFunction ), ToString( unitType ),
                                      Utilities::ToFriendlySerialNumberString( unitGUID ) );
            }
        }
    }
    else if ( IsRemoteEngineeringStationBased( systemContext ) )
    {
        if ( unitGUID == NodeIdentity::UnitGUID() )
        {
            // This is possible if this SDU has been moved to another Bus but hasn't been fully connected to both Networks.
            // Eg: This Vessel SDU [1...789]
            StringHelper::Format( _buffer, _BufferSize,
                                  "This %s %s [%s]",
                                  FriendlyEngineeringStationString( systemContext ),
                                  ToString( unitType ), Utilities::ToFriendlySerialNumberString( unitGUID ) );

        }
        else
        {
            // Eg: Vessel SDU [1...789]
            StringHelper::Format( _buffer, _BufferSize,
                                  "%s %s [%s]",
                                  FriendlyEngineeringStationString( systemContext ),
                                  ToString( unitType ),
                                  Utilities::ToFriendlySerialNumberString( unitGUID ) );
        }
    }
    else if ( IsPropulsionLineBased( systemContext ) )
    {
        // Eg: Port Out JCU [1...789]
        // OR: Port Out SDU [1...789]
        StringHelper::Format( _buffer, _BufferSize,
                              "%s %s [%s]",
                              FriendlyPropulsionLineString( systemContext ),
                              ToString( unitType ), Utilities::ToFriendlySerialNumberString( unitGUID ) );
    }
    else
    {
        // Eg: VCU [1...789]
        StringHelper::Format( _buffer, _BufferSize,
                              "%s [%s]",
                              ToString( unitType ), Utilities::ToFriendlySerialNumberString( unitGUID ) );
    }
}

void UnitReplacementDescription::ConfigureForUnexpectedUnit( AVX3Types::UnitType unitType,
                                                             GUID28 unitGUID,
                                                             NetworkContext networkContext )
{
    if ( IsPropulsionLineBased( networkContext ) )
    {
        // Eg: Port Out JCU [1...789]
        StringHelper::Format( _buffer, _BufferSize,
                              "%s %s [%s]",
                              FriendlyPropulsionLineString( networkContext ),
                              ToString( unitType ), Utilities::ToFriendlySerialNumberString( unitGUID ) );
    }
    else
    {
        if ( unitGUID == NodeIdentity::UnitGUID() )
        {
            // Eg: This SDU [1...789]
            StringHelper::Format( _buffer, _BufferSize,
                                  "This %s [%s]",
                                  ToString( unitType ), Utilities::ToFriendlySerialNumberString( unitGUID ) );
        }
        else
        {
            // We can't determine prefixes for Unexpected DLUs!!!
            // Eg: HWU [1...789]
            StringHelper::Format( _buffer, _BufferSize,
                                  "%s [%s]",
                                  ToString( unitType ), Utilities::ToFriendlySerialNumberString( unitGUID ) );
        }
    }

}

void UnitReplacementDescription::ConfigureForMovedUnit( AVX3Types::UnitType unitType,
                                                        AVX3Types::UnitFunction unitFunction,
                                                        GUID28 unitGUID,
                                                        SystemContext fromSystemContext,
                                                        NetworkContext fromNetworkContext,
                                                        NetworkContext toNetworkContext )
{
    if ( IsControlStationBased( fromSystemContext ) )
    {
        if ( IsPropulsionLineBased( fromNetworkContext ) )
        {
            // The toNetworkContext must also be Propulsion-Line based as we can't move a Propulsion-Line unit
            // to a non-Propulsion-Line context and have it recognised as an unexpected unit (it should be an
            // unexpected type)
            _DEBUG_ASSERT_( IsPropulsionLineBased( toNetworkContext ) );
            // Eg: Fore Dck Port Out BIU->Stbd Out
            StringHelper::Format( _buffer, _BufferSize,
                                  "%s %s %s->%s",
                                  FriendlyControlStationString( fromSystemContext ),
                                  FriendlyPropulsionLineString( fromNetworkContext ),
                                  ToString( unitType ),
                                  FriendlyPropulsionLineString( toNetworkContext ) );
        }
        else
        {
            if ( unitGUID == NodeIdentity::UnitGUID() )
            {
                // Eg: This Fore Dck Main SDU [1...789]
                StringHelper::Format( _buffer, _BufferSize,
                                      "This %s %s [%s]",
                                      FriendlyControlStationString( fromSystemContext ),
                                      ToString( unitType ), Utilities::ToFriendlySerialNumberString( unitGUID ) );
            }
            else
            {
                // Eg: Fore Dck T-DLU [1...789]
                StringHelper::Format( _buffer, _BufferSize,
                                      "%s %s%s [%s]",
                                      FriendlyControlStationString( fromSystemContext ),
                                      FriendlyUnitFunctionPrefix( unitType, unitFunction ), ToString( unitType ),
                                      Utilities::ToFriendlySerialNumberString( unitGUID ) );
            }
        }
    }
    else if ( IsPropulsionLineBased( fromSystemContext ) )
    {
        if ( IsPropulsionLineBased( toNetworkContext ) )
        {
            // Eg: Port Out JCU->Stbd Out
            StringHelper::Format( _buffer, _BufferSize,
                                  "%s %s->%s",
                                  FriendlyPropulsionLineString( fromSystemContext ),
                                  ToString( unitType ),
                                  FriendlyPropulsionLineString( toNetworkContext ) );
        }
        else
        {
            // Must be an Engineering Station unit moving about
            if ( unitGUID == NodeIdentity::UnitGUID() )
            {
                // Eg: This Port Out SDU [1...789]
                StringHelper::Format( _buffer, _BufferSize,
                                      "This %s %s [%s]",
                                      FriendlyPropulsionLineString( fromSystemContext ),
                                      ToString( unitType ), Utilities::ToFriendlySerialNumberString( unitGUID ) );
            }
            else
            {
                // Eg: Port Out SDU [1...789]
                StringHelper::Format( _buffer, _BufferSize,
                                      "%s %s [%s]",
                                      FriendlyPropulsionLineString( fromSystemContext ),
                                      ToString( unitType ),
                                      Utilities::ToFriendlySerialNumberString( unitGUID ) );
            }
        }
    }
    else if ( IsRemoteEngineeringStationBased( fromSystemContext ) )
    {
        if ( unitGUID == NodeIdentity::UnitGUID() )
        {
            // Eg: This Vessel SDU [1...789]
            StringHelper::Format( _buffer, _BufferSize,
                                  "This %s %s [%s]",
                                  FriendlyEngineeringStationString( fromSystemContext ),
                                  ToString( unitType ), Utilities::ToFriendlySerialNumberString( unitGUID ) );
        }
        else
        {
            // Eg: Vessel SDU [1...789]
            StringHelper::Format( _buffer, _BufferSize,
                                  "%s %s [%s]",
                                  FriendlyEngineeringStationString( fromSystemContext ),
                                  ToString( unitType ),
                                  Utilities::ToFriendlySerialNumberString( unitGUID ) );
        }
    }
    else
    {
        // Eg: VCU [1...789]
        StringHelper::Format( _buffer, _BufferSize,
                              "%s [%s]",
                              ToString( unitType ), Utilities::ToFriendlySerialNumberString( unitGUID ) );
    }
}

void UnitReplacementDescription::ConfigureForReplacedUnit( AVX3Types::UnitType unitType,
                                                           AVX3Types::UnitFunction unitFunction,
                                                           GUID28 boundUnitGUID,
                                                           GUID28 replacementUnitGUID,
                                                           SystemContext boundSystemContext,
                                                           NetworkContext boundNetworkContext )
{
    if ( IsControlStationBased( boundSystemContext ) )
    {
        if ( IsPropulsionLineBased( boundNetworkContext ) )
        {
            // Use the Short Propulsion-Line String here to save characters (and for a consistent display with swaps)
            // Eg: BIU:Fore Dck PO<-[1...789]
            StringHelper::Format( _buffer, _BufferSize,
                                  "%s:%s %s<-[%s]",
                                  ToString( unitType ),
                                  FriendlyControlStationString( boundSystemContext ),
                                  ShortPropulsionLineString( boundNetworkContext ),
                                  Utilities::ToFriendlySerialNumberString( replacementUnitGUID ) );
        }
        else
        {
            if ( replacementUnitGUID == NodeIdentity::UnitGUID() )
            {
                // Don't try to display the Control Station when replacing this SDU - we will have no f*n idea what it is...
                // Eg: This SDU<-[1...789]
                StringHelper::Format( _buffer, _BufferSize,
                                      "This %s<-[%s]",
                                      ToString( unitType ),
                                      Utilities::ToFriendlySerialNumberString( replacementUnitGUID ) );
            }
            else
            {
                // Eg: T-DLU:Fore Dck<-[1...789]
                StringHelper::Format( _buffer, _BufferSize,
                                      "%s%s:%s<-[%s]",
                                      FriendlyUnitFunctionPrefix( unitType, unitFunction ), ToString( unitType ),
                                      FriendlyControlStationString( boundSystemContext ),
                                      Utilities::ToFriendlySerialNumberString( replacementUnitGUID ) );
            }
        }
    }
    else if ( IsPropulsionLineBased( boundSystemContext ) )
    {
        // Eg: JCU:Port Out<-[1...789]
        // OR: SDU:Port Out<-[1...789]
        StringHelper::Format( _buffer, _BufferSize,
                              "%s:%s<-[%s]",
                              ToString( unitType ),
                              FriendlyPropulsionLineString( boundSystemContext ),
                              Utilities::ToFriendlySerialNumberString( replacementUnitGUID ) );
    }
    else if ( IsRemoteEngineeringStationBased( boundSystemContext ) )
    {
        if ( replacementUnitGUID == NodeIdentity::UnitGUID() )
        {
            // Don't try to display the Control Station when replacing this SDU - we will have no f*n idea what it is...
            // Eg: This SDU<-[1...789]
            StringHelper::Format( _buffer, _BufferSize,
                                  "This %s<-[%s]",
                                  ToString( unitType ),
                                  Utilities::ToFriendlySerialNumberString( replacementUnitGUID ) );
        }
        else
        {
            // Eg: SDU:Vessel<-[1...789]
            StringHelper::Format( _buffer, _BufferSize,
                                  "%s:%s<-[%s]",
                                  ToString( unitType ),
                                  FriendlyControlStationString( boundSystemContext ),
                                  Utilities::ToFriendlySerialNumberString( replacementUnitGUID ) );
        }
    }
    else
    {
        // Eg: VCU<-[1...789]
        StringHelper::Format( _buffer, _BufferSize,
                              "%s<-[%s]",
                              ToString( unitType ),
                              Utilities::ToFriendlySerialNumberString( replacementUnitGUID ) );
    }
}

void UnitReplacementDescription::ConfigureForSwappedUnits( AVX3Types::UnitType unitType,
                                                           AVX3Types::UnitFunction unitFunction,
                                                           GUID28 boundUnitGUID,
                                                           GUID28 replacementUnitGUID,
                                                           SystemContext boundSystemContext,
                                                           SystemContext swappedSystemContext,
                                                           NetworkContext boundNetworkContext,
                                                           NetworkContext swappedNetworkContext )
{
    // We should be able to assume that something with a certain type of bound context
    // will only be swapped with something with the same type of context
    // PENDING: We can't any more! An SDU may be swapped from an Engineering Station to a Control Station, or vice-versa!
    _DEBUG_ASSERT_( ( IsControlStationBased( boundSystemContext ) == IsControlStationBased( swappedSystemContext ) ) &&
                    ( IsPropulsionLineBased( boundSystemContext ) == IsPropulsionLineBased( swappedSystemContext ) ) &&
                    ( IsPropulsionLineBased( boundNetworkContext ) == IsPropulsionLineBased( swappedNetworkContext ) ) );

    if ( IsControlStationBased( boundSystemContext ) )
    {
        if ( IsPropulsionLineBased( boundNetworkContext ) )
        {
            // Use the Short Propulsion-Line String here to save characters
            // Eg: BIU:Fore Dck PO<->Prt Deck SO
            StringHelper::Format( _buffer, _BufferSize,
                                  "%s:%s %s<->%s %s",
                                  ToString( unitType ),
                                  FriendlyControlStationString( boundSystemContext ),
                                  ShortPropulsionLineString( boundNetworkContext ),
                                  FriendlyControlStationString( swappedSystemContext ),
                                  ShortPropulsionLineString( swappedNetworkContext ) );
        }
        else
        {
            // Eg: T-DLU:Fore Dck<->Prt Deck
            StringHelper::Format( _buffer, _BufferSize,
                                  "%s%s:%s<->%s",
                                  FriendlyUnitFunctionPrefix( unitType, unitFunction ), ToString( unitType ),
                                  FriendlyControlStationString( boundSystemContext ),
                                  FriendlyControlStationString( swappedSystemContext ) );
        }
    }
    else if ( IsPropulsionLineBased( boundSystemContext ) )
    {
        // Eg: JCU:Port Out<->Stbd Out
        // OR: SDU:Port Out<->Stbd Out
        StringHelper::Format( _buffer, _BufferSize,
                              "%s:%s<->%s",
                              ToString( unitType ),
                              FriendlyPropulsionLineString( boundSystemContext ),
                              FriendlyPropulsionLineString( swappedSystemContext ) );
    }
    else if ( IsRemoteEngineeringStationBased( boundSystemContext ) )
    {
        // Eg: SDU:Vessel<->Hybrid
        StringHelper::Format( _buffer, _BufferSize,
                              "%s:%s<->%s",
                              ToString( unitType ),
                              FriendlyEngineeringStationString( boundSystemContext ),
                              FriendlyEngineeringStationString( swappedSystemContext ) );
    }
    else
    {
        // I don't think this is possible to confirm by design.
        // But we can still display something (even if it's useless)...
        _DEBUG_ASSERT_( false );
        // Eg: VCU<->VCU
        StringHelper::Format( _buffer, _BufferSize,
                              "%s<->%s",
                              ToString( unitType ), ToString( unitType ) );
    }
}

void UnitReplacementDescription::ConfigureForAddedOrRemovedUnit( GUID28 unitGUID )
{
    // This needs to display the *FULL* GUID as we need that to generate the new Unit GUID Digest so we can determine the new Registration Code for
    // the System. Nothing less than the FULL GUID is acceptable here.
    // Actual Unit Serial No. = 1YYDDDPPPNNN (as printed on the Label)
    // Which maps to GUID as  = 0YYDDDNNN
    //      YY = Year; DDD = Day of Year; PPP = "Part" number; NNN = Rotating number (per Unit).
    //
    // Eg: [112345...678]
    StringHelper::Format( _buffer, _BufferSize,
                          "[%s]",
                          Utilities::ToFriendlySerialNumberString( unitGUID, 6 ) );
}

const char* UnitReplacementDescription::FriendlyControlStationString( SystemContext systemContext )
{
    auto& systemModel = DisplayModelManager::Instance().SystemModel();
    switch ( systemContext )
    {
    case SystemContext::ControlStation0:
        return ToString( systemModel.ControlStationName( 0 ), true );
    case SystemContext::ControlStation1:
        return ToString( systemModel.ControlStationName( 1 ), true );
    case SystemContext::ControlStation2:
        return ToString( systemModel.ControlStationName( 2 ), true );
    case SystemContext::ControlStation3:
        return ToString( systemModel.ControlStationName( 3 ), true );
    case SystemContext::ControlStation4:
        return ToString( systemModel.ControlStationName( 4 ), true );
    case SystemContext::ControlStation5:
        return ToString( systemModel.ControlStationName( 5 ), true );
    default:
        _DEBUG_ASSERT_( false );
        return "Unknown";
    }
}

const char* UnitReplacementDescription::FriendlyEngineeringStationString( SystemContext systemContext )
{
    switch ( systemContext )
    {
    case SystemContext::Vessel:
        return ToString( EngineeringStationRole::Vessel, true );
    default:
        _DEBUG_ASSERT_( false );
        return "Unknown";
    }
}

const char* UnitReplacementDescription::FriendlyPropulsionLineString( SystemContext systemContext )
{
    switch ( systemContext )
    {
    case SystemContext::PortOuter:
        return ToString( PropulsionLineLocation::PortOuter, true );
    case SystemContext::PortInner:
        return ToString( PropulsionLineLocation::PortInner, true );
    case SystemContext::CentrePort:
        return ToString( PropulsionLineLocation::CentrePort, true );
    case SystemContext::Centre:
        return ToString( PropulsionLineLocation::Centre, true );
    case SystemContext::CentreStarboard:
        return ToString( PropulsionLineLocation::CentreStarboard, true );
    case SystemContext::StarboardInner:
        return ToString( PropulsionLineLocation::StarboardInner, true );
    case SystemContext::StarboardOuter:
        return ToString( PropulsionLineLocation::StarboardOuter, true );
    default:
        _DEBUG_ASSERT_( false );
        return "Unknown";
    }
}

const char* UnitReplacementDescription::FriendlyPropulsionLineString( NetworkContext networkContext )
{
    switch ( networkContext )
    {
    case NetworkContext::PortOuter:
        return ToString( PropulsionLineLocation::PortOuter, true );
    case NetworkContext::PortInner:
        return ToString( PropulsionLineLocation::PortInner, true );
    case NetworkContext::CentrePort:
        return ToString( PropulsionLineLocation::CentrePort, true );
    case NetworkContext::Centre:
        return ToString( PropulsionLineLocation::Centre, true );
    case NetworkContext::CentreStarboard:
        return ToString( PropulsionLineLocation::CentreStarboard, true );
    case NetworkContext::StarboardInner:
        return ToString( PropulsionLineLocation::StarboardInner, true );
    case NetworkContext::StarboardOuter:
        return ToString( PropulsionLineLocation::StarboardOuter, true );
    default:
        _DEBUG_ASSERT_( false );
        return "Unknown";
    }
}

const char* UnitReplacementDescription::ShortPropulsionLineString( NetworkContext networkContext )
{
    switch ( networkContext )
    {
    case NetworkContext::PortOuter:
        return "PO";
    case NetworkContext::PortInner:
        return "PI";
    case NetworkContext::CentrePort:
        return "CP";
    case NetworkContext::Centre:
        return "C";
    case NetworkContext::CentreStarboard:
        return "CS";
    case NetworkContext::StarboardInner:
        return "SI";
    case NetworkContext::StarboardOuter:
        return "SO";
    default:
        _DEBUG_ASSERT_( false );
        return "--";
    }
}

const char* UnitReplacementDescription::FriendlyUnitFunctionPrefix( AVX3Types::UnitType unitType, AVX3Types::UnitFunction unitFunction )
{
    const char* pprefix = "";
    if ( unitType == AVX3Types::UnitType::DLU )
    {
        // Combined and Mixed Levers uses default of "" (Users won't know what "C-" means - so it's not very friendly...)
        // Systems with Mixed or Combined levers will usually have a uniform configuration so there is no need to disambiguate with extra letters"
        if ( (unitFunction != AVX3Types::UnitFunction::None) && (unitFunction != AVX3Types::UnitFunction::Combined) )
        {
            pprefix = ( unitFunction == AVX3Types::UnitFunction::Reverse ) ? "R-" : "T-";
        }
    }
    return pprefix;
}