/// Environment Hardware Table Memory Structure for the ESCUeth (EIU PCB 117908).
/// This structure contains calibration and population data.
/// Win32 specific implementation.
///
/// Get() returns a pointer to a static structure with the fields filled according to Configuration options or simdefault defaults.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureGen.py
/// XML Model:
///     BuildTools/CodeGen/MemoryStructuresGen/Source/MemoryStructureModel.py
/// Generator Command Line:
///     -t Templates/Win32MemoryStructure.cpp.tmpl -d ../../Platform/HJTypes/Definitions/Types.xml -o Source/Generated/Win32ESCUethEnvironmentHardwareTable.cpp Definitions/ESCUethEnvironmentHardwareTable.xml
///

// Includes
#include <stdint.h>

#include "HJMemoryStructures/ESCUethEnvironmentHardwareTable.h"
#include "HJDataUtilities/Convert.h"
#include "HJConsoleApp/Configuration.h"

using namespace HamJet::Structures::HJMemoryStructures;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;

// Local data
// Create ESCUethEnvironmentHardwareTable at file scope, with internal linkage to prevent others
// accessing it directly before it is initialised
static ESCUethEnvironmentHardwareTable win32Structure;


// Local functions
static void Init();

/// Get a pointer to a ESCUethEnvironmentHardwareTable.
/// The first time this method is called the table is populated according to Configuration options.
const ESCUethEnvironmentHardwareTable* ESCUethEnvironmentHardwareTable::Get()
{
    static bool initialised = false;
    if (!initialised)
    {
        // Initialise the first time this is called
        Init();
        initialised = true;
    }

    return &win32Structure;
}

static void Init()
{
    // Set the format
    win32Structure.Header.Format.Major = ESCUethEnvironmentHardwareTable::FormatMajor;
    win32Structure.Header.Format.Minor = ESCUethEnvironmentHardwareTable::FormatMinor;

    // Set the length. Not strictly necessary for Win32 as the length check always returns true
    win32Structure.Header.Length = sizeof( ESCUethEnvironmentHardwareTable );

    // Set the fields
    win32Structure.MON5VERHigh = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.MON5VERLow = Convert::ConstantTo<ResistanceHigh>( 15000 );
    win32Structure.InternalADCVREF = Convert::ConstantTo<Voltage>( 3.3 );
    // Least significant bit of first octet = 0 (unicast address);
    // 2nd least significant bit of first octet = 1 (locally administered address);
    // Otherwise all zeroes to be recognisable as default - Node apps should set a unique MAC address via command line parameters
    win32Structure.MACAddressHigh = 0x0200;
    win32Structure.MACAddressHigh = Configuration::GetUInt( "HW", "MACAddressHigh", nullptr, win32Structure.MACAddressHigh );

    // All zeroes to be recognisable as default - Node apps should set a unique MAC address via command line parameters"
    win32Structure.MACAddressLow = 0;
    win32Structure.MACAddressLow = Configuration::GetUInt( "HW", "MACAddressLow", nullptr, win32Structure.MACAddressLow );

}
