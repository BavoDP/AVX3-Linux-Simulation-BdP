/// A Support Interface in the System Model - Will be linked to a Control Station.
/// Owns a Source for a Wi-Fi Access Point; and is bound to a SDU.
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/Source/AutoSource.h"
#include "AVX3Protocol/Protocol.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    // Forward declaration of classes referenced by this class
    class Node;
    class ControlStation;
    class EngineeringStation;


    /// A Support Interface in the System Model - Will be linked to a Control Station.
    /// Owns a Source for a Wi-Fi Access Point; and is bound to a SDU.
    ///
    class SupportInterface : public SystemFunction
    {
    public:
        SupportInterface();

        /// @see ISystemFunction::Tick()
        void Tick() override;

        /// Source Owners must host Visitors of IModelItem& for all of the Sources
        /// and other Source Owners they own.
        /// @see ISystemFunction::IHost::Host()
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override;


        // Properties
        // -- None --

        // Sources
        // This Source is MANDATORY - no need to Add it (if you don't want it, why have this System Function??)
        Source<HamJet::Types::HJTypes::Discrete>& WifiAccessPoint() { return _wifiAccessPoint; }

        // Model
        // May be owned by either a Control Station or an Engineering Station, be careful, one will be nullptr!
        void SetParent( ControlStation& parent );
        ControlStation* ParentControlStation() const { return _pparentControlStation; }

        void SetParent( EngineeringStation& parent );
        EngineeringStation* ParentEngineeringStation() const { return _pparentEngineeringStation; }


        // Source Updaters - Update Sources by processing incoming messages
        // ALL must be 'static' so they are removed if not used!

        /// Update WifiAccessPoint Sources by processing SDUDisplayStatus messages
        /// (expected from SDUDisplay Nodes)
        static void UpdateWifiAccessPoint( const HamJet::Protocols::AVX3Protocol::SDUDisplayStatus& message,
                                           AVX3::Node* psourceNode, uint8_t sourceNetwork );

    private:
        // Triggers

        /// Indicates, to any handlers, that the Wi-Fi Access Point source has been updated,
        /// or has been 'Ticked'
        ///
        /// @attribute Trigger(WifiAccessPointUpdated, Function)
        ///
        static void WifiAccessPointUpdated( SupportInterface& supportInterface, const SourceEvents& eventFlags );


        // Properties
        // -- None --

        // Sources
        // This Source is MANDATORY - no need to Add it (if you don't want it, why have this SourceOwner???)
        AutoSource<HamJet::Types::HJTypes::Discrete> _wifiAccessPoint;

        // Model
        ControlStation* _pparentControlStation;
        EngineeringStation* _pparentEngineeringStation;

    };

}
// namespace HamJet::Models::SystemModels::AVX3
