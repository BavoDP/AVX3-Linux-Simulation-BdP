/// Mock JUST ENOUGH of the required Function Triggers for Unit Tests.
///

#include "FFSInterfaceSTM.h"
#include "AIO.h"

void AVX3::FFSInterfaceSTM::StateChanged( State previous, State current )
{
    (void)previous;
    (void)current;
}

void AVX3::FFSInterfaceSTM::SignalEmitted( Signal signal )
{
    (void)signal;
}

void AVX3::AIO::AIOConfigurationUpdated()
{
}
