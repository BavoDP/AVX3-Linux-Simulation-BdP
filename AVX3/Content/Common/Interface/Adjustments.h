/// Base class for managing Adjustments for the other classes in this Node.
///
/// NOTE that Adjustments is expected to guarantee that all Values are 'Valid' AND 'In Range'.
/// This can be achieved with the use of Steppables, and by selecting valid defaults which are
/// 'In Range' (as they should be).
///
///

#pragma once

// Includes
#include "HamRTime/ErrorNo.h"
#include "HamRTime/Patterns/Hermit.h"
#include "HJFileSystem/File.h"
#include "HJFileSystem/FileSystemManager.h"
#include "AVX3Types/Types.h"

#include "AdjustmentData.h"


// Defines

// Types
namespace AVX3
{

/// Base class for managing Adjustments for the other classes in this Node.
///
/// NOTE that Adjustments is expected to guarantee that all Values are 'Valid' AND 'In Range'.
/// This can be achieved with the use of Steppables, and by selecting valid defaults which are
/// 'In Range' (as they should be).
///
class Adjustments : public HamJet::RTE::Patterns::Hermit<Adjustments>
{
public:
    static ErrorNo Status() { return _status; }

    /// Get the value of a specific Adjustment Item from a specific Adjustment Record (which
    /// may be the default).
    /// Returns true if the Item was successfully read.
    /// All values are guaranteed to be 'In Range'.
    static bool ItemValue( HamJet::Types::AVX3Types::AdjustmentItemID itemID, uint8_t& value,
            HamJet::Types::AVX3Types::AdjustmentsRecordID recordID =HamJet::Types::AVX3Types::AdjustmentsRecordID::None );

    /// Handle a change of Vessel - this will WIPE the existing Adjustments
    /// @attribute Handler(NewVesselKeyDetected, Function)
    static void HandleNewVesselKeyDetected();

protected:
    static const auto _NVDirectoryID = (HamJet::DataAccess::File::DirectoryID)HamJet::Types::AVX3Types::DirectoryID::Adjustments;

    static const bool _Trace = false;

    // NOTE that even tho' the interface is all static, this is not quite a static class (due
    // to the virtual functions) - So we don't delete the constructor.
    // BUT we do make it protected as you shouldn't create a instance of this on it's own.
    // Rather it is intended to be inherited by a Highlander or Hermit subclass...
    Adjustments() = default;

    /// Find a specific Adjustment Item from the default Record (for use when there
    /// is only one Adjustments Record being used in the implementation).
    /// Returns nullptr if the Item could not be found.
    AdjustmentItem* FindItem( HamJet::Types::AVX3Types::AdjustmentItemID itemID )
    {
        return FindItem( HamJet::Types::AVX3Types::AdjustmentsRecordID::None, itemID );
    }

    /// Find a specific Adjustment Item from a specific Adjustment Record.
    /// MUST be implemented by inheriting subclasses.
    /// Returns nullptr if the Item could not be found.
    virtual AdjustmentItem* FindItem( HamJet::Types::AVX3Types::AdjustmentsRecordID recordID,
            HamJet::Types::AVX3Types::AdjustmentItemID itemID ) const = 0;

    /// Set a specific Adjustment Item to a specific value (as a result of sync'ing with a
    /// Owner or a Peer).
    /// Virtual so it may be overridden by inheriting subclasses if they need extra or
    /// different functionality.
    /// Returns true if the Item exists and was changed.
    virtual bool SyncItem( HamJet::Types::AVX3Types::AdjustmentsRecordID recordID,
            HamJet::Types::AVX3Types::AdjustmentItemID itemID, uint8_t value );


    static void Init();

    static uint8_t DetermineCRC( const AdjustmentsRecordHeader& record );
    static uint16_t DetermineCRC( const CachedAdjustmentsDataHeader& data );
    static void UpdateCRC( AdjustmentsRecordHeader& record );
    static void UpdateCRC( CachedAdjustmentsDataHeader& data );

    static uint16_t NextGeneration( uint16_t generation );
    static uint16_t PreviousGeneration( uint16_t generation );
    static bool GenYIsNewerThanGenX( uint16_t genY, uint16_t genX );

    static HamJet::DataAccess::File::FileID CreateFileID( HamJet::Types::AVX3Types::AdjustmentsRecordID recordID );

    static bool ReadFile( AdjustmentsRecordHeader* pdata );
    static bool ReadFile( CachedAdjustmentsDataHeader* pdata );
    static bool SaveFile( const AdjustmentsRecordHeader* pdata );
    static bool SaveFile( const CachedAdjustmentsDataHeader* pdata );

    // Triggers

    /// Notify that we are 'Initialised'
    /// Any changes to any Adjustments after this will be notified with an 'AdjustmentItemUpdated' Trigger
    ///
    /// @attribute Trigger(AdjustmentsInitialised, Function)
    ///
    static void AdjustmentsInitialised();

    /// @attribute Trigger(AdjustmentItemUpdated, Function)
    ///
    static void AdjustmentItemUpdated( HamJet::Types::AVX3Types::AdjustmentsRecordID recordID,
            HamJet::Types::AVX3Types::AdjustmentItemID itemID, uint8_t newValue );


    static HamJet::DataAccess::NVFileSystem* _pfileSystem;
    static ErrorNo _status;

private:
    static bool ReadFile( HamJet::DataAccess::File::FileID fileID, void* pdata, uint32_t ndata );
    static bool SaveFile( HamJet::DataAccess::File::FileID fileID, const void* pdata, uint32_t ndata );

};


}
