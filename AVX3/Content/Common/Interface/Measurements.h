/// Base class for managing Measurements for the other classes in this Node.
/// Has a very thin default implementation of "No Measurements".
///

#pragma once

// Includes
#include "AVX3Protocol/Protocol.h"
#include "NMEA2000Comms/Requestor.h"
#include "AVX3SystemTracking/NodeTracker.h"
#include "HJFileSystem/FileSystemManager.h"
#include "HamRTime/Patterns/Hermit.h"
#include "HamRTime/Utilities/WrapCounter.h"
#include "HamRTime/ErrorNo.h"

#include "HamRTime/Diagnostics/Trace.h"


// Types
namespace AVX3
{
    // This is a Hermit class with a static public interface, but with protected functions for use by implementations.
    // As this class is abstract, it is expected that the derived implementations will create their Hermit/Singleton instance
    class Measurements : public HamJet::RTE::Patterns::Hermit<Measurements>
    {
    public:
        static ErrorNo Status() { return Exists() ? Instance()._status : ErrorNo::ErrorNotInitialised; }

        // Set-up the Measurements class for use. May be wrapped by inheriting classes for simplification.
        static void SetUp( HamJet::Types::AVX3Types::MeasurementsFunction function );
        static void SetUp( HamJet::Types::AVX3Types::MeasurementsFunction function, uint8_t location, uint8_t instanceNumber = 0 );

        // Attempt to Load the Measurements from NV
        static void Load();

        static HamJet::Types::AVX3Types::MeasurementsFunction Function() { return Exists() ? Instance()._function
                                                                                           : HamJet::Types::AVX3Types::MeasurementsFunction::None; }
        static uint_fast8_t Location() { return Exists() ? Instance()._location : 0; }
        static uint_fast8_t InstanceNumber() { return Exists() ? Instance()._instanceNumber : 0; }
        static HamJet::Types::HJTypes::ValidatedUInt8 Generation() { return Exists() ? Instance()._currentGeneration : GenerationNone; }

        // Reset the Generation back to 'None' - NOTE that a Setup with a 'None' Generation does not get saved to NV
        static void ClearGeneration()
        {
            if ( Exists() )
            {
                Instance()._currentGeneration = GenerationNone;
            }
        }

        // Compare two Generation values to determine if Gen X is indeed better than Gen Y
        static bool GenerationXIsNewerThanY( HamJet::Types::HJTypes::ValidatedUInt8 genX, HamJet::Types::HJTypes::ValidatedUInt8 genY );

        // NOTE that the 'None' Generation is a VALID value of ValidatedUInt8 - it will pass IsValid() but fail IsInRange()
        static constexpr auto GenerationNone = HamJet::Types::HJTypes::ValidatedUInt8::NotFitted;
        static constexpr auto GenerationError = HamJet::Types::HJTypes::ValidatedUInt8::Error;


        /// See if it's time to send the MeasurementsStatus message and if so, send it
        ///
        /// @attribute Handler(CommandTick, 1000)
        static void SendStatus();

        /// Tick along the 'Restore' state machine
        ///
        /// @attribute Handler(CommandTick, 100)
        static void Tick();

        /// Handle a failed Request for a backed-up file - used by the Restore state machine
        ///
        /// @attribute Handler(GroupFunctionError, Function)
        static void HandleRequestError( HamJet::Comms::NMEA2000::GroupFunction* pfunction );

        /// Handle a successful Request for a backed-up file - used by the Restore state machine
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::HJProtocol::PGNumber::PGNNVFile)
        static void HandleNVFileMessage( const HamJet::Protocols::HJProtocol::NVFile& message,
                                         HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                         HamJet::Comms::Network::NetworkPortReference sourceNetwork );

        /// Handle a change of Vessel - BY DEFAULT will wipe the existing Measurements (in fact, the entire 'PersistentVariables' Directory)
        /// The effect can be overridden by implementing classes with the virtual OnChangeOfPositionDetected() function.
        ///
        /// @attribute Handler(NewVesselKeyDetected, Function)
        static void HandleNewVesselKeyDetected();

        /// Handle the entire 'PersistentVariables' Directory being erased (might be by this class, might be by something else)
        ///
        /// @attribute Handler(DirectoryErased, Function)
        ///
        static void HandleDirectoryErased( HamJet::DataAccess::File::DirectoryID directoryID );

