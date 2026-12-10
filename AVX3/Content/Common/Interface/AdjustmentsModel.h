/// A model of the Adjustments subsystem for the GUI.
/// The actual instantiation is left up to the AdjustmentMenuScreens
/// on the SDU and LCU
///
/// @file   AdjustmentsModel.h
/// @date   08/11/2018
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

// Defines

// Types

namespace AVX3 {
namespace AdjustmentsModel
{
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
        VirtualAnchorThrowLength = 6
    };

    class BaseAdjustment
    {
    public:
        BaseAdjustment( const char* name,
                        const char* plusText,
                        const char* minusText,
                        HamJet::Types::AVX3Types::AdjustmentItemID itemID,
                        HamJet::Types::AVX3Types::AdjustmentsRecordID recordID,
                        bool decrementOnPlus ) :
            Name( name ),
            PlusText( plusText ),
            MinusText( minusText ),
            _ItemID( itemID ),
            _recordID( recordID ),
            _DecrementOnPlus( decrementOnPlus )
        {}

        const char* Name;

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

        int8_t Value()
        {
            uint8_t value = INT8_MAX;
            (void)Adjustments::ItemValue( _ItemID, value, _recordID );

            return (int8_t)value;
        }

        void SetRecordID( HamJet::Types::AVX3Types::AdjustmentsRecordID recordID )
        {
            _recordID = recordID;
        }

    private:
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
                    SubType subType = SubType::Default ) :
            BaseAdjustment( name, plusText, minusText, itemID, recordID, decrementOnPlus ),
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
    };

    class AdjustmentCategory
    {
    public:
        AdjustmentCategory( const char* name, BaseAdjustment** padjustments, const uint32_t adjustmentsCount ) :
            Name( name ),
            Count( HamJet::RTE::Math::Min( adjustmentsCount, MaximumAdjustmentsCount ) )
        {
            for ( uint32_t i = 0; i < Count; i++ )
            {
                pAdjustments[i] = padjustments[i];
            }
        }
        static constexpr uint32_t MaximumAdjustmentsCount = 5;

        const char* Name;
        const uint32_t Count;
        BaseAdjustment* pAdjustments[MaximumAdjustmentsCount];
    };

}
}
