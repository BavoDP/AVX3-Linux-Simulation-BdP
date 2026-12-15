/// Helper functions on Boot Instruction

#pragma once

// Includes
#include <stdint.h>

namespace HamJet {
namespace RTE {
namespace Utilities {
namespace BootInstructionHelper
{
    /// Length of a boot instruction with 4 bits data
    static const uint_fast8_t MinimumBootInstructionLength = 4;

    /// Count the length of complete boot instructions in bytes from start to end.
    /// Stop when:
    ///      - reaches invalid instruction
    ///      - reaches the end
    ///
    uint8_t CountBootInstructionsLength( uint8_t* pstartOfInstructions, uint8_t* pendOfInstructions );

    /// Find the location in memory where the instruction identified by code and qualifier
    /// is written until we reaches the end or an invalid instruction.
    /// If not found then will return false, with plocation pointing to the next empty space
    /// in the boot instruction block (which may be the end if the block is full)
    ///
    bool FindBootInstruction( uint8_t code, uint8_t qualifier, uint8_t*& plocation,
                              uint8_t* pstartOfInstructions, uint8_t* pendOfInstructions );
}
}
}
}