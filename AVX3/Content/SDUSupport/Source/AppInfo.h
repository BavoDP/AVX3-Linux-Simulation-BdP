/// Application info for AVX3 SDU Support Node App.
///

#pragma once

// Includes
#include "HJTypes/Types.h"
#include "AVX3Types/Types.h"

// Defines

// NOTE: If you're trying to add a new Compatibility value or App Part No. for the Linux Build, then this is
// not the droid you're looking for. For the Linux build none of this is used and this is actually phantom data.
// While it's good to keep them aligned, if you're changing this you will also need to make changes to the base
// Linux 'Makefile' also too as well.
// Search for '$(CODE_BLOCK_BUILDER)' to find all the relevant places.
// You should also align this with the SDUDisplay 'AppInfo.h' to be fully correct.

#define APP_PRODUCT_FAMILY            (uint8_t)(HamJet::Types::HJTypes::ProductFamily::AVX3)
#define APP_APP_TYPE                  (uint16_t)(HamJet::Types::AVX3Types::AppType::RemoteSupportNode)
#define APP_PART_NUMBER               "325487"
#define ENVIRONMENT_COMPATIBILITY_0   (uint16_t)(HamJet::Types::AVX3Types::EnvironmentDescriptor::E14_SDUcomColibriiMX6_v1)
#define ENVIRONMENT_COMPATIBILITY_1   (uint16_t)(HamJet::Types::AVX3Types::EnvironmentDescriptor::E37_SDUcomColibriiMX6_v2)
#define ENVIRONMENT_COMPATIBILITY_2   (uint16_t)(HamJet::Types::AVX3Types::EnvironmentDescriptor::Invalid)
#define ENVIRONMENT_COMPATIBILITY_3   (uint16_t)(HamJet::Types::AVX3Types::EnvironmentDescriptor::Invalid)
#define ENVIRONMENT_COMPATIBILITY_4   (uint16_t)(HamJet::Types::AVX3Types::EnvironmentDescriptor::Invalid)
#define ENVIRONMENT_COMPATIBILITY_5   (uint16_t)(HamJet::Types::AVX3Types::EnvironmentDescriptor::Invalid)
#define ENVIRONMENT_COMPATIBILITY_6   (uint16_t)(HamJet::Types::AVX3Types::EnvironmentDescriptor::Invalid)
#define ENVIRONMENT_COMPATIBILITY_7   (uint16_t)(HamJet::Types::AVX3Types::EnvironmentDescriptor::Invalid)
#define ENVIRONMENT_COMPATIBILITY_8   (uint16_t)(HamJet::Types::AVX3Types::EnvironmentDescriptor::Invalid)
#define ENVIRONMENT_COMPATIBILITY_9   (uint16_t)(HamJet::Types::AVX3Types::EnvironmentDescriptor::Invalid)
#define ENVIRONMENT_COMPATIBILITY_10  (uint16_t)(HamJet::Types::AVX3Types::EnvironmentDescriptor::Invalid)
#define ENVIRONMENT_COMPATIBILITY_11  (uint16_t)(HamJet::Types::AVX3Types::EnvironmentDescriptor::Invalid)
#define ENVIRONMENT_COMPATIBILITY_12  (uint16_t)(HamJet::Types::AVX3Types::EnvironmentDescriptor::Invalid)
#define ENVIRONMENT_COMPATIBILITY_13  (uint16_t)(HamJet::Types::AVX3Types::EnvironmentDescriptor::Invalid)
#define ENVIRONMENT_COMPATIBILITY_14  (uint16_t)(HamJet::Types::AVX3Types::EnvironmentDescriptor::Invalid)
#define ENVIRONMENT_COMPATIBILITY_15  (uint16_t)(HamJet::Types::AVX3Types::EnvironmentDescriptor::Invalid)


// Types

// Global data

// Functions
