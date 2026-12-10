/// Class to manage the Unit Replacement Screen in the MainScreen area
///

// Includes
#include "UnitReplacementUnavailableScreen.h"

// Defines & Macros
using namespace AVX3;

UnitReplacementUnavailableScreen::UnitReplacementUnavailableScreen( ExitHandler* pexit ) :
    _exit( *pexit )
{}

void UnitReplacementUnavailableScreen::HandleNavSelect()
{
    _exit();
}
