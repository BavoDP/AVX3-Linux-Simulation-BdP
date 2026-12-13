/// Version information for NMEA2000Protocol Library.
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
///     -D BUILD_NUMBER=0 -t ../../BuildTools/CodeGen/VersionGen/Templates/VersionNumber.cs.tmpl -o /mnt/c/Development/AVX3-Linux-Simulation-BdP3/AVX3HWEmulators/Platform/HJProtocolFramework/HamJet.Protocol//Source/Generated/NMEA2000Protocol/VersionNumber.cs Version-NMEA2000Protocol.xml
///

using System;

namespace HamJet.Versioning
{
    // PENDING:(WLF:) This should be part of HamJet.Services.Characteristics.Identity...
    enum VersionStage
    {
        Release = 0,
        ReleaseCandidate,
        Beta,
        InDevelopment
    }

    class VersionNumber
    {
        public const UInt16 Major = 1;
        public const UInt16 Minor = 0;
        /// '0' = 'Unpatched'; 1 is the first patch
        public const UInt16 Patch = 0;

        public const UInt32 Build = 0;

        public const VersionStage Stage = VersionStage.InDevelopment;

        /// The Version as a Windows-compatible string - suitable for use
        /// as 'AssemblyVersion' in AssemblyInfo files.
        /// Note that AssemblyVersion does NOT include 'Build' and 'Patch' info.
        public const String AssemblyVersion = "1.0.*";

        /// The File Version as a Windows-compatible string - suitable for use
        /// as 'AssemblyFileVersion' in AssemblyInfo files.
        /// Note that 'Build' ALWAYS equals '0' for AssemblyFileVersion.
        public const String FileVersion = "1.0.0.0";

        /// The FULL Product Version as a Windows-compatible string - suitable
        /// for use as 'AssemblyInformationalVersion' in AssemblyInfo files,
        /// and for presentation (in GUIs and as a response to '--version').
        public const String ProductVersion = "1.0.0.0-DEV";

    }
}
