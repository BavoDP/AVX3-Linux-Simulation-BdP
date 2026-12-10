/// Linux Platform specific implementation for System Upgrade Controller
///

// Includes
#include "SystemUpgradeController.h"

#include <stdio.h>
#include <unistd.h>

// Defines & Macros
using namespace AVX3;

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

const char* systemUpgradeStartingFile = "/tmp/system-upgrade-properties/state/starting";

// Local Functions

// Class Implementation

bool SystemUpgradeController::StartingFileExits()
{
    return ( access( systemUpgradeStartingFile, F_OK ) == 0 );
}

void SystemUpgradeController::RemoveStartingFile()
{
    remove( systemUpgradeStartingFile );
}