/// Remote Error Controller.
/// Owns a List Source for Remote Error control, and is bound to a VCU or CCU via
/// a link to a RemoteController.
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/Source/ListSource.h"
#include "AVX3SystemModel/Layout/Source/ListSourceItems.h"
#include "AVX3Protocol/Protocol.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    // Forward declaration of classes referenced by this class
    class Node;
    class RemoteController;


    /// Remote Error Controller.
    /// Owns a List Source for Remote Error control, and is bound to a VCU via
    /// a link to a RemoteController.
    ///
    class RemoteErrorController : public ChildSystemFunction<RemoteController>
    {
    public:
        RemoteErrorController();

        /// @see ISystemFunction::Tick()
        void Tick() override;

        /// Source Owners must host Visitors of IModelItem& for all of the Sources
        /// and other Source Owners they own.
        /// @see ISystemFunction::IHost::Host()
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;


        // Properties
        // -- None --

        // Sources
        // This Source is MANDATORY - no need to Add it (if you don't want it, why have this SourceOwner???)
        // PENDING:(WLF:) We would like this to return const&, but that requires many other
        // things to become 'const'. Make it so at the first available opportunity...
        // See Review:(1572) http://hamctl-reviewboard/reviews/r/1572/
        using RemoteErrorListSource = ListSource<ErrorListItem>;
        RemoteErrorListSource& RemoteErrorList() { return _errorList; }

        // Source Updaters - Update Sources by processing incoming messages
        // ALL must be 'static' so they are removed if not used!

        /// Update RemoteErrorList Source by processing RemoteErrorPage messages
        /// (expected from VCUControl Nodes)
        static void UpdateRemoteErrorList( const HamJet::Protocols::AVX3Protocol::RemoteErrorPage& message,
                AVX3::Node* psourceNode, uint8_t sourceNetwork, bool pullTrigger );

    private:
        // Triggers

        /// Indicates, to any handlers, that the Remote Error List source has been updated,
        /// or has been 'Ticked'
        /// Here for completeness, but not actually used - we just Poll
        ///
        /// @attribute Trigger(RemoteErrorListUpdated, Function)
        ///
        static void RemoteErrorListUpdated( RemoteErrorController& remoteErrorController, const SourceEvents& eventFlags );


        // Properties
        // -- None --

        // Sources
        static const uint32_t _ErrorListCapacity = HamJet::Protocols::AVX3Protocol::RemoteErrorPage::MaxTotalNumberOfErrorsPresent;
        AutoListSource<ErrorListItem, _ErrorListCapacity> _errorList;
    };

}
// namespace HamJet::Models::SystemModels::AVX3
