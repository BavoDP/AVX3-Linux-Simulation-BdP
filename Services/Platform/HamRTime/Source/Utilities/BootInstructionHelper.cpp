/// Helper functions on Boot Instruction

// Includes
#include "HamRTime/Utilities/BootInstructionHelper.h"


// Defines

// Types

// External data

// Local data

// Constant data
namespace HamJet {
namespace RTE {
namespace Utilities {
namespace BootInstructionHelper
{
    /// Private function.
    /// Return the length of a boot instruction
    /// WARNING: this does not check out of bound or instruction validity!
    uint_fast8_t BootInstructionLength( uint8_t* pbootInstruction )
    {
        if ( pbootInstruction == nullptr )
        {
            return 0;
        }
        else
        {
            // WARNING: this does not check out of bound!
            return ( pbootInstruction[2] & 0x0F ) + 4;
        }
    }

    /// Private function.
    /// Return whether a boot instruction is valid starts from
    /// pbootInstruction and ends at pendOfInstructions.
    bool IsValidInstruction( uint8_t* pbootInstruction, uint8_t* pendOfInstructions )
    {
        if ( ( pbootInstruction == nullptr ) || ( pendOfInstructions == nullptr ) )
        {
            return false;
        }

        bool isValid = false;
        // See if it could fit.
        if ( ( pbootInstruction + MinimumBootInstructionLength - 1 ) <= pendOfInstructions )
        {
            // Now get the full length check if it really fits.
            uint8_t* pendOfInstruction = pbootInstruction + BootInstructionLength( pbootInstruction ) - 1;
            if ( pendOfInstruction <= pendOfInstructions )
            {
                if ( ( ( pbootInstruction[0] >> MinimumBootInstructionLength ) & 0x0F ) != ( ~( pbootInstruction[0] ) & 0x0F ) )
                {
                    // Invalid Boot Instruction code! pbootInstruction[0] != [IIII ~(IIII)]
                    // Leave isValid be false.
                }
                else if ( pbootInstruction[2] != ( uint8_t )( ~( pbootInstruction[3 + ( pbootInstruction[2] & 0x0F )] ) ) )
                {
                    // Invalid data check! pbootInstruction[3 + Length] != ~(pbootInstruction[2])
                    // Leave isValid be false.
                }
                else
                {
                    // Valid Boot Instruction!
                    isValid = true;
                }
            }
        }
        return isValid;
    }

    uint8_t CountBootInstructionsLength( uint8_t* pstartOfInstructions, uint8_t* pendOfInstructions )
    {
        if ( ( pstartOfInstructions == nullptr ) || ( pendOfInstructions == nullptr ) )
        {
            return 0;
        }

        // Loop through .boot_scratch until:
        //  - we reach the end; or
        //  - the Boot Instruction is invalid
        uint8_t* plocation = pstartOfInstructions;
        while ( plocation < pendOfInstructions )
        {
            if ( IsValidInstruction( plocation, pendOfInstructions ) )
            {
                // Jump to the start of the next instruction.
                plocation += BootInstructionLength( plocation );
            }
            else
            {
                // Instruction is invalid.
                break;
            }
        }

        return ( plocation - pstartOfInstructions );
    }

    bool FindBootInstruction( uint8_t code, uint8_t qualifier, uint8_t*& plocation,
                                                     uint8_t* pstartOfInstructions, uint8_t* pendOfInstructions )
    {
        if ( ( pstartOfInstructions == nullptr ) || ( pendOfInstructions == nullptr ) )
        {
            return false;
        }

        plocation = pstartOfInstructions;
        bool found = false;

        // Loop through .boot_scratch until:
        //  - we reach the end or an invalid instruction; or
        //  - we find this Code + Qualifier pair
        while ( plocation < pendOfInstructions )
        {
            if ( IsValidInstruction( plocation, pendOfInstructions ) )
            {
                // Valid Boot Instruction! Is it the same as what we're being asked to add?
                if ( ( plocation[0] == ( uint8_t )code ) && ( plocation[1] == qualifier ) )
                {
                    // This is the SAME Instruction
                    // Bang out now and leave plocation pointing here
                    found = true;
                    break;
                }
                // Advance to what would be the start of the next Instruction
                plocation += BootInstructionLength( plocation );
            }
            else
            {
                // Reaches an invalid instruction!
                break;
            }
        }

        if ( plocation > pendOfInstructions )
        {
            plocation = pendOfInstructions;
        }

        return found;
    }
}
}
}
}
