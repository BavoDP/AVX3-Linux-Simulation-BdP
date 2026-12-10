/// State machine to control the logic of programming nodes in the network
///

#pragma once

//Includes
#include "Generated/BaseSoftwareUpdateSTM.h"

#include "HJTypes/Types.h"
#include "HJDataUtilities/Convert.h"
#include "HamRTime/Patterns/Functor.h"
#include <stdint.h>

namespace AVX3
{

// Forward declare this for our callback
class SoftwareUpdateProcedure;

class SoftwareUpdateSTM : public BaseSoftwareUpdateSTM
{
public:
    SoftwareUpdateSTM( HamJet::RTE::Patterns::Functor<SoftwareUpdateProcedure, void, SoftwareUpdateSTM::State>& stateChangedCallback ):
        BaseSoftwareUpdateSTM(),
        _stateChangedCallback( stateChangedCallback ),
        _updatingNetwork0( false ),
        _needToSwitchNetwork( false ),
        _network0Progress( Zero ),
        _network1Progress( Zero )
    {
        StartMachine();
    };
    /// IStateMachine Changed() function implementation.
    /// Calls the StateChanged() Trigger function.
    ///
    void Changed( State previous, State current ) const override;

    /// IStateMachine Emit() function implementation.
    /// Calls the SignalEmitted() Trigger function.
    ///
    void Emit( Signal signal ) const override;

    /// Updating network0 flag. True if updating network0. Otherwise network1.
    ///
    bool UpdatingNetwork0() const { return _updatingNetwork0; }
    void SetUpdatingNetwork0( bool updatingNetwork0 ) { _updatingNetwork0 = updatingNetwork0; }

    void SetBothNetworksRequiredProgramming( bool bothNetworksRequiredProgramming ) { _bothNetworksRequiredProgramming = bothNetworksRequiredProgramming; }

    /// Return true if there is no failure on programing.
    ///
    bool AllNodesProgrammedOK();

    /// Return true if we need to switch to the other network.
    ///
    bool NeedToSwitchNetwork();

    /// Return true if the local console node is in the update required table.
    ///
    bool UpdateLocalConsoleNodeRequired();

    /// Switch to network1.
    ///
    void SwitchToNetwork1() { SetUpdatingNetwork0(false); }

    /// Add the state percentage to the progress.
    ///
    void AddProgress();

    /// Clear the progress percentage for the current network.
    ///
    void ClearNetworkProgress();

    /// Add the skipped percentage because we've just skipped the local console node.
    ///
    void AddSkippedLocalConsolePercentage();

    /// Add the skipped percentage because we've just skipped the network nodes.
    ///
    void AddSkippedNetworkNodesPercentage();

    /// Return the progress percentage handled by the state machine.
    /// Note: this excludes IdentifyAndProgramNodeOverallPercentage and it is handled in the procedure,
    ///
    HamJet::Types::HJTypes::PercentageShort Progress() const;

    /// Return the overall percentage for the given state.
    ///
    HamJet::Types::HJTypes::PercentageShort StateOverallPercentage( State state ) const;

    static constexpr auto Zero = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::PercentageShort>( 0 );
    // We only need to reset one network if only one network programming is required.
    static constexpr auto DoResetOnOneOfTwoNetworkOverallPercentage = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::PercentageShort>( 2 );
    static constexpr auto DoResetOnOnlyOneNetworkOverallPercentage = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::PercentageShort>( 4 );
    // If local console node programing is not required, DoExceptionReset and WaitForNetworkExitBoot are added to the next step.
    static constexpr auto DoExceptionResetOnOneOfTwoNetworkOverallPercentage = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::PercentageShort>( 2 );
    static constexpr auto DoExceptionResetOnOnlyOneNetworkOverallPercentage = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::PercentageShort>( 4 );
    static constexpr auto WaitForNetworkExitBootOnOneOfTwoNetworkOverallPercentage = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::PercentageShort>( 1 );
    static constexpr auto WaitForNetworkExitBootOnOnlyOneNetworkOverallPercentage = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::PercentageShort>( 2 );
    static constexpr auto WaitForLocalConsoleNodeExitBootOnOneOfTwoNetworkOverallPercentage = WaitForNetworkExitBootOnOneOfTwoNetworkOverallPercentage;
    static constexpr auto WaitForLocalConsoleNodeExitBootOnOnlyOneNetworkOverallPercentage = WaitForNetworkExitBootOnOnlyOneNetworkOverallPercentage;

private:
    HamJet::RTE::Patterns::Functor<SoftwareUpdateProcedure, void, SoftwareUpdateSTM::State>& _stateChangedCallback;

    bool _updatingNetwork0;
    bool _needToSwitchNetwork;
    bool _bothNetworksRequiredProgramming;

    HamJet::Types::HJTypes::PercentageShort _network0Progress;
    HamJet::Types::HJTypes::PercentageShort _network1Progress;
};
}
