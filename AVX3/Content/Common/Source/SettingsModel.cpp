/// A model of the Settings subsystem for the GUI.
/// Settings consist of Measurements and Adjustments.
///

// Includes
#include "SettingsModel.h"
#include "HJTypes/Types.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;


// Class Implementations

namespace AVX3::SettingsModel
{

    static constexpr auto& DefaultString = "-";

    // Template Specialisations:
    template<>
    AdjustmentViewType Adjustment<HamJet::Types::HJTypes::PercentageShort>::AdjustmentType()
    {
        // Only Default or Vertical are valid here:
        switch ( _subType )
        {
        case SubType::Default:
        case SubType::Vertical:
            return AdjustmentViewType::Vertical;
        case SubType::Horizontal:
        default:
            _DEBUG_ASSERT_( false );
            return AdjustmentViewType::Unknown;
        }
    }

    template<>
    const char* Adjustment<HamJet::Types::HJTypes::PercentageShort>::ToString( int8_t value ) const
    {
        const char* result = PercentageShort::ToString( PercentageShort( value ) );
        return ( result != nullptr ) ? result : DefaultString;
    }

    template<>
    AdjustmentViewType Adjustment<HamJet::Types::HJTypes::PercentageShortBipolar>::AdjustmentType()
    {
        // Either Horizontal or Vertical must be specified
        switch ( _subType )
        {
        case SubType::Horizontal:
            return AdjustmentViewType::BipolarHorizontal;
        case SubType::Vertical:
            return AdjustmentViewType::BipolarVertical;
        case SubType::Default:
        default:
            _DEBUG_ASSERT_( false );
            return AdjustmentViewType::Unknown;
        }
    }

    template<>
    const char* Adjustment<HamJet::Types::HJTypes::PercentageShortBipolar>::ToString( int8_t value ) const
    {
        const char* result = PercentageShortBipolar::ToString( PercentageShortBipolar( value ) );
        return ( result != nullptr ) ? result : DefaultString;
    }

    template<>
    AdjustmentViewType Adjustment<bool>::AdjustmentType()
    {
        // Only Default is valid here:
        switch ( _subType )
        {
        case SubType::Default:
            return AdjustmentViewType::EnableDisable;
        case SubType::Vertical:
        case SubType::Horizontal:
        default:
            _DEBUG_ASSERT_( false );
            return AdjustmentViewType::Unknown;
        }
    }

    template<>
    const char* Adjustment<bool>::ToString( int8_t value ) const
    {
        return ( value != 0 ) ? PlusText : MinusText;
    }

    template<>
    AdjustmentViewType Adjustment<uint8_t>::AdjustmentType()
    {
        // Only Default is valid here:
        switch ( _subType )
        {
        case SubType::Default:
            return AdjustmentViewType::Integer;
        case SubType::Vertical:
        case SubType::Horizontal:
        default:
            _DEBUG_ASSERT_( false );
            return AdjustmentViewType::Unknown;
        }
    }

    template<>
    AdjustmentViewType Adjustment<PropulsionLinePowerModeLock>::AdjustmentType()
    {
        // Only Default is valid here:
        switch ( _subType )
        {
        case SubType::Default:
            return AdjustmentViewType::PropulsionLinePowerModeLock;
        case SubType::Vertical:
        case SubType::Horizontal:
        default:
            _DEBUG_ASSERT_( false );
            return AdjustmentViewType::Unknown;
        }
    }

    template<>
    const char* Adjustment<HamJet::Types::AVX3Types::PropulsionLinePowerModeLock>::ToString( int8_t value ) const
    {
        const char* result = HamJet::Types::AVX3Types::ToString( HamJet::Types::AVX3Types::PropulsionLinePowerModeLock( value ) );
        return ( result != nullptr ) ? result : DefaultString;
    }

    Setting* SettingCategory::GetSetting( const uint32_t index ) const
    {
        return ( index < Count ) ? _psettings[index] : nullptr;
    }

    Setting* SettingCategory::GetFittedSetting( const uint32_t index ) const
    {
        Setting* pfittedSetting = nullptr;

        if ( index < MaximumSettingsCount )
        {
            // Search through the adjustments, keeping track of the fitted ones till
            // a match is made with the requested index.
            for ( uint32_t i = 0, fittedIndex = 0; ( i < MaximumSettingsCount ) && ( fittedIndex <= index ); i++ )
            {
                // nullptr settings are considered as fitted (but still return nullptr)
                if ( ( _psettings[i] == nullptr ) ||
                     _psettings[i]->IsFitted )
                {
                    if ( index == fittedIndex )
                    {
                        pfittedSetting = static_cast<Setting*>( _psettings[i] );
                    }

                    fittedIndex++;
                }
            }
        }

        return pfittedSetting;
    }

    SettingCategory& SettingCategory::operator=( const SettingCategory& other )
    {
        Name = other.Name;
        Count = other.Count;
        Type = other.Type;

        for ( uint32_t iSetting = 0; iSetting < MaximumSettingsCount; iSetting++ )
        {
            _psettings[iSetting] = other._psettings[iSetting];
        }

        return *this;
    }

    bool SettingCategory::IsEmpty() const
    {
        for (const auto* psetting : _psettings)
        {
            if ((psetting != nullptr) && psetting->IsFitted)
            {
                // We have at least ONE Fitted Setting - return false...
                return false;
            }
        }
        // Nothing at all to see here... Move along...
        return true;
    }

}
// namespace AVX3::SettingsModel
