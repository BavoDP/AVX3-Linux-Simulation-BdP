/// Modbus Primary Table enum
///

#pragma once

#include <stdint.h>

#include "HJDataUtilities/Enum.h"

namespace HamJet::Comms::Modbus
{

enum class PrimaryTable : uint8_t
{
    DiscreteInput = 0,
    Coil,
    InputRegister,
    HoldingRegister,
    First = DiscreteInput,
    Last = HoldingRegister
};
static constexpr uint32_t PrimaryTableCount = HamJet::Data::Utilities::Enum::Value( PrimaryTable::Last ) + 1;

}
