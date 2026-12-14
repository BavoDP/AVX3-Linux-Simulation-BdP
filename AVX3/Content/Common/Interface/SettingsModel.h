/// A model of the Settings subsystem for the GUI.
/// Settings consist of Measurements and Adjustments.
///

#pragma once

// Includes
#include "AdjustmentsBackup.h"

#include "Utilities.h"
#include "HamRTime/Collections/List.h"
#include "HamRTime/Patterns/Steppable.h"
#include "AVX3Types/Types.h"
#include "HJDataUtilities/DataHelpers.h"
#include "HJDataUtilities/Convert.h"


// Types

namespace AVX3::SettingsModel
{
    enum class SettingType
    {
        None = 0,
        Adjustment,
        JetMeasurement,
        SelectionList,
    };

    template<typename T>
    constexpr SettingType TypeOfSetting;

    class Setting
    {
    public:
        Setting( const char* name,
                 bool isFitted = true ) :
        Name( name ), IsFitted( isFitted )
        {
        }

        virtual SettingType Type() const = 0;

        template<typename T>
        static T* Cast( Setting* psetting )
        {
            T* pret = nullptr;
            if ( ( psetting != nullptr ) && ( psetting->Type() == TypeOfSetting<T> ) )
            {
                pret = static_cast< T* >( psetting );
            }

            return pret;
        }

        const char* Name;
        bool IsFitted;
    };

    class Measurement: public Setting
    {
    public:
        Measurement( const char* name,
                     bool isFitted = true ) :
            Setting( name, isFitted )
        {
        }
    };

    enum class MeasurementViewType
    {
        SummaryPage,
        MeasurementStage
    };

    class JetMeasurement : public Measurement
    {
    public:
        JetMeasurement( const char* name,
                        HamJet::Types::HJTypes::JetAxis axis,
                        MeasurementViewType viewType,
                        bool isFitted = true ) :
            Measurement( name, isFitted ),
            Location( HamJet::Types::HJTypes::PropulsionLineLocation::Unknown ),
            Axis( axis ),
            ViewType( viewType )
        {
        }

        SettingType Type() const override { return SettingType::JetMeasurement; }

        HamJet::Types::HJTypes::PropulsionLineLocation Location;
        HamJet::Types::HJTypes::JetAxis Axis;
        MeasurementViewType ViewType;
    };

    /// The type of the AdjustmentViewModel
    /// Duplicated in SDUGUITypes
    enum class AdjustmentViewType
    {
        Unknown = 0,
        Vertical = 1,
        BipolarVertical = 2,
        BipolarHorizontal = 3,
        EnableDisable = 4,
        Integer = 5,
        VirtualAnchorThrowLength = 6,
        PropulsionLinePowerModeLock = 7,
    };

    class BaseAdjustment:  public Setting
    {
    public:
        BaseAdjustment( const char* name,
                        const char* plusText,
                        const char* minusText,
                        HamJet::Types::AVX3Types::AdjustmentItemID itemID,
                        HamJet::Types::AVX3Types::AdjustmentsRecordID recordID,
                        bool decrementOnPlus,
                        bool isFitted = true ) :
            Setting( name, isFitted ),
            PlusText( plusText ),
            MinusText( minusText ),
            _ItemID( itemID ),
            _recordID( recordID ),
            _DecrementOnPlus( decrementOnPlus )
        {}

        SettingType Type() const override { return SettingType::Adjustment; }

        const char* PlusText;

        const char* MinusText;

        void Plus()
        {
            if ( _DecrementOnPlus )
            {
                AdjustmentsBackup::DecrementItem( _ItemID, _recordID );
            }
            else
            {
                AdjustmentsBackup::IncrementItem( _ItemID, _recordID );
            }
        }

        void Minus()
        {
            if ( _DecrementOnPlus )
            {
                AdjustmentsBackup::IncrementItem( _ItemID, _recordID );
            }
            else
            {
                AdjustmentsBackup::DecrementItem( _ItemID, _recordID );
            }
        }

        virtual AdjustmentViewType AdjustmentType() = 0;

        int8_t Value() const
        {
            uint8_t value = INT8_MAX;
            (void)Adjustments::ItemValue( _ItemID, value, _recordID );

            return (int8_t)value;
        }

        // Note: Will not be nullptr, but may be defaulted to "-", depending on the type and the value.
        // For example, a numeric type will be "-" unless it is a special value.
        // An enum type will always be populated, unless it is invalid.
        // It's up to the ViewModel and View code to properly handle different types and values.
        const char* Text() const
        {
            return ToString( Value() );
        }

        void SetRecordID( HamJet::Types::AVX3Types::AdjustmentsRecordID recordID )
        {
            _recordID = recordID;
        }

    private:
        // Convert a value to a string. Needs to be implemented per Adjustment type.
        // Must return a default string ("-") rather than nullptr.
        virtual const char* ToString( int8_t value ) const = 0;
        const HamJet::Types::AVX3Types::AdjustmentItemID _ItemID;
        HamJet::Types::AVX3Types::AdjustmentsRecordID _recordID;
        const bool _DecrementOnPlus;
    };

