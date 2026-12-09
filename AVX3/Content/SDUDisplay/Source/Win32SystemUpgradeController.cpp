/// Win32 Platform specific implementation for System Upgrade Controller
///

// Includes
#include "SystemUpgradeController.h"

#include <Windows.h>

using namespace AVX3;

// Constant data
const char* StartingFilePath = "./starting";

bool SystemUpgradeController::StartingFileExits()
{
    DWORD fileAttribute = GetFileAttributes( StartingFilePath );
    return ( fileAttribute != INVALID_FILE_ATTRIBUTES );
}

void SystemUpgradeController::RemoveStartingFile()
{
    DeleteFile( StartingFilePath );
}

