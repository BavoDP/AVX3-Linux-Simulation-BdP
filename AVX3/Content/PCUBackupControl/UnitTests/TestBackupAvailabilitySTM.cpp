/// Test the Backup Availability STM
///
/// @file   TestBackupAvailabilitySTM.cpp
/// @date   10/10/2018
///

// Includes
#include "gtest/gtest.h"
#include "HamRTime/Extensions/UnitTest/GoogleTest.h"

#include "BackupIndex.h"

#include "AVX3SystemModel/Physical/Units/BackupInputUnit.h"
#include "RateLimitedSender.h"
#include "HJFileSystem/FileSystemManager.h"
#include "AVX3SystemModel/SystemModel.h"

#include "PCUBackupControl.h"

#include "BackupAvailabilityManager.h"

using namespace AVX3;
using namespace HamJet::Protocols;
using namespace HamJet::Types;
using namespace HamJet::Models::SystemModels::AVX3;

PCUBackupControlNodeRecord::ContextSection context = PCUBackupControlNodeRecord::ContextSection
{
    PCUBackupControlNodeRecord::ContextSection::LocalData{ HamJet::Types::HJTypes::PropulsionLineLocation::StarboardOuter },
    // Don't care about the rest.
};
PCUBackupControlNodeRecord::ContextSection& PCUBackupControl::Context()
{
    return context;
}

// Mock RateLimitedSender
RateLimitedSender::RateLimitedSender( bool unused /*=false*/ ) :
    _defaultIsSuperSlow( false )
{
    // Do nothing.
}

bool RateLimitedSender::Send( HamJet::Protocols::BaseProtocol::IParameterGroup* parameterGroup, bool changed,
    HamJet::Comms::Network::NetworkPortReference /* = HamJet::Comms::Network::NetworkService::AllNetworks */,
    HamJet::Protocols::ISO11783Protocol::Address /* = HamJet::Protocols::ISO11783Protocol::AddressGlobal */,
    uint32_t additionalGrace /* = 0 */)
{
    // Send nothing.
    return true;
}

HamJet::DataAccess::NVFileSystem* HamJet::DataAccess::FileSystemManager::NVFileSystem()
{
    // Get nothing.
    return nullptr;
}

class BackupSystemModelMocks
{
public:
    BackupSystemModelMocks()
    {
    }

    // PENDING: Only supports two areas and one control station for each area.
    static const uint32_t AreaCount = 2;
    static const uint32_t ControlStationPerAreaCount = 1;
    static const uint32_t BackupControlSetCount = AreaCount * ControlStationPerAreaCount;

    SystemModel TheModel;
    HamJet::Models::SystemModels::AVX3::Area* pArea[AreaCount];
    HamJet::Models::SystemModels::AVX3::ControlStation* pControlStation[ControlStationPerAreaCount * AreaCount];
    HamJet::Models::SystemModels::AVX3::BackupControlSet* pBackupControlSet[BackupControlSetCount];
    BackupInputUnit BackupUnits[6];

    void MockBackupInit()
    {
        for ( int i = 0; i < AreaCount; i++ )
        {
            // Two areas
            pArea[i] = new HamJet::Models::SystemModels::AVX3::Area();
            pArea[i]->SetParentSystem(TheModel);

            // One station per area
            pControlStation[i] = new HamJet::Models::SystemModels::AVX3::ControlStation();
            pControlStation[i]->SetParentArea( *pArea[i] );
        }

        for ( int i = 0; i < BackupControlSetCount; i++ )
        {
            pBackupControlSet[i] = new HamJet::Models::SystemModels::AVX3::BackupControlSet();
            pBackupControlSet[i]->SetParentControlStation( *pControlStation[i] );
            pBackupControlSet[i]->SetTargetPropulsionLine( HamJet::Types::HJTypes::PropulsionLineLocation::StarboardOuter );
        }

        BackupIndex::Init( TheModel );
    }

    void MockClear()
    {
        for ( int i = 0; i < 2; i++ )
        {
            delete pArea[i];
        }

        for ( int i = 0; i < 2; i++ )
        {
            delete pControlStation[i];
        }

        for ( int i = 0; i < 2; i++ )
        {
            delete pBackupControlSet[i];
        }

        TheModel.Clear();
    }
};
BackupSystemModelMocks mocks;

class TestBackupAvailabilitySTM : public testing::Test
{
public:

