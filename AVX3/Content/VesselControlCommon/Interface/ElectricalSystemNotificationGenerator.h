#pragma once

#include "NotificationGenerator.h"
#include "AVX3SystemModel/Layout/Source/ListSourceItems.h"
#include "AVX3SystemModel/Layout/ExternalInterfaces/ElectricalSystemInterface.h"

namespace AVX3
{
    class ElectricalSystemNotificationGenerator : public ErrorListNotificationGenerator<HamJet::Models::SystemModels::AVX3::ExtendedErrorListItem>
    {
    public:
        using ErrorListItemT = HamJet::Models::SystemModels::AVX3::ExtendedErrorListItem;
        using ErrorListT = HamJet::RTE::Collections::List<ErrorListItemT>;

        // Default constructor so we can store these in a List.
        ElectricalSystemNotificationGenerator() :
            ErrorListNotificationGenerator<ErrorListItemT>( nullptr ),
            _identifier()
        { }

        ElectricalSystemNotificationGenerator( const HamJet::Models::SystemModels::AVX3::ElectricalSystemInterface& esi ) :
            ErrorListNotificationGenerator<ErrorListItemT>( nullptr ),
            _identifier( esi.Identifier() )
        {
            const auto* perrorController = esi.ElectricalSystemErrorController();
            if ( perrorController != nullptr )
            {
                SetErrorList( perrorController->ElectricalSystemErrorList().Value() );
            }
        }

        std::optional<Notification> Generate( const Iterator& iter ) const override;

        HamJet::Types::HJTypes::ElectricalSystemInterfaceIdentifier InterfaceIdentifier() const { return _identifier; }
    private:
        HamJet::Types::HJTypes::ElectricalSystemInterfaceIdentifier _identifier;
    };

    // Find the ElectricalSystem's NotificationGenerator on the specified interface.
    ElectricalSystemNotificationGenerator* FindElectricalSystemNotificationGenerator( const HamJet::Models::SystemModels::AVX3::ElectricalSystemInterface& esi );

    void ClearElectricalSystemNotificationGenerators();
}
