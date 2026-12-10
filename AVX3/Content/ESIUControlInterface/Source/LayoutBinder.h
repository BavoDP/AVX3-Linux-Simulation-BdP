#pragma once

#include "HJTypes/Types.h"
#include "HJDataUtilities/Convert.h"

#include "ElectricalSystemSourceIdentifiers.h"

namespace AVX3
{
    // A class for converting a Layout's Modbus Address fields into Modbus Source Bindings.
    // A Modbus Source Binding consists of a Modbus Table, a Modbus Address and a Source ID.
    // The Source ID is the combination of the field ID and the sub-section.
    // Usually the Holding Register Table is used for writable values, and the Input Register Table is used for read-only values.
    // However, some systems use Holding Registers for both, so we allow for that behaviour via useHoldingRegistersForReadOnly.
    // Optionally, an offset can be provided to the LayoutBinder, which will be added to the field's address in the layout.
    //
    template<typename LayoutT>
    class LayoutBinder : public HamJet::Models::System::IBinder<LayoutT>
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

        HamJet::Models::System::ModbusSourceBinding BindRegister( typename LayoutT::Fields field ) const override
        {
            // Default to a non-functional binding:
            HamJet::Models::System::ModbusSourceBinding binding{ _useHoldingRegistersForReadOnly };

            const HamJet::Types::HJTypes::HoldingRegisterAddress* pfieldAddress = _layoutBinding.template GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( field );

            _DEBUG_ASSERT_( pfieldAddress != nullptr );
            if ( pfieldAddress != nullptr )
            {
                binding.SourceID = ElectricalSystemSourceIdentifiers::Identifier( _subSection, static_cast<uint16_t>( field ) );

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
}
