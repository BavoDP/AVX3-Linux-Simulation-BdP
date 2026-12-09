/// The User HMI Bound to an SDU.
/// Not specifically attached to any System Function, it is up to derived classes to do that.
/// Owns Sources for Clearing Electrical Faults (Optional), and Illumination Control.
///

// Includes
#include "AVX3SystemModel/Layout/Area/UserHMI.h"
#include "AVX3SystemModel/SystemModel.h"
#include "AVX3SystemModel/Caster.h"
#include "HamRTime/Macros.h"

using namespace HamJet::Models::System;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE::Memory;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types;


// Functions
namespace HamJet {
namespace Models {
namespace SystemModels {
namespace AVX3
{
    UserHMI::UserHMI() :
        _globalIndex( UINT8_MAX ),
        _illuminationInput( AVX3Types::DiagnosticCode::IlluminationInput )
    {}

    void UserHMI::Tick()
    {
        // Tick UserHMI sources
        {
            SourceEvents eventFlags;
            _illuminationInput.Tick( eventFlags );
            PullUpdatedTriggerIfRelevant<UserHMI>( IlluminationInputUpdated, *this, eventFlags );
        }
    }


    bool UserHMI::Host( IVisitor<IModelItem&>& visitor )
    {
        // Visit UserHMI sources
        // PENDING:(WLF:) Once this design gets rolled out globally, change the ISystemFunction
        // to allow IVisitor<ISource*>&, and pass in pointers directly. The Visit() function
        // can check for nullptr IN ONE PLACE - instead of lots of places like the code below...
        bool keepHosting = ( visitor.Visit( _illuminationInput ) );

        return keepHosting;
    }


    // Source Updaters - Update Sources by processing incoming messages
    void UserHMI::UpdateIlluminationInput( const Protocols::AVX3Protocol::IlluminationInput& message,
                                           AVX3::Node* psourceNode, uint8_t sourceNetwork )
    {
        UserHMI* psourceOwner = GetUserHMI( psourceNode );
        if ( psourceOwner != nullptr )
        {
            // Update Source (using the message Network Reference as Source 'Identifier')
            SourceEvents eventFlags;

            psourceOwner->_illuminationInput.Update( message.IlluminationIncDec, sourceNetwork, eventFlags );

            // Notify users of changes
            PullUpdatedTriggerIfRelevant<UserHMI>( IlluminationInputUpdated, *psourceOwner, eventFlags );
        }
    }

    bool UserHMI::AddToModel( SystemModel& model )
    {
        // Make sure we're only adding it ONCE...
        if ( _globalIndex != UINT8_MAX )
        {
            return false;
        }
        _globalIndex = model.UserHMIs().Count();
        model.UserHMIs().Add( *this );
        return true;
    }

    UserHMI* UserHMI::GetUserHMI( AVX3::Node* psourceNode )
    {
        if ( psourceNode == nullptr )
        {
            return nullptr;
        }

        // A bit sneaky, but we know the exhaustive set of inheriting classes and how to get them from the BaseUnit.
        // The alternative is to create a Unit.cpp and put this logic in there, so this seemed the lesser evil...
        if ( psourceNode->BaseUnit().OperatorHMI() != nullptr )
        {
            return psourceNode->BaseUnit().OperatorHMI();
        }

        // Last option, it's either this or nothing (so no point checking either way)...
        return psourceNode->BaseUnit().EngineerHMI();
    }
}
}
}
}
