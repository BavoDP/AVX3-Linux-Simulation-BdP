/// A CWF Hamilton style Version.
///
/// PENDING:(WLF:) TODO!!! FIXME!!!
/// NOTE that for now we have a hand-written Python version of this code in:
///     Software/Scripts/HamJet/Utils/HJVersion.py
/// This is used by: ApplicationCRCer; HJProgrammer; ImageBuilder.
/// These need to be kept in sync BY HAND at the moment. Just until we can SWIG it...
///
/// @file   Version.cpp
/// @date   07/04/2016
///

// Includes
#include "HJIdentity/Version.h"
#include "HamRTime/Utilities/StringHelper.h"

#include <cstdio>
#include <string.h>


using namespace HamJet::Characteristics::Identity;
using namespace HamJet::Types::HJTypes;


// Defines & Macros

// Types

// External data

// Local data

// Constant data
//                                "123456789012345678901234567890"
const char Version::MaxString[] = "255.65535.999999999.255-BETA";
static_assert( Version::MaxStringLength >= sizeof(Version::MaxString),
                "Version::MaxStringLength is too small - consider increasing" );

//                                       "1234567890123456789012345"
const char PackageVersion::MaxString[] = "65535.999999999.254-BETA";
static_assert( PackageVersion::MaxStringLength >= sizeof(PackageVersion::MaxString),
                "PackageVersion::MaxStringLength is too small - consider increasing" );


// Global data

// External Functions

// Local Functions
namespace
{

bool TextToNumber(const char*& ptext, uint32_t* pnumber, uint32_t maxNumber, bool dotTerminated)
{
    if (ptext[0] < '0' || '9' < ptext[0])
    {
        return false;
    }
    // Larger than this we cannot parse due to the number wrapping in 32 bits.
    // Another possible solution is to use a uint64_t for the number but I
    // didn't want to go there...
    if (maxNumber > 999999999)
    {
        maxNumber = 999999999;
    }
    *pnumber = 0;
    while ('0' <= *ptext && *ptext <= '9' && *pnumber < maxNumber)
    {
        *pnumber *= 10;
        *pnumber += *ptext - '0';
        // Increment this rather than indexing so we leave the caller at the end of the number
        ptext++;
    }
    if (*pnumber > maxNumber || (dotTerminated && *ptext != '.'))
    {
        return false;
    }
    if (dotTerminated)
    {
        // Step over the '.'
        ptext++;
    }
    return true;
}

const char* StageAbbreviation( HamJet::Types::HJTypes::VersionStage stage )
{
    switch (stage)
    {
    case VersionStage::Release:
        return "";
    case VersionStage::ReleaseCandidate:
        return "-RC";
    case VersionStage::Beta:
        return "-BETA";
    case VersionStage::InDevelopment:
        return "-DEV";
    default:
        return "-???";
    }
}

}


char* Version::ToString(char* pinto) const
{
    uint32_t build = Build < MaxBuild ? Build : MaxBuild;
    HamJet::RTE::Utilities::StringHelper::Format(pinto, MaxStringLength, "%d.%d.%d.%d%s", Major, Minor, build, Patch, StageAbbreviation(Stage));
    return pinto;
}


char* Version::FieldsToString(char* pinto, uint8_t major, uint16_t minor, uint32_t build, uint8_t patch, HamJet::Types::HJTypes::VersionStage stage)
{
    Version ver = { major, minor, build, patch, stage };
    return ver.ToString(pinto);
}

bool Version::TryParse(const char* string, Version& version)
{
    if (string == nullptr)
    {
        return false;
    }

    uint32_t temp;
    if (!TextToNumber(string, &temp, MaxMajor, true))
    {
        return false;
    }
    version.Major = temp;

    if (!TextToNumber(string, &temp, MaxMinor, true))
    {
        return false;
    }
    version.Minor = temp;

    if (!TextToNumber(string, &temp, MaxBuild, true))
    {
        return false;
    }
    version.Build = temp;

    if (!TextToNumber(string, &temp, MaxPatch, false))
    {
        return false;
    }
    version.Patch = temp;

    if (*string == '\0')
    {
        version.Stage = VersionStage::Release;
        return true;
    }
    if (strcmp(string, StageAbbreviation(VersionStage::ReleaseCandidate)) == 0)
    {
        version.Stage = VersionStage::ReleaseCandidate;
        return true;
    }
    if (strcmp(string, StageAbbreviation(VersionStage::Beta)) == 0)
    {
        version.Stage = VersionStage::Beta;
        return true;
    }
    if (strcmp(string, StageAbbreviation(VersionStage::InDevelopment)) == 0)
    {
        version.Stage = VersionStage::InDevelopment;
        return true;
    }

    return false;
}


char* PackageVersion::ToString(char* pinto) const
{
    uint32_t build = Build < MaxBuild ? Build : MaxBuild;
    if ( Patch == PatchNotFitted )
    {
        HamJet::RTE::Utilities::StringHelper::Format( pinto, MaxStringLength, "%d.%d%s", Set, build, StageAbbreviation( Stage ) );
    }
    else
    {
        HamJet::RTE::Utilities::StringHelper::Format( pinto, MaxStringLength, "%d.%d.%d%s", Set, build, Patch, StageAbbreviation( Stage ) );
    }
    return pinto;
}

uint32_t PackageVersion::Hash() const
{
    return ( (uint32_t) Set << 20 ) | ( ( Build & 0xFFFF ) << 4 ) | ( (uint32_t) Stage & 0x0F );
}


char* PackageVersion::FieldsToString(char* pinto, uint16_t set, uint32_t build, uint8_t patch, HamJet::Types::HJTypes::VersionStage stage)
{
    PackageVersion ver = { set, build, patch, stage };
    return ver.ToString(pinto);
}

bool PackageVersion::TryParse(const char* string, PackageVersion& version)
{
    if (string == nullptr)
    {
        return false;
    }

    uint32_t temp;
    if (!TextToNumber(string, &temp, MaxSet, true))
    {
        return false;
    }
    version.Set = temp;

    if (!TextToNumber(string, &temp, MaxBuild, false))
    {
        return false;
    }
    version.Build = temp;

    if ( *string == '.' )
    {
        // Package has a Patch - Step over the '.'
        string++;
        if (!TextToNumber(string, &temp, MaxPatch, false))
        {
            return false;
        }
        version.Patch = temp;
    }
    else
    {
        version.Patch = PatchNotFitted;
    }

    if (*string == '\0')
    {
        version.Stage = VersionStage::Release;
        return true;
    }
    if (strcmp(string, StageAbbreviation(VersionStage::ReleaseCandidate)) == 0)
    {
        version.Stage = VersionStage::ReleaseCandidate;
        return true;
    }
    if (strcmp(string, StageAbbreviation(VersionStage::Beta)) == 0)
    {
        version.Stage = VersionStage::Beta;
        return true;
    }
    if (strcmp(string, StageAbbreviation(VersionStage::InDevelopment)) == 0)
    {
        version.Stage = VersionStage::InDevelopment;
        return true;
    }

    return false;
}