    void SetUp() override
    {
        mocks.MockBackupInit();
        for ( int i = 0; i < mocks.BackupControlSetCount; i++ )
        {
            _pstateMachines[i].SetInControl( i == _inControlIndex );
            mocks.pControlStation[i]->SetIsInControl( i == _inControlIndex );
        }

        BackupAvailabilityManager::_pinControlStation = mocks.pControlStation[_inControlIndex];
        BackupAvailabilityManager::_requestingBackup = false;
        BackupAvailabilityManager::HandleSystemModelUpdated();
    }

    void TearDown() override
    {
        mocks.MockClear();
    }

protected:

    void SetLockedOut( bool locked )
    {
        BackupAvailabilityManager::SetLockedOut( locked );
    }

    int _inControlIndex = 0;

    BackupAvailabilitySTM* _pstateMachines = BackupAvailabilityManager::_backupAvailabilitySTM;
    bool* _prequestingBackup = &BackupAvailabilityManager::_requestingBackup;
};

TEST_F( TestBackupAvailabilitySTM, TestInitialState )
{
    // WHEN1: Backup Controllers are initialised.
    // THEN1: All state machines are in Standby State.
    //        requestingBackup is false

    // WHEN1
    // See: TestBackupAvailabilitySTM::SetUp()

    // THEN1
    for ( int i = 0; i < mocks.BackupControlSetCount; i++ )
    {
        EXPECT_EQ( _pstateMachines[i].GetState(), BackupAvailabilitySTM::State::Standby );

        EXPECT_FALSE( _pstateMachines[i].RequestingBackup() );
    }
}

TEST_F( TestBackupAvailabilitySTM, TestInControlEnterBackup )
{
    // WHEN1: One backup controller is in control
    //        On/Off button is pressed on this controller
    // THEN1: This controller is in ActiveAndStationInControl state
    //        requestingBackup is true
    //        All other controllers are in ActiveAndStationNotInControl state

    // WHEN1
    _pstateMachines[_inControlIndex].OnOffPressed();

    // THEN1
    for ( int i = 0; i < mocks.BackupControlSetCount; i++ )
    {
        if ( i == _inControlIndex )
        {
            EXPECT_EQ( _pstateMachines[i].GetState(), BackupAvailabilitySTM::State::ActiveAndStationInControl );
        }
        else
        {
            EXPECT_EQ( _pstateMachines[i].GetState(), BackupAvailabilitySTM::State::ActiveAndStationNotInControl );
        }
        EXPECT_TRUE( _pstateMachines[i].RequestingBackup() );
    }
}

TEST_F( TestBackupAvailabilitySTM, TestInControlExitBackup )
{
    // WHEN1: System is in backup. All backup controllers are in their correct state.
    //        On/Off button is pressed on the in control backup controller.
    // THEN1: All backup controllers are in Standby state.
    //        requestingBackup is false.

    // WHEN 1
    _pstateMachines[_inControlIndex].OnOffPressed();

    // Trun it off.
    _pstateMachines[_inControlIndex].OnOffPressed();

    // THEN 1

    for ( int i = 0; i < mocks.BackupControlSetCount; i++ )
    {
        EXPECT_EQ( _pstateMachines[i].GetState(), BackupAvailabilitySTM::State::Standby );
        EXPECT_FALSE( _pstateMachines[i].RequestingBackup() );
    }
}

TEST_F( TestBackupAvailabilitySTM, TestNotInControlEnterBackup )
{
    // WHEN1: One backup controller is in control
    //        On/Off button is pressed on other controller
    // THEN1: Only this in control backup controller is in ActiveAndStationInControl state
    //        requestingBackup is true
    //        All other controllers are in ActiveAndStationNotInControl state

    // WHEN 1
    _pstateMachines[_inControlIndex + 1].OnOffPressed();

    // THEN 1
    for ( int i = 0; i < mocks.BackupControlSetCount; i++ )
    {
        if ( i == _inControlIndex )
        {
            EXPECT_EQ( _pstateMachines[i].GetState(), BackupAvailabilitySTM::State::ActiveAndStationInControl );
        }
        else
        {
            EXPECT_EQ( _pstateMachines[i].GetState(), BackupAvailabilitySTM::State::ActiveAndStationNotInControl );
        }
        EXPECT_TRUE( _pstateMachines[i].RequestingBackup() );
    }
}

