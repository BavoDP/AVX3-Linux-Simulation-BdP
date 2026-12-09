/// Data Structures for Adjustments for ALL Nodes (Records, Items, etc).
/// Expected to be Code-Gen'ed at a later date...
///
/// NOTE that Adjustments is expected to guarantee that all Values are 'Valid' AND 'In Range'.
/// This can be achieved with the use of Steppables, and by selecting valid defaults which are
/// 'In Range' (as they should be).
///

#pragma once

// Includes
#include "HJTypes/Types.h"
#include "AVX3Types/Types.h"
#include "HJDataUtilities/Enum.h"
#include "HamRTime/Collections/StaticMap.h"

#include "Utilities.h"


// Defines

// Types
namespace AVX3
{

    // PENDING:(WLF:) Would this be better in an "AdjustmentData" namespace???
    // Or an "Adjustments" namespace (and re-name the Adjustments class to 'BaseAdjustments')???
    // 'Specially when you look at the AdjustmentValueIsValid() static function...


    // General Record Header
    //
    struct AdjustmentsRecordHeader
    {
    public:
        HamJet::Types::AVX3Types::AdjustmentsRecordID RecordID;
        uint8_t RecordCRC;
        uint16_t Generation;
        uint8_t ItemCount;
        uint8_t Reserved;

        static const uint16_t DefaultGeneration = 0u;

        AdjustmentsRecordHeader( HamJet::Types::AVX3Types::AdjustmentsRecordID recordID, uint8_t itemCount ) :
            RecordID( recordID ),
            RecordCRC( 0u ),
            Generation( DefaultGeneration ),
            ItemCount( itemCount ),
            Reserved( 0xFF )
        { }
    };


    // General Item
    //
    struct AdjustmentItem
    {
    public:
        HamJet::Types::AVX3Types::AdjustmentItemID ItemID;
        uint8_t Value;
    };


    /// Specific Records
    //
    struct VesselAdjustmentsRecord : public AdjustmentsRecordHeader
    {
    public:
        AdjustmentItem IlluminationLevelArea0;
        AdjustmentItem IlluminationLevelArea1;
        AdjustmentItem IlluminationLevelArea2;
        AdjustmentItem IlluminationLevelArea3;
        AdjustmentItem IlluminationLevelArea4;
        AdjustmentItem IlluminationLevelArea5;
        AdjustmentItem ThreeAxisGain;
        AdjustmentItem VesselIdleThrottle;
        AdjustmentItem VesselZeroSpeed;
        AdjustmentItem VesselDeadAhead;
        AdjustmentItem EngineSync;
        AdjustmentItem NightVisionMode;
        AdjustmentItem NightVisionIlluminationLevelArea0;
        AdjustmentItem NightVisionIlluminationLevelArea1;
        AdjustmentItem NightVisionIlluminationLevelArea2;
        AdjustmentItem NightVisionIlluminationLevelArea3;
        AdjustmentItem NightVisionIlluminationLevelArea4;
        AdjustmentItem NightVisionIlluminationLevelArea5;

        // When adding Items - remember to update the NominalItemCount below!!!
        static const uint_fast8_t NominalItemCount = 18;

        static constexpr auto DefaultIlluminationLevel = HamJet::Data::Utilities::Enum::Value(HamJet::Types::HJTypes::IlluminationStep::Maximum);
        static constexpr auto DefaultNightVisionIlluminationLevel = HamJet::Data::Utilities::Enum::Value(HamJet::Types::HJTypes::IlluminationStep::Minimum);
        static constexpr auto DefaultThreeAxisGain = HamJet::Types::HJTypes::PercentageShort::Minimum;
        static constexpr auto DefaultVesselIdleThrottle = HamJet::Types::HJTypes::PercentageShort::Minimum;
        static constexpr auto DefaultVesselZeroSpeed = (int8_t)
                                                (HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::PercentageShortBipolar>( 0 ));
        static constexpr auto DefaultVesselDeadAhead = (int8_t)
                                                (HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::PercentageShortBipolar>( 0 ));
        static constexpr auto DefaultEngineSync = HamJet::Types::HJTypes::PercentageShort::Minimum;
        // The default is 'Not Fitted' for a reason - this will prevent any Adjustment of the value until Night Vision Mode Is 'Allowed' and
        // we re-set the value to 'Off'.
        static constexpr auto DefaultNightVisionMode = (int8_t)( HamJet::Types::HJTypes::Discrete::NotFitted );

