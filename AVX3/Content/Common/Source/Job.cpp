/// Abstractions of jobs which have conditional starting and progressive working functions.
///
/// @file   Job.cpp
/// @date   15/09/2015
///

// Includes
#include "Job.h"
#include "HamRTime/Diagnostics/Trace.h"

// Defines

// Types
HamJet::RTE::Patterns::Function<bool> AVX3::UnconditionalJob::_unconditional(&UnconditionalJob::Unconditional);
HamJet::RTE::Patterns::Function<bool> AVX3::OneShotUnconditionalJob::_unconditional(&OneShotUnconditionalJob::Unconditional);

// Global data

// Macros

// Functions

namespace AVX3
{
    Job::Job(HamJet::RTE::Patterns::IFunctor0<bool>* pWork, HamJet::RTE::Patterns::IFunctor0<bool>* pConditional)
        : _pWork(pWork), _pConditional(pConditional)
    {
        // Do nothing
    }

    bool Job::NeedsWork()
    {
        _TRACE_ASSERT_(_pConditional != nullptr);

        if (_pConditional != nullptr)
        {
            return (*_pConditional)();
        }

        // No conditional set
        return false;
    }

    bool Job::DoWork()
    {
        _TRACE_ASSERT_(_pWork != nullptr);

        if (_pWork != nullptr)
        {
            return (*_pWork)();
        }

        // No work is assigned
        return false;
    }

    UnconditionalJob::UnconditionalJob(HamJet::RTE::Patterns::IFunctor0<bool>* pWork)
        : Job(pWork, &_unconditional)
    {
    }

    OneShotJob::OneShotJob(HamJet::RTE::Patterns::IFunctor0<void>* pWork, HamJet::RTE::Patterns::IFunctor0<bool>* pConditional)
        : Job( &_oneShot, pConditional ), _pOneShotWork( pWork ), _oneShot( this, &OneShotJob::OneShotDoWork )
    {
    }

    bool OneShotJob::OneShotDoWork()
    {
        _TRACE_ASSERT_(_pOneShotWork != nullptr);

        if (_pOneShotWork != nullptr)
        {
            (*_pOneShotWork)();
        }

        // One shots are always complete on the first attempt
        return false;
    }

    OneShotUnconditionalJob::OneShotUnconditionalJob(HamJet::RTE::Patterns::IFunctor0<void>* pWork)
        : Job( &_oneShot, &_unconditional ), _pOneShotWork( pWork ), _oneShot( this, &OneShotUnconditionalJob::OneShotDoWork )
    {
    }

    bool OneShotUnconditionalJob::OneShotDoWork()
    {
        _TRACE_ASSERT_(_pOneShotWork != nullptr);

        if (_pOneShotWork != nullptr)
        {
            (*_pOneShotWork)();
        }

        // One shots are always complete on the first attempt
        return false;
    }

} // namespace AVX3

