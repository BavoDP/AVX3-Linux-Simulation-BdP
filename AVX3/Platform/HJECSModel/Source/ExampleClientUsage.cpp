#include <stdint.h>
#include "HamRTime/Diagnostics/Debug.h"
#include "HJDataUtilities/Convert.h"
#include "HJDataUtilities/Discretionary.h"
#include "HJECSModel/Binding.h"
#include "HJECSModel/ClientSide.h"
#include "HJInternetComms/TCPSocket.h"
#include "HJTypes/Types.h"
#include "ModbusComms/ModbusTCPClient.h"
#include "SystemModelBase/ModbusModel.h"
#include "SystemModelBase/ModbusSource.h"

using namespace HamJet::Models::System::HJECS::Client;

using namespace HamJet::Models::System::HJECS::Binding;

using namespace HamJet::Comms::Modbus;
using namespace HamJet::Comms::Internet;
using namespace HamJet::Types;

namespace
{
    // A copy of AVX3's LayoutBinder, except with Diagnostic Code generation stubbed out:
    //
    template<typename LayoutT>
    class LayoutBinder : public HamJet::Models::System::IClientBinder<LayoutT>
    {
    public:
        LayoutBinder( const LayoutT& layout,
                      HamJet::Types::HJTypes::ExternalElectricalSystemFunctionSubSection subSection,
                      bool useHoldingRegistersForReadOnly,
                      HamJet::Types::HJTypes::HoldingRegisterAddress offset = HamJet::Data::Utilities::Zero<HamJet::Types::HJTypes::HoldingRegisterAddress> ) :
            _offset( offset ),
            _subSection( subSection ),
            _useHoldingRegistersForReadOnly( useHoldingRegistersForReadOnly ),
            _layoutBinding( layout )
        {}

        uint16_t GlobalIndex() const override
        {
            const auto* pglobalIndex = _layoutBinding.template GetField<HJTypes::ExternalElectricalSystemFunctionIndex>( LayoutT::Fields::GlobalIndex );
            return ( pglobalIndex != nullptr ) ? pglobalIndex->BaseValue() : static_cast<uint16_t>( HJTypes::ExternalElectricalSystemFunctionIndex::NotFitted );
        }

        HamJet::Models::System::ModbusSourceBinding BindRegister( typename LayoutT::Fields field ) const override
        {
            // Default to a non-functional binding:
            HamJet::Models::System::ModbusSourceBinding binding{ _useHoldingRegistersForReadOnly };

            const HamJet::Types::HJTypes::HoldingRegisterAddress* pfieldAddress = _layoutBinding.template GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( field );

            _DEBUG_ASSERT_( pfieldAddress != nullptr );
            if ( pfieldAddress != nullptr )
            {
                binding.SourceID = 0;

                // We generate the register's address as the sum of the model item's base address, from the binding,
                // and the offset, from the layout. If either is NotFitted then we leave the address at default.
                if ( _offset.IsInRange() && pfieldAddress->IsInRange() )
                {
                    binding.Address = _offset.BaseValue() + pfieldAddress->BaseValue();
                }
            }
            // else: no such field in the layout

            return binding;
        }

    private:
        const HamJet::Types::HJTypes::HoldingRegisterAddress _offset;
        const HamJet::Types::HJTypes::ExternalElectricalSystemFunctionSubSection _subSection;
        const bool _useHoldingRegistersForReadOnly;
        const LayoutT& _layoutBinding;
    };

    struct Version
    {
        uint16_t Major;
        uint16_t Minor;
        uint16_t Patch;
    };

    void Example()
    {
        // Build Model:
        HJECSModel model;
        ElectricalSystem electricalSystem{ HJTypes::ElectricalSystemScope::Port };
        LayoutBinder<ElectricalSystemControllerBinding> binder
        {
            Default::ElectricalSystemControllerBinding,
            HJTypes::ExternalElectricalSystemFunctionSubSection::FromConstant( 0 ),
            false
        };
        ModbusTCPClient client{ TCPSocket{}, 0, 1000 };
        ElectricalSystemController esc{ binder, client };

        electricalSystem.AddElectricalSystemController( esc );
        model.AddElectricalSystem( electricalSystem );

        // Check the Sources with a const model:
        {
            const auto& constModel = model;
            // Real applications should be a bit more cautious:
            const auto& esc = *( constModel.System( 0 )->Controller( 0 ) );

            // Sources are accessed via Discretionary<T>, the same as (some values of) prior Client-side models:
            // NotFitted and Error represent NotFitted and Source expiry.
            // Most of the time, HasValue/Value, or ValueOr are used because we don't care why we don't have it.
            // It was a bit of a pain to have to go and modify the Model when a use case for detecting IsFitted appeared,
            // so the pattern proposed here is to expose Discretionary by convention.
            HamJet::Data::Utilities::Discretionary<HJTypes::ValidatedUInt16> ecsLiveCounter = esc.ECSLiveCounter();
            const Version version
            {
                .Major = esc.VersionMajor().ValueOr( {} ),
                .Minor = esc.VersionMinor().ValueOr( {} ),
                .Patch = esc.VersionPatch().ValueOr( {} )
            };

            // We can read the value of our sink, but can't write to it:
            HJTypes::ValidatedUInt16 avxLiveCounter = esc.AVXLiveCounter().Value( {} );
        }

        // Write to the Sink:
        {
            // Real applications should be a bit more cautious:
            auto& esc = *( model.System( 0 )->Controller( 0 ) );
            esc.AVXLiveCounter().WriteIfNeeded( HJTypes::ValidatedUInt16{ 500 } );

            // We have the same read-only Source access as before
        }
    }
}