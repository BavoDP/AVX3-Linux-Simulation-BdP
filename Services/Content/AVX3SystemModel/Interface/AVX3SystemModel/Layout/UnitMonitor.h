/// A Generic UnitMonitor.
/// Own a ListSource for Unit Monitoring; and is linked to a System Function,
/// which is bound to a Unit (PCU, VCU, NTU).
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/Source/ListSource.h"
#include "AVX3SystemModel/Layout/Source/ListSourceItems.h"
#include "AVX3Protocol/Protocol.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    // Templated on:
    // The inheriting class (to provide access to a static GetUnitMonitor function using
    // the Curiously Recurring Template Pattern (CRTP))
    // The SystemFunction (PropulsionLine, RemoteController, RemoteNetworkExtender)
    // The Bound Node that updates come from (PCUPropulsionLine, PCUBackup, VCUControl, NTUMonitor, CCUControl)
    // The maximum number of Not OK Units (from SystemConstraints)
    template<typename InheritorT,
             typename SystemFunctionT,
             typename BoundNodeT,
             uint32_t MaximumNotOKUnits>
    class UnitMonitor : public ISystemFunction
    {
    public:
        UnitMonitor() :
            _unitStatusList( HamJet::Types::AVX3Types::DiagnosticCode::None,
                             _UnitStatusListTimeout,
                             _UnitStatusListItemTimeout ),
            _pparent( nullptr )
        {}

        /// Bound to the Unit of the Parent PropulsionLine
        /// @see ISystemFunction::BoundUnit()
        const Unit* BoundUnit() const override { return ( _pparent == nullptr ) ? nullptr : _pparent->BoundUnit(); }

        /// @see ISystemFunction::Tick()
        void Tick() override
        {
            // Tick source
            SourceEvents eventFlags;
            _unitStatusList.Tick( eventFlags );
        }

        /// Source Owners must host Visitors of IModelItem& for all of the Sources
        /// and other Source Owners they own.
        /// @see ISystemFunction::IHost::Host()
        bool Host( HamJet::RTE::Patterns::IVisitor<IModelItem&>& visitor ) override
        {
            // Don't visit the Unit Status List!
            // It will be ticked and expired as per usual, but won't be queryable for Diagnostics,
            // nor will it count towards SourceRedundancy or SourceFunctionality faults.
            // PENDING: If we need to be able to Visit it, we'll need a new kind of Source.
            // But if we don't, this should be all we need to do...
            return true;
        }

        // Properties
        // -- None --

        // Sources
        // These Sources are MANDATORY - no need to Add them
        // PENDING:(WLF:) We would like this to return const&, but that requires many other
        // things to become 'const'. Make it so at the first available opportunity...
        // See Review:(1572) http://hamctl-reviewboard/reviews/r/1572/
        using UnitStatusListSource = ListSource<UnitStatusListItem/*, MaximumNotOKUnits*/>;
        UnitStatusListSource& UnitStatusList() { return _unitStatusList; }

        // Model
        void SetParent( SystemFunctionT& parent ) { _pparent = &( parent ); }
        SystemFunctionT* Parent() const { return _pparent; }


        // Source Updaters - Update Sources by processing incoming messages
        // ALL must be 'static' so they are removed if not used!

        /// Update UnitStatus List Sources by processing UnitStatus messages
        static void UpdateUnitStatusList( const HamJet::Protocols::AVX3Protocol::UnitStatus& message,
                                          BoundNodeT* psourceNode, uint8_t sourceNetwork )
        {
            UnitMonitor* psourceOwner = InheritorT::GetUnitMonitor( psourceNode );
            // Unit Monitoring knows no Gods, no Masters, no Leaders... process ALL Updates...
            if ( psourceOwner != nullptr )
            {
                // Update Sources (using the message Network Reference as Source 'Identifier')
                SourceEvents status;

                UnitStatusListItem item;
                item.UnitType = message.UnitType;
                item.UnitGUID = message.UnitGUID;
                item.Status = message.Status;
                item.SystemContext = message.SystemContext;
                item.NetworkContext = message.NetworkContext;
                psourceOwner->_unitStatusList.Update( item, sourceNetwork, status );
            }
        }

    private:
        using UnitStatusAutoListSource = AutoListSource<UnitStatusListItem, MaximumNotOKUnits>;
        // Properties
        // -- None --

        // Sources
        // The whole list is sent in a cycle every 3s. Following the usual rule of thumb:
        static constexpr uint32_t _UnitStatusListTimeout = 9000;
        static constexpr uint32_t _UnitStatusListItemTimeout = 9000;
        UnitStatusAutoListSource _unitStatusList;

        // Model
        SystemFunctionT* _pparent;
    };

}