        VesselAdjustmentsRecord() :
            AdjustmentsRecordHeader( HamJet::Types::AVX3Types::AdjustmentsRecordID::VesselAdjustments, VesselAdjustmentsRecord::NominalItemCount ),
            IlluminationLevelArea0{ HamJet::Types::AVX3Types::AdjustmentItemID::IlluminationLevelArea0, DefaultIlluminationLevel },
            IlluminationLevelArea1{ HamJet::Types::AVX3Types::AdjustmentItemID::IlluminationLevelArea1, DefaultIlluminationLevel },
            IlluminationLevelArea2{ HamJet::Types::AVX3Types::AdjustmentItemID::IlluminationLevelArea2, DefaultIlluminationLevel },
            IlluminationLevelArea3{ HamJet::Types::AVX3Types::AdjustmentItemID::IlluminationLevelArea3, DefaultIlluminationLevel },
            IlluminationLevelArea4{ HamJet::Types::AVX3Types::AdjustmentItemID::IlluminationLevelArea4, DefaultIlluminationLevel },
            IlluminationLevelArea5{ HamJet::Types::AVX3Types::AdjustmentItemID::IlluminationLevelArea5, DefaultIlluminationLevel },
            ThreeAxisGain{ HamJet::Types::AVX3Types::AdjustmentItemID::ThreeAxisGain, DefaultThreeAxisGain },
            VesselIdleThrottle{ HamJet::Types::AVX3Types::AdjustmentItemID::VesselIdleThrottle, DefaultVesselIdleThrottle },
            VesselZeroSpeed{ HamJet::Types::AVX3Types::AdjustmentItemID::VesselZeroSpeed, DefaultVesselZeroSpeed },
            VesselDeadAhead{ HamJet::Types::AVX3Types::AdjustmentItemID::VesselDeadAhead, DefaultVesselDeadAhead },
            EngineSync{ HamJet::Types::AVX3Types::AdjustmentItemID::EngineSync, DefaultEngineSync },
            NightVisionMode{ HamJet::Types::AVX3Types::AdjustmentItemID::NightVisionMode, DefaultNightVisionMode },
            NightVisionIlluminationLevelArea0{ HamJet::Types::AVX3Types::AdjustmentItemID::NightVisionIlluminationLevelArea0, DefaultNightVisionIlluminationLevel },
            NightVisionIlluminationLevelArea1{ HamJet::Types::AVX3Types::AdjustmentItemID::NightVisionIlluminationLevelArea1, DefaultNightVisionIlluminationLevel },
            NightVisionIlluminationLevelArea2{ HamJet::Types::AVX3Types::AdjustmentItemID::NightVisionIlluminationLevelArea2, DefaultNightVisionIlluminationLevel },
            NightVisionIlluminationLevelArea3{ HamJet::Types::AVX3Types::AdjustmentItemID::NightVisionIlluminationLevelArea3, DefaultNightVisionIlluminationLevel },
            NightVisionIlluminationLevelArea4{ HamJet::Types::AVX3Types::AdjustmentItemID::NightVisionIlluminationLevelArea4, DefaultNightVisionIlluminationLevel },
            NightVisionIlluminationLevelArea5{ HamJet::Types::AVX3Types::AdjustmentItemID::NightVisionIlluminationLevelArea5, DefaultNightVisionIlluminationLevel }
        { }

        static AdjustmentItem* FindFirstItem( AdjustmentsRecordHeader& record )
        {
            return &(static_cast<VesselAdjustmentsRecord&>(record)).IlluminationLevelArea0;
        }

    };


    // Calculate the AdjustmentsRecordID for a given PropulsionLineLocation
    //
    HamJet::Types::AVX3Types::AdjustmentsRecordID PropulsionLineRecordId( HamJet::Types::HJTypes::PropulsionLineLocation propulsionLineLocation );

    struct PropulsionLineAdjustmentsRecord : public AdjustmentsRecordHeader
    {
    public:
        AdjustmentItem MinimumThrottleOutput;
        AdjustmentItem MaximumThrottleOutput;
        AdjustmentItem SteeringOpenLoopCurrent;
        AdjustmentItem SteeringOpenLoopPulseTime;
        AdjustmentItem ReverseOpenLoopCurrent;
        AdjustmentItem ReverseOpenLoopPulseTime;
        AdjustmentItem ForceOpenLoopBackup;
        AdjustmentItem PowerModeLock;
        AdjustmentItem DPOverride;
        // When adding Items - remember to update the NominalItemCount below!!!

        static const uint_fast8_t NominalItemCount = 9;

        static constexpr auto DefaultMinimumThrottleOutput =
            (int8_t)( HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::PercentageShortBipolar>( 0 ) );
        static constexpr auto DefaultMaximumThrottleOutput =
            (int8_t)( HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::PercentageShortBipolar>( 0 ) );
        static constexpr auto DefaultOpenLoopCurrent =
            (int8_t)( HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::PercentageShortBipolar>( 0 ) );
        static constexpr auto DefaultOpenLoopPulseTime =
            (int8_t)( HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::PercentageShortBipolar>( 0 ) );
        static constexpr auto DefaultForceOpenLoopBackup = (int8_t)( HamJet::Types::HJTypes::Discrete::Off );
        static constexpr auto DefaultPowerModeLock = ( int8_t )( HamJet::Types::AVX3Types::PropulsionLinePowerModeLock::None );
        static constexpr auto DefaultDPOverride = (int8_t)( HamJet::Types::HJTypes::Discrete::Off );

