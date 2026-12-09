
#include "ElectricalSystemNotificationGenerator.h"

#include "HamRTime/Collections/List.h"
#include "AVX3SystemModel/SystemConstraints.h"
#include "ElectricalSystemSubCode.h"
#include "AVX3Types/Types.h"
#include "HJDataUtilities/Convert.h"

using namespace AVX3;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::RTE::Collections;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types;

namespace
{
    FixedSizeVector<ElectricalSystemNotificationGenerator, SystemConstraints::MaximumElectricalSystemInterfaces> notificationGenerators;
}

namespace AVX3
{
    // Forward declaration, we don't have a header for the generated Decoder function.
    std::optional<Notification> DecodeElectricalSystemNotification( ExtendedErrorListItem error );
}

std::optional<Notification> ElectricalSystemNotificationGenerator::Generate( const Iterator& iter ) const
{
    if ( const auto* perrorList = ErrorList();
         perrorList != nullptr )
    {
        if ( auto* perror = perrorList->Item( iter.Index() );
             perror != nullptr )
        {
            return DecodeElectricalSystemNotification( *perror );
        }
    }
    return std::nullopt;
}

ElectricalSystemNotificationGenerator* AVX3::FindElectricalSystemNotificationGenerator( const ElectricalSystemInterface& esi )
{
    auto* generator = std::find_if( notificationGenerators.begin(), notificationGenerators.end(), [&]( auto& item )
    {
        return item.InterfaceIdentifier() == esi.Identifier();
    } );

    if ( generator == notificationGenerators.end() )
    {
        // Not found, build a new NotificationGenerator if we have space.
        generator = nullptr;
        if ( notificationGenerators.FreeSpace() > 0 )
        {
            notificationGenerators.Add( { esi } );
            generator = &notificationGenerators.Item( notificationGenerators.Count() - 1 );
        }
        else
        {
            _DEBUG_ASSERT_INFO_( false, "Insufficient space allocated for Electrical System NotificationGenerators!" );
        }
    }
    return generator;
}

void AVX3::ClearElectricalSystemNotificationGenerators()
{
    notificationGenerators.Clear();
}