    enum class SubType
    {
        Horizontal,
        Vertical,
        Default
    };

    template<typename T>
    class Adjustment : public BaseAdjustment
    {
    public:
        Adjustment( const char* name,
                    const char* plusText,
                    const char* minusText,
                    HamJet::Types::AVX3Types::AdjustmentItemID itemID,
                    HamJet::Types::AVX3Types::AdjustmentsRecordID recordID,
                    bool decrementOnPlus,
                    SubType subType = SubType::Default,
                    bool isFitted = true ) :
            BaseAdjustment( name, plusText, minusText, itemID, recordID, decrementOnPlus, isFitted ),
            _subType( subType )
        {}

        /// Get the type of this Adjustment. Inferred from T and the SubType
        /// given at construction. Invalid T/SubType combos will result in
        /// AdjustmentType::Unknown.
        /// Needs to be explicitly specialised for each type T.
        ///
        AdjustmentViewType AdjustmentType() override;

    private:
        SubType _subType;

        const char* ToString( int8_t value ) const override;
    };

    class SelectionList : public Setting
    {
    public:
        static constexpr int32_t MaximumListItems = 10;

        using Setting::Setting;

        SettingType Type() const override { return SettingType::SelectionList; }

        virtual const char* Item( int32_t index ) const = 0;

        virtual int32_t ItemCount() const = 0;

        // May be overridden to update any internal state e.g. from System Models or timers
        virtual void Refresh() {}

        // This method must be overridden to signal whether to show the status at the top of the page.
        virtual bool ShowStatus() const = 0;

        // Called on Nav-Select button pressed. Should be implemented in inheriting class to define on-select behaviour.
        virtual void SelectItem( int32_t index ) = 0;

        // This method can be overridden to provide a cursor location to start with when entering from the top.
        // Return -1 to instruct the screen to leave the cursor where it was.
        virtual int32_t CursorPositionOnEntry() const { return -1; }

        // This method must be overridden to provide the Status.
        // This should provide a pointer to a static-lifetime string (either a literal or buffer), or nullptr.
        virtual const char* Status() const { return nullptr; }

        // This method can be overridden to indicate that the selection is changing, which is indicated with a flashing
        // animation on the newly selected index.
        virtual bool PulseStatus() const { return false; }

        // This method can be overridden to disable items in the list. A disabled item cannot be selected, and Nav up/down
        // will skip the disabled item.
        virtual bool ItemIsEnabled( int index ) const { return true; }
    };

    // Just a placeholder: this routes to its own custom screen, and therefore does not have a Type to report.
    class ShoreCharging : public Setting
    {
    public:
        // Not Fitted by default: needs to be dynamically updated later:
        ShoreCharging() : Setting( "Shore Charging", false ) {}

        SettingType Type() const override { return SettingType::None; }
    };

    // PENDING: We now have a SettingType on the contained Setting objects. Currently this type is only used to
    //  set the menu screen for propulsion vs jetsetup. The views for the settings *within* those categories are already
    //  determined from the SettingType directly. So all that remains to get rid of this type is to use the same view
    //  for each category and then remove its use.
    enum class CategoryType
    {
        Adjustment,
        JetMeasurement,
        SelectionList,
        ShoreCharging
    };

    class SettingCategory
    {
    public:
        SettingCategory() :
            Name( nullptr ),
            Count( 0 ),
            Type( CategoryType::Adjustment )
        { }

        SettingCategory( const char* name, Setting** psettings, const uint32_t settingsCount, const CategoryType type ) :
            Name( name ),
            Count( HamJet::RTE::Math::Min( settingsCount, MaximumSettingsCount ) ),
            Type( type )
        {
            for ( uint32_t i = 0; i < Count; i++ )
            {
                _psettings[i] = psettings[i];
            }
        }
        static constexpr uint32_t MaximumSettingsCount = 5;

        const char* Name;
        uint32_t Count;
        CategoryType Type;

        // Provide safer access to the settings data.

        Setting* GetSetting( const uint32_t index ) const;
        Setting* GetFittedSetting( const uint32_t index ) const;

        // Define the assignment operator so that we can default initialise the settings categories and then
        // override them later when Parameters are loaded.
        SettingCategory& operator=( const SettingCategory& other );

        // Returns true if the Category has NO Fitted Adjustments / Measurements AT ALL (and should therefore
        // be omitted from display)
        //
        bool IsEmpty() const;

    private:
        Setting* _psettings[MaximumSettingsCount];

    };

    template<> inline constexpr auto TypeOfSetting<BaseAdjustment> = SettingType::Adjustment;
    template<> inline constexpr auto TypeOfSetting<JetMeasurement> = SettingType::JetMeasurement;
    template<> inline constexpr auto TypeOfSetting<SelectionList> = SettingType::SelectionList;
}
// namespace AVX3::SettingsModel
