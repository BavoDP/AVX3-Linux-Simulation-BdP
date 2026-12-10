/// Manages the Parameters and Configuration from the Node Record for the other classes in this Node.
///

#include "BIUConsoleParameters.h"
#include "BIUConsole.h"

using namespace AVX3;
using namespace HamJet::Types;

DataItem<bool> BIUConsoleParameters::_reverseInputAndFeedbackAreInverted( false );
DataItem<HJTypes::Discrete> BIUConsoleParameters::_canTermination( HJTypes::Discrete::NotFitted );

void BIUConsoleParameters::Init()
{
    if ( BIUConsole::NodeRecordExists() )
    {
        _reverseInputAndFeedbackAreInverted.Set( BIUConsole::Configuration().Local.ReverseInputAndFeedbackAreInverted );
        _canTermination.Set( BIUConsole::Configuration().Local.CANTermination );
    }
    else
    {
        _reverseInputAndFeedbackAreInverted.ResetToDefault();
        _canTermination.ResetToDefault();
    }
    NewParametersLoaded();
}

bool BIUConsoleParameters::ReverseInputAndFeedbackAreInverted()
{
    return _reverseInputAndFeedbackAreInverted.Value();
}

HJTypes::Discrete BIUConsoleParameters::CANTermination()
{
    return _canTermination.Value();
}
