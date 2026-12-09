/// A common base class for Procedures that step through Support Operations
/// Used to implement the Strategy Pattern for controlling the SDUSupport Node
/// through multiple different Procedures.
///

#pragma once

// Includes
#include "HamRTime/Timing/ExpiryTimer.h"
#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"
#include "AVX3Protocol/Protocol.h"

// Types
namespace AVX3
{
    class SupportProcedure
    {
    public:
        /// Create an idle procedure (initial Support Operation is None, until Start is called).
        ///
        SupportProcedure();

        /// A Sequence is finished when it is destructed.
        /// Inheriting classes should override the destructor if any cleanup is required.
        ///
        virtual ~SupportProcedure() = default;

        /// Start the Sequence.
        ///
        virtual void Start() = 0;

        /// Update the Sequence with the current Feedback and Progress.
        /// May result in a state change when a Support Operation is completed or fails.
        ///
        virtual void Update( const HamJet::Protocols::AVX3Protocol::SupportOperationsSync& feedbackSync ) = 0;

        /// Get the overall progress, which takes into account all the Operations in the Procedure.
        ///
        virtual HamJet::Types::HJTypes::PercentageShort Progress() const = 0;

        /// Tick the Sequence.
        /// May result in a state change if the current Support Operation has timed out.
        ///
        void Tick();

        /// Get the current Operation of the Procedure that should be
        /// performed.
        ///
        HamJet::Types::AVX3Types::SupportOperation Operation() const;

    protected:
        /// Start the next operation.
        /// Automatically starts the timer with the correct timeout for that operation.
        ///
        void StartOperation( HamJet::Types::AVX3Types::SupportOperation operation );

        HamJet::Types::HJTypes::PercentageShort _progress;

        // Timer is protected so that a Procedure may take control of it itself if it so desires...
        // This allows for more cleverer Timeouts such as a period of no change in progress...
        HamJet::RTE::Timing::ExpiryTimer _timer;

        // If the Progress has changed, we re-kick the Timer so we effectively have a Timeout that is the maximum allowable Time
        // between Nodes picking up their Node Records and changing their System Key.
        // This takes the guesswork out of trying to pick a time that's long enough for the largest Systems, but not so long that we sit
        // still for too long on small Systems...
        static constexpr uint32_t _WaitForSystemCredentialSynchronisationPerNodeTimeout = 30'000;

        // If the Progress has changed, we re-kick the Timer so we effectively have a Timeout that
        // is the maximum allowable Time between programming sectors of a Node.
        // This takes the guesswork out of trying to pick a time that's long enough for the largest
        // Systems, but not so long that we sit still for too long on small Systems...
        // Based on programming timeout per sector with retries and rounding up for safety
        static constexpr uint32_t _IdentifyAndProgramNodeTimeout = 40'000;

    private:
        // PENDING: Timeouts require tuning and systems definition.
        static constexpr uint32_t _OverrideSystemTimeout = 10'000;
        static constexpr uint32_t _StopSystemTimeout = 5'000;
        static constexpr uint32_t _ReformatNVFileSystemTimeout = 5'000;
        static constexpr uint32_t _CheckAndCorrectVesselIdentifierTimeout = 8'000;
        static constexpr uint32_t _ReplaceUnitTimeout = 2 * 60'000;
        // Fall-back Timeout if the individual Procedure doesn't want to be clever about it...
        static constexpr uint32_t _WaitForSystemCredentialSynchronisationTimeout = 60'000;
        static constexpr uint32_t _ScanProgramImagesTimeout = 1'000;
        static constexpr uint32_t _DoResetTimeout = 1'500;
        // Support node needs 15s to do this operation. We wait a little bit longer here.
        static constexpr uint32_t _WaitForNetwork0OperationalTimeout = 18'000;

        static constexpr uint32_t _RetrieveNodeRecordsAndMemberMapTimeout = 2 * 60'000;
        static constexpr uint32_t _RetrieveVesselIdentifierTimeout = 5'000;

        HamJet::Types::AVX3Types::SupportOperation _operation;
    };
}
