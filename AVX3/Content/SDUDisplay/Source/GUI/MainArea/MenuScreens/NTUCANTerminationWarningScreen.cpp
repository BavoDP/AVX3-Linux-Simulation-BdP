/// Class to manage the CAN Termination Warning Screen in the MainScreen area
///

// Includes
#include "NTUCANTerminationWarningScreen.h"

// Defines & Macros
using namespace AVX3;

NTUCANTerminationWarningScreen::NTUCANTerminationWarningScreen( ExitHandler* pconfirm ) :
    _confirm( *pconfirm )
{}

void NTUCANTerminationWarningScreen::HandleNavSelect()
{
    _confirm();
}
