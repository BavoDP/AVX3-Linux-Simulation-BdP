/// A base class for the set of Support Operations that can be performed by the SDUSupport Node.
/// Used to implement the Strategy Pattern for each of the different Support Operations.
///

#pragma once

// Includes
#include "HJTypes/Types.h"

// Types
namespace AVX3
{
    class SupportOperation
    {
    public:
        /// Poll the Support Operation.
        /// Performs any actions and updates the progress.
        ///
        virtual HamJet::Types::HJTypes::PercentageShort Poll() = 0;

        /// The operation is being aborted.
        /// Report an error code if applicable (as the 'Progress').
        /// Default is to keep 'Poll'ing and return whatever that got up to.
        ///
        virtual HamJet::Types::HJTypes::PercentageShort ReportFailure() { return Poll(); }

        /// Perform any actions required when finishing a Support Operation by overriding the destructor.
        ///
        virtual ~SupportOperation() = default;

    protected:
        /// Perform any actions required when starting a Support Operation in the constructor of the derived class.
        ///
        SupportOperation() = default;

        /// A function for conveniently determining progress for node count based operations
        ///
        HamJet::Types::HJTypes::PercentageShort Progress( uint32_t workDone, uint32_t totalWorkload );

    };
}