        /// Handle an incoming MeasurementsStatus message. This is used to trigger a manual Restore if our Measurements get out-of-date to our Peer.
        /// Not all Measurements implementations have a Peer. Since MeasurementsStatus messages are not "looped-back", those that are peer-less will
        /// simply never see one.
        /// NOTE that we only ever expect to see ONE Peer, or NONE (although the ONE may be seen on two Networks).
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNMeasurementsStatus)
        static void HandleMessage( const HamJet::Protocols::AVX3Protocol::MeasurementsStatus& message,
                                   HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                   HamJet::Comms::Network::NetworkPortReference sourceNetwork );

        static constexpr auto SetupFileID = HJ_FILEID_FROM_PGN( HamJet::Protocols::AVX3Protocol::PGNumber::PGNMeasurementsStatus );

    protected:
        static constexpr bool _Trace = false;

        static constexpr auto _FirstGeneration = HamJet::Types::HJTypes::ValidatedUInt8::Minimum;

        // How many System Credential updates shall we allow a Peer Measurements Node to be newer than us before we manually try to Restore...
        static constexpr uint_fast8_t _NewerPeerGraceCountOut = 10;

        // The Directory that Measurements are stored in
        static constexpr auto _StorageNVDirectoryID = (HamJet::DataAccess::File::DirectoryID)
                                                                                        HamJet::Types::AVX3Types::DirectoryID::PersistentVariables;

        static constexpr HamJet::Types::HJTypes::FileID FileIDFrom( uint32_t pgn, uint8_t qualifier,
                                                                    HamJet::Types::AVX3Types::MeasurementsFunction function,
                                                                    uint8_t location = 0,
                                                                    uint8_t instance = 0 )
        {
            return HJ_FILEID_FROM_PGN_AND_QUALIFIER_AND_CLASSIFIER( pgn, qualifier,
                                                                    ( ( (uint8_t)function & 0xF ) << 4 ) +
                                                                    ( ( location & 0x7 ) << 1 ) +
                                                                    ( ( instance & 0x1 ) ) );
        }

        /// Protected constructor as this class is only meant to be instantiated by itself.
        /// It is a Hermit 'Singleton' class with a static interface.
        ///
        Measurements() :
            _status( ErrorNo::ErrorNotInitialised ),
            _currentGeneration( Measurements::GenerationNone ),
            _function( HamJet::Types::AVX3Types::MeasurementsFunction::Invalid ),
            _location( 0 ),
            _instanceNumber( 0 ),
            // (Interval - 1) to send every (Interval) seconds
            // Initialise to '0' to give ourselves plenty of time to get set-up before we start sending...
            _sendStatusCounter( (_SlowSendStatusInterval - 1), 0 ),
            _outOfDateGraceCounter( 0 ),
            _restoreFileIndex( 0 ),
            _restoreState( RestoreState::Idle ),
            _restoreFile( HamJet::Types::HJTypes::FileID::None ),
            _requestor(),
            _nvfileFields()
        { }
        virtual ~Measurements() = default;

        /// Customisable setup validity check - can be used to check things outside Measurements (such as Propulsion-Line Location)
        virtual bool SetupIsValid() const { return true; };

        /// Helper method for the backup/restore procedure. For each measurement function/location, this method
        /// will return a series of file ID's that are to be backed up/restored.
        /// This method is called in sequence with index=0, 1, ... and will return FileID::None to signify end-of-list
        virtual HamJet::Types::HJTypes::FileID GetFileID( uint32_t index ) const = 0;

        /// Helper method for the Restore procedure.
        /// Translates the requested File ID (generated by GetFileID()) back into a Local File ID for storage in these Measurements.
        virtual HamJet::Types::HJTypes::FileID LocalFileIDFrom( HamJet::Types::HJTypes::FileID backupFileID ) const;

        /// Custom "Reset To Defaults" implementation
        /// Should ONLY Reset the Measurement values and do NOTHING else - do not touch the Generation, and do not pull the 'Updated' Trigger
        virtual void ResetMeasurements() = 0;
        /// Custom "Load from NV" implementation - return 'true' if at least one Measurement was loaded
        /// Should ONLY Load the Measurement values and do NOTHING else - do not touch the Generation, and do not pull the 'Updated' Trigger
        virtual bool LoadMeasurements() = 0;
        /// Notify other code that Measurements have changed.
        /// A Measurements implementation MUST override this with a simple call to "MeasurementsUpdated()" - that's all.
        /// This is required so we can EXCLUDE Measurements in the Doxyfile and is due to the way VisualStudio does dependencies.
        /// Because of the design of this class, VisualStudio tries to link everything before excluding it - and because the base class calls
        /// 'MeasurementsUpdated()' the VisualStudio Linker requires it to exist before it can remove it. So the base class calls this instead and
        /// relies on the implementing class to pull the Trigger. This solution is preferred over others as the code will not compile if the
        /// implementor forgets to do this.
        /// Implementing classes are free to call 'MeasurementsUpdated()' directly with impunity. Funnily enough, GCC doesn't have the same problem.
        /// It will happily EXCLUDE Measurements without the existence of 'MeasurementsUpdated()'.
        virtual void PullUpdatedTrigger() const = 0;

        /// Customisable function called when a change of Vessel OR a change of location/function within the same Vessel is detected.
        /// By default will wipe the existing Measurements (in fact, the entire 'PersistentVariables' Directory).
        virtual void OnChangeOfPositionDetected();

        /// Customisable function to find the source of Measurements Backup.
        /// Needs to be customisable to stop an Active VCUControl/CCUControl node from trying to restore a backup from itself!
        virtual const HamJet::Models::SystemModels::AVX3::NodeNetworkInfo* FindBackupNodeNetworkInfo() const
        {
            // By default, we get Backup from the vessel leader node
            if ( auto* pnode = HamJet::SystemAccess::AVX3::NodeTracker::FindVesselLeaderNode();
                 pnode != nullptr )
            {
                return pnode->FirstPresentNetworkInfo();
            }
            return nullptr;
        }
        /// Customisable function to determine the File ID of the Setup file in the Measurements Backup.
        /// Needs to be customisable as Measurements Backups themselves use their own copy as their Peer's Backup.
        virtual HamJet::Types::HJTypes::FileID BackupSetupFileID() const
        {
            // By default, the File ID includes all the toppings...
            return FileIDFrom( HamJet::Protocols::AVX3Protocol::PGNumber::PGNMeasurementsStatus, 0, Function(), Location(), InstanceNumber() );
        }
        /// Customisable function to determine the Directory ID of the Measurements Backup we will restore from.
        /// Needs to be customisable as Measurements Backups themselves use their own copy as their Peer's Backup.
        virtual HamJet::Types::HJTypes::DirectoryID BackupDirectory() const
        {
            // By default, we restore from the 'Backup' directory
            return (HamJet::Types::HJTypes::DirectoryID)HamJet::Types::AVX3Types::DirectoryID::Backup;
        }

        // Attempt to Load the last saved Setup and Generation from NV.
        void LoadSetupFile();
        // Save the current Setup and Generation into NV IF it is valid. NOTE that a Setup with a 'None' Generation does not get saved to NV.
        void SaveSetupFile();

        void PollRestore();
        void AdvanceToNextFile();
        bool RequestFile( HamJet::Types::HJTypes::FileID fileID );
        void HandleRequestFailed();
        void HandleRequestSucceeded( const HamJet::Protocols::HJProtocol::NVFile& message );


        // NOTE that this template is *NOT* used for reading the Setup File - ONLY Measurements files.
        // Setup File reading/writing uses the new(-ish) `FileSystemManager::Load/StoreParameterGroup<>()` method but the Measurements
        // files haven't been translated to that yet due to File ID / Qualifier messiness.
        // PENDING:(WLF:) Translate all Measurements file reading/writing to use `FileSystemManager::Load/StoreParameterGroup<>()` and prune this...
        //
        // This needs to be 'static' so it can be 'protected' and callable by static functions (message handlers, etc) in implementation classes.
        // If it wasn't static it would need to be 'public' or we'd need to do something convoluted with Hermit.
        template<typename PG>
        static bool ReadPGfromFile( HamJet::DataAccess::File::FileID fileID, PG& pg )
        {
            ErrorNo result = ErrorInvalid;
            HamJet::DataAccess::NVFileSystem* pfileSystem = HamJet::DataAccess::FileSystemManager::NVFileSystem();
            if ( pfileSystem != nullptr )
            {
                uint8_t pgData[pg.MaxEncodedSize];
                uint32_t bytesRead;

                result = pfileSystem->ReadFile( _StorageNVDirectoryID, fileID, pg.MaxEncodedSize, pgData, &bytesRead );
                if ( (ErrorOK == result) || (ErrorTruncated == result) )
                {
                    result = pg.UnpackFromBytes( pgData, bytesRead ) ? ErrorNo::ErrorOK : ErrorNo::ErrorInvalid;
                }
            }
            HamJet::RTE::Diagnostics::Trace::WriteLineIf( _Trace, "%s: %s PGN(%u)", __FUNCTION__,
                                                                                    ( ErrorOK == result ) ? "Read" : "FAILED TO READ",
                                                                                    pg.PGN() );
            return ( ErrorOK == result );
        }

        // NOTE that this template is *NOT* used for writing the Setup File - ONLY Measurements files.
        // It saves the Setup File itself if it messes with it - and recursing this would be a bad thing!
        // PENDING:(WLF:) Translate all Measurements file reading/writing to use `FileSystemManager::Load/StoreParameterGroup<>()` and prune this...
        //
        // This needs to be 'static' so it can be 'protected' and callable by static functions (message handlers, etc) in implementation classes.
        // If it wasn't static it would need to be 'public' or we'd need to do something convoluted with Hermit.
        template<typename PG>
        static bool SavePGtoFile(HamJet::DataAccess::File::FileID fileID, const PG& values)
        {
            ErrorNo result = ErrorInvalid;
            HamJet::DataAccess::NVFileSystem* pfileSystem = HamJet::DataAccess::FileSystemManager::NVFileSystem();
            if ( pfileSystem != nullptr )
            {
                uint8_t valuesBytes[values.MaxEncodedSize];

                values.PackIntoBytes( valuesBytes, values.MaxEncodedSize );
                result = pfileSystem->WriteFile( _StorageNVDirectoryID, fileID, values.MaxEncodedSize, valuesBytes );
                if ( ErrorNoEntry == result )
                {
                    result = pfileSystem->CreateFile( _StorageNVDirectoryID, fileID, values.MaxEncodedSize, valuesBytes );
                }
                if ( ErrorOK != result )
                {
                    // Do nothing, previous values (and Generation) are kept
                }
                else
                {
                    // Updated - increment the Generation and save it...
                    Instance().AdvanceToNextGeneration();
                    Instance().SaveSetupFile();
                }
            }
            HamJet::RTE::Diagnostics::Trace::WriteLineIf( _Trace, "%s: %s PGN(%u)", __FUNCTION__,
                                                                                    ( ErrorOK == result ) ? "Saved" : "FAILED TO SAVE",
                                                                                    values.PGN() );
            return ( ErrorOK == result );
        }

        /// Trigger pulled to notify other code that Measurements values have been changed.
        ///
        /// @attribute Trigger(MeasurementsUpdated, Function)
        ///
        /// NOTE that the trigger is pulled regardless of the actual state of the Measurements - the
        /// measurements may be empty. Handlers are responsible for checking if the Measurements
        /// they need are actually present and correct.
        static void MeasurementsUpdated();

        ErrorNo _status;

    private:
        HamJet::Types::HJTypes::ValidatedUInt8 NextGeneration() const;
        void AdvanceToNextGeneration() { _currentGeneration = NextGeneration(); }

        HamJet::Types::HJTypes::ValidatedUInt8 _currentGeneration;
        HamJet::Types::AVX3Types::MeasurementsFunction _function;
        uint8_t _location;
        uint8_t _instanceNumber;

        // Fast-Rate Measurements Status control - sends abs(X) Statuses at 1-second rate on change (and at start-up)
        static constexpr int8_t _OnChangeSendStatusCount = -10;
        // Slow-Rate Measurements Status control - sends Status every (X) seconds while stable
        static constexpr int8_t _SlowSendStatusInterval = 10;
        // Counter used to send Measurements Status messages (on a 1-second Tick)
        // Negative value triggers sending every second - positive value controls sending at a slower rate
        HamJet::RTE::Utilities::WrapCounter<int8_t> _sendStatusCounter;

        // Counter used to trigger a Restore if we get out-of-date from a Peer for too long.
        // Not all Measurements implementations have a Peer. Since MeasurementsStatus messages are not "looped-back", those that are peer-less will
        // simply never see one.
        // NOTE that we only ever expect to see ONE Peer, or NONE (although the ONE may be seen on two Networks).
        uint8_t _outOfDateGraceCounter;

        enum RestoreState : uint8_t
        {
            Idle = 0,
            RetrieveNext,
            RetrieveWait,
            SetupFile,
            SetupFileWait,
            Success
        };
        uint8_t _restoreFileIndex;
        RestoreState _restoreState;
        HamJet::Types::HJTypes::FileID _restoreFile;

        HamJet::Comms::NMEA2000::Requestor _requestor;
        HamJet::Protocols::HJProtocol::NVFileParameterPairs _nvfileFields;
    };

}
// namespace AVX3
