/// Version information for HJ IPC (Inter-Process Communication) Component Group.
///
/// Automagically generated - Do not edit!
///
/// For an explanation of Versioning in HJ code, see:
/// "\\hamctl\Information Libraries\Activities Library\Asset Activities\Control Systems\AVX3\Development\Design\2015-01 Source Code Organisation\Deliverables\Software Versioning.pdf"
///
/// Generator:
///     BuildTools/CodeGen/VersionGen/Source/VersionGen.py
/// XML Model:
///     BuildTools/CodeGen/VersionGen/Source/VersionModel.py
/// Generator Command Line:
///     -D BUILD_NUMBER=0 -t ../../../BuildTools/CodeGen/VersionGen/Templates/VersionNumber.h.tmpl -o Source/Generated/VersionNumber.h ../Version-HJIPC.xml Version-HamJet.IPC.Directory.xml
///

#pragma once

// Includes
#include <stdint.h>
#include "HJTypes/Types.h"


// Defines & Macros
#define VERSION_MAJOR       1
#define VERSION_MINOR       8
/// '0' = 'Unpatched'; 1 is the first patch
#define VERSION_PATCH       0

#define DEFAULT_PACKAGE_SET     0
#define DEFAULT_PACKAGE_PATCH   0

/// Version 'Build' number is always '0' on development machines - it is only
/// set properly by the Build Server.
/// See: "\\hamctl\Information Libraries\Activities Library\Asset Activities\Control Systems\AVX3\Development\Design\2015-01 Source Code Organisation\Deliverables\Software Versioning.pdf"
#define VERSION_BUILD       0uL

#define VERSION_STAGE       HamJet::Types::HJTypes::VersionStage::InDevelopment

/// The File Version as a Windows-compatible string - suitable for use
/// as 'FileVersion' in .rc files.
/// Note that 'Build' ALWAYS equals '0' for FileVersion / FILEVERSION.
#define FILE_VERSION        "1.8.0.0"

/// The FULL Product Version as a Windows-compatible string - suitable
/// for use as 'ProductVersion' in .rc files,
/// and for presentation (in GUIs and as a response to '--version').
#define PRODUCT_VERSION     "1.8.0.0-DEV"


// Types

// Global data

// Functions