        explicit PropulsionLineAdjustmentsRecord( HamJet::Types::HJTypes::PropulsionLineLocation location ) :
            AdjustmentsRecordHeader( PropulsionLineRecordId( location ), PropulsionLineAdjustmentsRecord::NominalItemCount ),
            MinimumThrottleOutput{ HamJet::Types::AVX3Types::AdjustmentItemID::MinimumThrottleOutput, DefaultMinimumThrottleOutput },
            MaximumThrottleOutput{ HamJet::Types::AVX3Types::AdjustmentItemID::MaximumThrottleOutput, DefaultMaximumThrottleOutput },
            SteeringOpenLoopCurrent{ HamJet::Types::AVX3Types::AdjustmentItemID::SteeringOpenLoopCurrent, DefaultOpenLoopCurrent },
            SteeringOpenLoopPulseTime{ HamJet::Types::AVX3Types::AdjustmentItemID::SteeringOpenLoopPulseTime, DefaultOpenLoopPulseTime },
            ReverseOpenLoopCurrent{ HamJet::Types::AVX3Types::AdjustmentItemID::ReverseOpenLoopCurrent, DefaultOpenLoopCurrent },
            ReverseOpenLoopPulseTime{ HamJet::Types::AVX3Types::AdjustmentItemID::ReverseOpenLoopPulseTime, DefaultOpenLoopPulseTime },
            ForceOpenLoopBackup{ HamJet::Types::AVX3Types::AdjustmentItemID::ForceOpenLoopBackup, DefaultForceOpenLoopBackup },
            PowerModeLock{ HamJet::Types::AVX3Types::AdjustmentItemID::PowerModeLock, DefaultPowerModeLock },
            DPOverride{ HamJet::Types::AVX3Types::AdjustmentItemID::DPOverride, DefaultDPOverride }
        { }

        // When using this constructor, you _must_ call SetLocation() before using this PropulsionLine record
        //
        PropulsionLineAdjustmentsRecord( ) :
            AdjustmentsRecordHeader( HamJet::Types::AVX3Types::AdjustmentsRecordID::None, PropulsionLineAdjustmentsRecord::NominalItemCount ),
            MinimumThrottleOutput{ HamJet::Types::AVX3Types::AdjustmentItemID::MinimumThrottleOutput, DefaultMinimumThrottleOutput },
            MaximumThrottleOutput{ HamJet::Types::AVX3Types::AdjustmentItemID::MaximumThrottleOutput, DefaultMaximumThrottleOutput },
            SteeringOpenLoopCurrent{ HamJet::Types::AVX3Types::AdjustmentItemID::SteeringOpenLoopCurrent, DefaultOpenLoopCurrent },
            SteeringOpenLoopPulseTime{ HamJet::Types::AVX3Types::AdjustmentItemID::SteeringOpenLoopPulseTime, DefaultOpenLoopPulseTime },
            ReverseOpenLoopCurrent{ HamJet::Types::AVX3Types::AdjustmentItemID::ReverseOpenLoopCurrent, DefaultOpenLoopCurrent },
            ReverseOpenLoopPulseTime{ HamJet::Types::AVX3Types::AdjustmentItemID::ReverseOpenLoopPulseTime, DefaultOpenLoopPulseTime },
            ForceOpenLoopBackup{ HamJet::Types::AVX3Types::AdjustmentItemID::ForceOpenLoopBackup, DefaultForceOpenLoopBackup },
            PowerModeLock{ HamJet::Types::AVX3Types::AdjustmentItemID::PowerModeLock, DefaultPowerModeLock },
            DPOverride{ HamJet::Types::AVX3Types::AdjustmentItemID::DPOverride, DefaultDPOverride }
        { }

        void SetLocation( HamJet::Types::HJTypes::PropulsionLineLocation location )
        {
            RecordID = PropulsionLineRecordId( location );
        }

        static AdjustmentItem* FindFirstItem( AdjustmentsRecordHeader& record )
        {
            return &(static_cast<PropulsionLineAdjustmentsRecord&>(record)).MinimumThrottleOutput;
        }

    };


    AdjustmentItem* FindFirstItem( AdjustmentsRecordHeader& record );


    // Cached Item
    //
    struct CachedAdjustmentItem
    {
    public:
        HamJet::Types::AVX3Types::AdjustmentsRecordID RecordID;
        uint8_t Reserved;
        uint16_t Generation;
        AdjustmentItem Item;

    };

    struct CachedAdjustmentsDataHeader
    {
    public:
        uint16_t CacheCRC;
        uint8_t ItemCount;
        uint8_t Reserved;

        explicit CachedAdjustmentsDataHeader( uint8_t itemCount ) :
            CacheCRC( 0u ),
            ItemCount( itemCount ),
            Reserved( 0xFF )
        { }
    };

    CachedAdjustmentItem* FindFirstItem( CachedAdjustmentsDataHeader& data );

    bool AdjustmentValueIsValid( HamJet::Types::AVX3Types::AdjustmentItemID itemID, uint8_t value );

}
// namespace AVX3
