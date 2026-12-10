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
/// @file   Revision.h
/// @date   07/08/2015
///

#ifndef __REVISION_H__
#define __REVISION_H__

// Includes
#include <stdint.h>


// Defines

// Types

namespace HamJet {
namespace Characteristics {
namespace Identity
{

    /// A CWF Hamilton style Revision. Used for representing anything physical
    /// such as drawings, PCBs, and assemblies.
    ///
    /// '0' is used for a pre-release product. 'A' is the first released drawing.
    /// This tracks up to 'Z' and then to 'AA', 'AB', etc. The rework is a patch
    /// level after the drawing release.
    ///
    struct Revision
    {
        /// The revision Code as a single number. Uses the standard HJ encoding (as
        /// used in blueARROW) where: 0 = '0' (unreleased); 1 = 'A'; 26 = 'Z';
        /// 27 = 'AA'; etc.
        uint8_t Code;
        /// The Rework Level as a number. '0' means 'No Rework'.
        uint8_t ReworkLevel;

        /// Code for a revision that is 'unreleased' (still in development).
        /// Also the name of a really good Pearl Jam album....
        static const uint8_t NoCode = 0;
        /// Character representation of a revision that is 'unreleased'.
        static const char UnreleasedLetter = '0';
        /// Code for a revision with no rework level
        static const uint8_t NoRework = 0;

        /// Returns a combined copy of this version encoded as
        /// MSLetter << 16 | Letter << 8 | Rework Level
        ///
        uint32_t Combined() const
        {
            uint32_t result;

            if (Code == NoCode)
            {
                result = ((uint32_t)NoCode << 8);
            }
            else
            {
                result = ((uint32_t)((Code % 26) + 'A' - 1) << 8);
                if (Code > 26)
                {
                    result |= ((uint32_t)((Code / 26) + 'A' - 1) << 16);
                }
            }
            return result | ReworkLevel;
        };

        /// Return the string representation of this Revision assembled into the
        /// provided buffer.
        ///
        char* ToString(char* pinto) const;

        /// Return the string representation of a set of Revision fields assembled
        /// into the provided buffer.
        ///
        static char* FieldsToString(char* pinto, uint8_t code, uint8_t reworkLevel);

        /// Tries to convert the string representation of a release and rework
        /// level to its Revision equivalent. A return value indicates whether the
        /// conversion succeeded or failed.
        ///
        /// The name and prototype form come from C#.
        ///
        /// @return         true on success (string is a valid revision)
        ///
        static bool TryParse(const char* string, Revision& revision);

        /// A string representing the maximum value that can be printed.
        static const char MaxString[];
        /// The maximum buffer length required by ToString().
        static const uint32_t MaxStringLength = 8;
    };

} // namespace Identity
} // namespace Characteristics
} // namespace HamJet


// Global data

// Macros

// Functions

#endif // __REVISION_H__
