/// Classes used as Items in List Sources.
///
/// All List Source Types ("T"s in ListSource<T>) must derive from ListSourceItem.
/// They must also provide an equality operator (==) and an assignment operator (=).
///

// Includes
#include "HJDataUtilities/BitArithmetic.h"

#include "AVX3SystemModel/Layout/Source/ListSourceItems.h"

using namespace HamJet::Types;


// Functions
namespace HamJet::Models::SystemModels::AVX3
{

NotificationSubCode::Key NotificationSubCode::CreateKey() const
{
    if ( (AreaIndex != HJTypes::AreaIndex::None) && (Location != HJTypes::PropulsionLineLocation::Unknown) )
    {
        return CreateKey( AreaIndex, ControlStationIndex, OperatingPositionIndex, ControlSetType, ControlSetIndex, Location );
    }
    else if ( (AreaIndex != HJTypes::AreaIndex::None) && (InputTarget != HJTypes::InputTarget::None) )
    {
        return CreateKey( AreaIndex, ControlStationIndex, OperatingPositionIndex, ControlSetType, ControlSetIndex, InputTarget );
    }
    else if ( (AreaIndex != HJTypes::AreaIndex::None) && (Mode != HJTypes::ControlMode::Invalid) )
    {
        return CreateKey( AreaIndex, ControlStationIndex, OperatingPositionIndex, ControlSetType, ControlSetIndex, Mode, Action );
    }
    else if ( AreaIndex != HJTypes::AreaIndex::None )
    {
        return CreateKey( AreaIndex, ControlStationIndex, OperatingPositionIndex, ControlSetType, ControlSetIndex );
    }
    else if ( (Instance != HJTypes::Instance::None) && (Location != HJTypes::PropulsionLineLocation::Unknown) )
    {
        return CreateKey( Location, Instance );
    }
    else if ( Location != HJTypes::PropulsionLineLocation::Unknown )
    {
        return CreateKey( Location );
    }
    else if ( InputTarget != HJTypes::InputTarget::None )
    {
        return CreateKey( InputTarget );
    }
    else if ( Mode != HJTypes::ControlMode::Invalid )
    {
        return CreateKey( Mode, Action );
    }
    else if ( ElectricalSystemSubCode != AVX3Types::ElectricalSystemSubCodeKey::Invalid )
    {
        return CreateKey( ElectricalSystemSubCode, ElectricalSystemSubCodeIsSystemAndSubSystemBased );
    }
    else
    {
        // Return 'None' (0)
}
    return Key::None;
}

NotificationSubCode::Key NotificationSubCode::CreateKey( HJTypes::AreaIndex areaIndex,
                                                         HJTypes::ControlStationIndex controlStationIndex,
                                                         HJTypes::OperatingPositionIndex operatingPositionIndex,
                                                         HJTypes::ControlSetType controlSetType,
                                                         HJTypes::ControlSetIndex controlSetIndex,
                                                         HJTypes::PropulsionLineLocation location )
{
    return static_cast<Key>( Key::ControlAndLocationBased |
                             ( ( (uint32_t)areaIndex << BIT_POSN<uint32_t>( Key::AreaMask ) ) & Key::AreaMask ) |
                             ( ( (uint32_t)controlStationIndex << BIT_POSN<uint32_t>( Key::ControlStationMask ) ) & Key::ControlStationMask ) |
                             ( ( (uint32_t)operatingPositionIndex << BIT_POSN<uint32_t>( Key::OperatingPositionMask ) ) & Key::OperatingPositionMask ) |
                             ( ( (uint32_t)controlSetIndex << BIT_POSN<uint32_t>( Key::ControlSetMask ) ) & Key::ControlSetMask ) |
                             ( ( (uint32_t)controlSetType << BIT_POSN<uint32_t>( Key::ControlSetTypeMask ) ) & Key::ControlSetTypeMask ) |
                             ( ( (uint32_t)location << BIT_POSN<uint32_t>( Key::LocationMask ) ) & Key::LocationMask ) );
}

NotificationSubCode::Key NotificationSubCode::CreateKey( HJTypes::AreaIndex areaIndex,
                                                         HJTypes::ControlStationIndex controlStationIndex,
                                                         HJTypes::OperatingPositionIndex operatingPositionIndex,
                                                         HJTypes::ControlSetType controlSetType,
                                                         HJTypes::ControlSetIndex controlSetIndex,
                                                         HJTypes::InputTarget inputTarget )
{
    return static_cast<Key>( Key::ControlAndInputTargetBased |
                             ( ( (uint32_t)areaIndex << BIT_POSN<uint32_t>( Key::AreaMask ) ) & Key::AreaMask ) |
                             ( ( (uint32_t)controlStationIndex << BIT_POSN<uint32_t>( Key::ControlStationMask ) ) & Key::ControlStationMask ) |
                             ( ( (uint32_t)operatingPositionIndex << BIT_POSN<uint32_t>( Key::OperatingPositionMask ) ) & Key::OperatingPositionMask ) |
                             ( ( (uint32_t)controlSetIndex << BIT_POSN<uint32_t>( Key::ControlSetMask ) ) & Key::ControlSetMask ) |
                             ( ( (uint32_t)controlSetType << BIT_POSN<uint32_t>( Key::ControlSetTypeMask ) ) & Key::ControlSetTypeMask ) |
                             ( ( (uint32_t)inputTarget << BIT_POSN<uint32_t>( Key::InputTargetMask ) ) & Key::InputTargetMask ) );
}

NotificationSubCode::Key NotificationSubCode::CreateKey( HJTypes::AreaIndex areaIndex,
                                                         HJTypes::ControlStationIndex controlStationIndex,
                                                         HJTypes::OperatingPositionIndex operatingPositionIndex,
                                                         HJTypes::ControlSetType controlSetType,
                                                         HJTypes::ControlSetIndex controlSetIndex,
                                                         HJTypes::ControlMode mode,
                                                         HJTypes::ControlAction action )
{
    return static_cast<Key>( Key::ControlAndModeAndActionBased |
                             ( ( (uint32_t)areaIndex << BIT_POSN<uint32_t>( Key::AreaMask ) ) & Key::AreaMask ) |
                             ( ( (uint32_t)controlStationIndex << BIT_POSN<uint32_t>( Key::ControlStationMask ) ) & Key::ControlStationMask ) |
                             ( ( (uint32_t)operatingPositionIndex << BIT_POSN<uint32_t>( Key::OperatingPositionMask ) ) & Key::OperatingPositionMask ) |
                             ( ( (uint32_t)controlSetIndex << BIT_POSN<uint32_t>( Key::ControlSetMask ) ) & Key::ControlSetMask ) |
                             ( ( (uint32_t)controlSetType << BIT_POSN<uint32_t>( Key::ControlSetTypeMask ) ) & Key::ControlSetTypeMask ) |
                             ( ( (uint32_t)mode << BIT_POSN<uint32_t>( Key::ModeMask ) ) & Key::ModeMask ) |
                             ( ( (uint32_t)action << BIT_POSN<uint32_t>( Key::ActionMask ) ) & Key::ActionMask ) );
}

NotificationSubCode::Key NotificationSubCode::CreateKey( HJTypes::PropulsionLineLocation location,
                                                         HJTypes::Instance instance )
{
    return static_cast<Key>(Key::InstanceAndLocationBased |
        (((uint32_t)instance << BIT_POSN<uint32_t>( Key::InstanceMask )) & Key::InstanceMask) |
        (((uint32_t)location << BIT_POSN<uint32_t>( Key::LocationMask )) & Key::LocationMask));
}

// NOTE that DP Priority re-uses the 'Instance'
NotificationSubCode::Key NotificationSubCode::CreateKey( HamJet::Types::HJTypes::PropulsionLineLocation location,
                                                         HamJet::Types::HJTypes::DirectPropulsionControlPriority dpPriority )
{
    return CreateKey( location, static_cast<HamJet::Types::HJTypes::Instance>((uint32_t)dpPriority) );
}

NotificationSubCode::Key NotificationSubCode::CreateKey( HJTypes::AreaIndex areaIndex,
                                                         HJTypes::ControlStationIndex controlStationIndex,
                                                         HJTypes::OperatingPositionIndex operatingPositionIndex,
                                                         HJTypes::ControlSetType controlSetType,
                                                         HJTypes::ControlSetIndex controlSetIndex )
{
    return static_cast<Key>( Key::ControlBased |
                             ( ( (uint32_t)areaIndex << BIT_POSN<uint32_t>( Key::AreaMask ) ) & Key::AreaMask ) |
                             ( ( (uint32_t)controlStationIndex << BIT_POSN<uint32_t>( Key::ControlStationMask ) ) & Key::ControlStationMask ) |
                             ( ( (uint32_t)operatingPositionIndex << BIT_POSN<uint32_t>( Key::OperatingPositionMask ) ) & Key::OperatingPositionMask ) |
                             ( ( (uint32_t)controlSetIndex << BIT_POSN<uint32_t>( Key::ControlSetMask ) ) & Key::ControlSetMask ) |
                             ( ( (uint32_t)controlSetType << BIT_POSN<uint32_t>( Key::ControlSetTypeMask ) ) & Key::ControlSetTypeMask ) );
}

NotificationSubCode::Key NotificationSubCode::CreateKey( HJTypes::PropulsionLineLocation location )
{
    return static_cast<Key>( Key::LocationBased |
                             ( ( (uint32_t)location << BIT_POSN<uint32_t>( Key::LocationMask ) ) & Key::LocationMask ) );
}

NotificationSubCode::Key NotificationSubCode::CreateKey( HJTypes::InputTarget inputTarget )
{
    return static_cast<Key>( Key::InputTargetBased |
                             ( ( (uint32_t)inputTarget << BIT_POSN<uint32_t>( Key::InputTargetMask ) ) & Key::InputTargetMask ) );
}

NotificationSubCode::Key NotificationSubCode::CreateKey( HJTypes::ControlMode mode,
                                                         HJTypes::ControlAction action )
{
    return static_cast<Key>( Key::ModeAndActionBased |
                             ( ( (uint32_t)mode << BIT_POSN<uint32_t>( Key::ModeMask ) ) & Key::ModeMask ) |
                             ( ( (uint32_t)action << BIT_POSN<uint32_t>( Key::ActionMask ) ) & Key::ActionMask ) );
}

NotificationSubCode::Key NotificationSubCode::CreateKey( AVX3Types::ElectricalSystemSubCodeKey electricalSystemSubCode,
                                                         bool electricalSystemSubCodeIsSystemAndSubSystemBased )
{
    return static_cast<Key>( Key::ElectricalSystemSubCodeBased |
                             ( ( (uint32_t)electricalSystemSubCode << BIT_POSN<uint32_t>( Key::ElectricalSystemSubCodeMask ) ) & Key::ElectricalSystemSubCodeMask ) |
                             ( ( (uint32_t)electricalSystemSubCodeIsSystemAndSubSystemBased << BIT_POSN<uint32_t>( Key::SystemAndSubSystemBased ) ) & Key::SystemAndSubSystemBased ) );
}

bool NotificationSubCode::UnpackKey( Key key )
{
    return UnpackKey( key,
                      AreaIndex,
                      ControlStationIndex,
                      OperatingPositionIndex,
                      ControlSetType,
                      ControlSetIndex,
                      InputTarget,
                      Location,
                      Mode,
                      Action,
                      Instance,
                      ElectricalSystemSubCode,
                      ElectricalSystemSubCodeIsSystemAndSubSystemBased );
}

bool NotificationSubCode::UnpackKey( Key key,
                                     HJTypes::AreaIndex& areaIndex,
                                     HJTypes::ControlStationIndex& controlStationIndex,
                                     HJTypes::OperatingPositionIndex& operatingPositionIndex,
                                     HJTypes::ControlSetType& controlSetType,
                                     HJTypes::ControlSetIndex& controlSetIndex,
                                     HJTypes::InputTarget& inputTarget,
                                     HJTypes::PropulsionLineLocation& location,
                                     HJTypes::ControlMode& mode,
                                     HJTypes::ControlAction& action,
                                     HJTypes::Instance& instance,
                                     AVX3Types::ElectricalSystemSubCodeKey& electricalSystemSubCode,
                                     bool& electricalSystemSubCodeIsSystemAndSubSystemBased )
{
    bool result = true;

    switch ( key & Key::TypeMask )
    {
    case Key::ControlAndInputTargetBased:
        areaIndex = (key & Key::AreaMask) >> BIT_POSN( (uint32_t)Key::AreaMask );
        controlStationIndex = (key & Key::ControlStationMask) >> BIT_POSN( (uint32_t)Key::ControlStationMask );
        operatingPositionIndex = (key & Key::OperatingPositionMask) >> BIT_POSN( (uint32_t)Key::OperatingPositionMask );
        controlSetIndex = (key & Key::ControlSetMask) >> BIT_POSN( (uint32_t)Key::ControlSetMask );
        controlSetType = (HJTypes::ControlSetType)((key & Key::ControlSetTypeMask) >> BIT_POSN( (uint32_t)Key::ControlSetTypeMask ));
        inputTarget = (HJTypes::InputTarget)((key & Key::InputTargetMask) >> BIT_POSN( (uint32_t)Key::InputTargetMask ));
        break;
    case Key::ControlAndLocationBased:
        areaIndex = (key & Key::AreaMask) >> BIT_POSN( (uint32_t)Key::AreaMask );
        controlStationIndex = (key & Key::ControlStationMask) >> BIT_POSN( (uint32_t)Key::ControlStationMask );
        operatingPositionIndex = (key & Key::OperatingPositionMask) >> BIT_POSN( (uint32_t)Key::OperatingPositionMask );
        controlSetIndex = (key & Key::ControlSetMask) >> BIT_POSN( (uint32_t)Key::ControlSetMask );
        controlSetType = (HJTypes::ControlSetType)((key & Key::ControlSetTypeMask) >> BIT_POSN( (uint32_t)Key::ControlSetTypeMask ));
        location = (HJTypes::PropulsionLineLocation)((key & Key::LocationMask) >> BIT_POSN( (uint32_t)Key::LocationMask ));
        break;
    case Key::ControlAndModeAndActionBased:
        areaIndex = (key & Key::AreaMask) >> BIT_POSN( (uint32_t)Key::AreaMask );
        controlStationIndex = (key & Key::ControlStationMask) >> BIT_POSN( (uint32_t)Key::ControlStationMask );
        operatingPositionIndex = (key & Key::OperatingPositionMask) >> BIT_POSN( (uint32_t)Key::OperatingPositionMask );
        controlSetIndex = (key & Key::ControlSetMask) >> BIT_POSN( (uint32_t)Key::ControlSetMask );
        controlSetType = (HJTypes::ControlSetType)((key & Key::ControlSetTypeMask) >> BIT_POSN( (uint32_t)Key::ControlSetTypeMask ));
        mode = (HJTypes::ControlMode)((key & Key::ModeMask) >> BIT_POSN( (uint32_t)Key::ModeMask ));
        action = (HJTypes::ControlAction)((key & Key::ActionMask) >> BIT_POSN( (uint32_t)Key::ActionMask ));
        break;
    case Key::ControlBased:
        areaIndex = (key & Key::AreaMask) >> BIT_POSN( (uint32_t)Key::AreaMask );
        controlStationIndex = (key & Key::ControlStationMask) >> BIT_POSN( (uint32_t)Key::ControlStationMask );
        operatingPositionIndex = (key & Key::OperatingPositionMask) >> BIT_POSN( (uint32_t)Key::OperatingPositionMask );
        controlSetIndex = (key & Key::ControlSetMask) >> BIT_POSN( (uint32_t)Key::ControlSetMask );
        controlSetType = (HJTypes::ControlSetType)((key & Key::ControlSetTypeMask) >> BIT_POSN( (uint32_t)Key::ControlSetTypeMask ));
        break;
    case Key::LocationBased:
        location = (HJTypes::PropulsionLineLocation)((key & Key::LocationMask) >> BIT_POSN( (uint32_t)Key::LocationMask ));
        break;
    case Key::InputTargetBased:
        inputTarget = (HJTypes::InputTarget)((key & Key::InputTargetMask) >> BIT_POSN( (uint32_t)Key::InputTargetMask ));
        break;
    case Key::ModeAndActionBased:
        mode = (HJTypes::ControlMode)((key & Key::ModeMask) >> BIT_POSN( (uint32_t)Key::ModeMask ));
        action = (HJTypes::ControlAction)((key & Key::ActionMask) >> BIT_POSN( (uint32_t)Key::ActionMask ));
        break;
    case Key::InstanceAndLocationBased:
        location = (HJTypes::PropulsionLineLocation)((key & Key::LocationMask) >> BIT_POSN( (uint32_t)Key::LocationMask ));
        instance = (HJTypes::Instance)((key & Key::InstanceMask) >> BIT_POSN( (uint32_t)Key::InstanceMask ));
        break;
    case Key::InstanceBased:
        instance = (HJTypes::Instance)((key & Key::InstanceMask) >> BIT_POSN( (uint32_t)Key::InstanceMask ));
        break;
    case Key::ElectricalSystemSubCodeBased:
        electricalSystemSubCode = (AVX3Types::ElectricalSystemSubCodeKey)((key & Key::ElectricalSystemSubCodeMask) >> BIT_POSN( (uint32_t)Key::ElectricalSystemSubCodeMask ));
        electricalSystemSubCodeIsSystemAndSubSystemBased = ((key & Key::SystemAndSubSystemBased) >> BIT_POSN( (uint32_t)Key::SystemAndSubSystemBased ));
        break;
    case Key::Invalid:
    default:
        result = false;
        break;
    }
    return result;
}


uint64_t NotificationListItem::CreateKey()
{
    return CreateKey( ID, (NotificationSubCode::Key)SubCode.CreateKey() );
}

uint64_t NotificationListItem::CreateKey( AVX3Types::NotificationID id, NotificationSubCode::Key subCode )
{
    uint64_t key = ((uint64_t)id << 32) + ((uint64_t)subCode & UINT32_MAX);

    return key;
}

bool NotificationListItem::UnpackKey( uint64_t key,
        AVX3Types::NotificationID& id,
        NotificationSubCode::Key& subCode )
{
    id = (AVX3Types::NotificationID)(key >> 32);
    subCode = (NotificationSubCode::Key)(key & UINT32_MAX);

    return true;
}

}
// namespace HamJet::Models::SystemModels::AVX3