TEST_F( TestBackupAvailabilitySTM, TestNotInControlExitBackup )
{
    // WHEN1: System is in backup. All backup controllers are in their correct state.
    //        On/Off button is pressed on the NOT in control backup controller.
    // THEN1: Nothing happens.

    // WHEN 1
    _pstateMachines[_inControlIndex].OnOffPressed();

    // Record the states
    bool priorRequestBackup[mocks.BackupControlSetCount];
    BackupAvailabilitySTM::State priorStates[mocks.BackupControlSetCount];
    for ( int i = 0; i < mocks.BackupControlSetCount; i++ )
    {
        priorStates[i] = _pstateMachines[i].GetState();
        priorRequestBackup[i] = _pstateMachines[i].RequestingBackup();
    }

    // Press the On/Off button of the NOT in control backup controller.
    _pstateMachines[_inControlIndex + 1].OnOffPressed();

    // THEN 1
    // Nothing changes.
    for ( int i = 0; i < mocks.BackupControlSetCount; i++ )
    {
        EXPECT_EQ( _pstateMachines[i].GetState(), priorStates[i] );
        EXPECT_EQ( _pstateMachines[i].RequestingBackup(), priorRequestBackup[i] );
    }
}

TEST_F( TestBackupAvailabilitySTM, TestExitBackupWhenAllBIUsLostComms )
{
    // WHEN1: System is in backup. All backup controllers are in their correct state.
    //        All BIUs lost comms.
    // THEN1: All backup controllers are in Standby state.
    //        requestingBackup is false.

    // WHEN 1
    _pstateMachines[_inControlIndex].OnOffPressed();

    for ( uint32_t i = 0; i < mocks.BackupControlSetCount; i++ )
    {
        _pstateMachines[i].AllBIUsLostComms();
    }

    // THEN 1
    for ( int i = 0; i < mocks.BackupControlSetCount; i++ )
    {
        EXPECT_EQ( _pstateMachines[i].GetState(), BackupAvailabilitySTM::State::Standby );
        EXPECT_FALSE( _pstateMachines[i].RequestingBackup() );
    }
}

TEST_F( TestBackupAvailabilitySTM, TestInBackupLockedOut )
{
    // WHEN1: System is in backup. All backup controllers are in their correct state.
    //        System is locked.
    // THEN1: The in control backup controller stays in ActiveAndStationInControl state.
    //        All other controllers are in Unavailable state.
    //        requestingBackup stays true.
    // WHEN2: Control Transfer to the second control station. Unlock due to control transfer.
    // THEN2: Only the second backup controller is in ActiveAndStationInControl state.
    //        All other controller are in ActiveAndStationNotInControl state.

    // WHEN 1
    _pstateMachines[_inControlIndex].OnOffPressed();

    SetLockedOut( true );

    // THEN 1
    for ( int i = 0; i < mocks.BackupControlSetCount; i++ )
    {
        if ( i == _inControlIndex )
        {
            EXPECT_EQ( _pstateMachines[i].GetState(), BackupAvailabilitySTM::State::ActiveAndStationInControl );
        }
        else
        {
            EXPECT_EQ( _pstateMachines[i].GetState(), BackupAvailabilitySTM::State::Unavailable );
        }
        EXPECT_TRUE( _pstateMachines[i].RequestingBackup() );
    }

    // WHEN 2
    _inControlIndex = 1;
    for ( int i = 0; i < mocks.BackupControlSetCount; i++ )
    {
        _pstateMachines[i].SetInControl( i == _inControlIndex );
        mocks.pControlStation[i]->SetIsInControl( i == _inControlIndex );
    }

    // THEN 2
    for ( int i = 0; i < mocks.BackupControlSetCount; i++ )
    {
        if ( i == _inControlIndex )
        {
            EXPECT_EQ( _pstateMachines[i].GetState(), BackupAvailabilitySTM::State::ActiveAndStationInControl );
        }
        else
        {
            EXPECT_EQ( _pstateMachines[i].GetState(), BackupAvailabilitySTM::State::ActiveAndStationNotInControl );
        }
        EXPECT_TRUE( _pstateMachines[i].RequestingBackup() );
    }
}

TEST_F( TestBackupAvailabilitySTM, TestNotInBackupLockedOut )
{
    // WHEN1: System is not in backup
    //        System is now locked
    // THEN1: The in control controller is in Standby state
    //        requestingBackup is false
    //        All other controllers are in Unavailable state

    // WHEN 1
    SetLockedOut( true );

    // THEN 1
    for ( int i = 0; i < mocks.BackupControlSetCount; i++ )
    {
        if ( i == _inControlIndex )
        {
            EXPECT_EQ( _pstateMachines[i].GetState(), BackupAvailabilitySTM::State::Standby );
        }
        else
        {
            EXPECT_EQ( _pstateMachines[i].GetState(), BackupAvailabilitySTM::State::Unavailable );
        }
        EXPECT_FALSE( _pstateMachines[i].RequestingBackup() );
    }
}