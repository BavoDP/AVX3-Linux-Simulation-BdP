/// A CWF Hamilton style Revision.
///
/// @see http://hamctl/trac/wiki/bA2Versioning
/// @see http://hamctl/trac/wiki/NotesOnRevisions
///
/// PENDING:(WLF:) TODO!!! FIXME!!!
/// NOTE that for now we have hand-written Python versions of this code in:
///     Software/Applications/Support/Manufacturing/HJProgrammer/trunk/Platform/HamJet/Utils
///     Software/Applications/Support/Manufacturing/ImageBuilder/trunk/Platform/HamJet/Utils
/// These ALL need to be kept in sync BY HAND at the moment. WALOS.
///
/// @file   Revision.cpp
/// @date   07/08/2015
///

// Includes
#include <HJIdentity/Revision.h>
#include "HamRTime/Utilities/StringHelper.h"

#include <stdio.h>


using namespace HamJet::Characteristics::Identity;


// Defines

// Types

// External data

// Local data

// Constant data
const char Revision::MaxString[] = "IU255";

static_assert(Revision::MaxStringLength >= sizeof(Revision::MaxString), "Revision::MaxStringLength is too small - consider increasing");


// Global data

// Macros

// External Functions

// Local Functions

char* Revision::ToString(char* pinto) const
{
    if (Code == NoCode)
    {
        HamJet::RTE::Utilities::StringHelper::Format( pinto, MaxStringLength, "%c", UnreleasedLetter );
    }
    else
    {
        if (Code > 26)
        {
            HamJet::RTE::Utilities::StringHelper::Format( pinto, MaxStringLength, "%c%c", ( ( Code - 1 ) / 26 ) + 'A' - 1, ( ( Code - 1 ) % 26 ) + 'A' );
        }
        else
        {
            HamJet::RTE::Utilities::StringHelper::Format( pinto, MaxStringLength, "%c", ( ( Code - 1 ) % 26 ) + 'A' );
        }
        if (ReworkLevel != NoRework)
        {
            HamJet::RTE::Utilities::StringHelper::Format( pinto, MaxStringLength, "%s%d", pinto, ReworkLevel );
        }
    }

    return pinto;
}

char* Revision::FieldsToString( char* pinto, uint8_t code, uint8_t reworkLevel )
{
    Revision rev = {code, reworkLevel};
    return rev.ToString(pinto);
}


bool Revision::TryParse(const char* string, Revision& revision)
{
    if (string == NULL)
    {
        return false;
    }
    if (string[0] == UnreleasedLetter)
    {
        if (string[1] != '\0')
        {
            return false;
        }
        revision.Code = NoCode;
        revision.ReworkLevel = NoRework;
        return true;
    }

    if (*string < 'A' || 'Z' < *string)
    {
        return false;
    }
    uint32_t tempCode = *string - 'A' + 1;
    string++;
    if ('A' <= *string && *string <= 'Z')
    {
        tempCode *= 26;
        tempCode += *string - 'A' + 1;
        string++;
    }
    if (tempCode > UINT8_MAX)
    {
        return false;
    }

    uint32_t tempRewk = 0;
    while (*string != '\0' && tempRewk <= UINT8_MAX)
    {
        if (*string < '0' || '9' < *string)
        {
            return false;
        }
        tempRewk *= 10;
        tempRewk += *string - '0';
        string++;
    }
    if (tempRewk > UINT8_MAX)
    {
        return false;
    }
    revision.Code = (uint8_t)tempCode;
    revision.ReworkLevel = (uint8_t)tempRewk;

    return true;
}
