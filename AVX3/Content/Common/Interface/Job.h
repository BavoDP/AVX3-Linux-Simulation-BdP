/// Abstractions of jobs which have conditional starting and progressive working functions.
///
/// @file   Job.h
/// @date   14/09/2015
///

#pragma once

// Includes
#include "HamRTime/Patterns/Functor.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Utilities/StringHelper.h"

// Defines

// Types

// Global data

// Macros

// Functions

namespace AVX3
{
    class IJob
    {
    public:
        /// Return true if work should be done
        ///
        virtual bool NeedsWork() = 0;

        /// Return true if more work should be done
        /// (not if the work worked)
        ///
        virtual bool DoWork() = 0;

        /// Should be overridden to provide a useful name for this job for the purposes of diagnostics and
        /// trace statements
        /// The Name() should avoid the 'Handle' prefix and 'Job' suffix in order to reduce clutter on
        /// the FieldSupport diagnostics screens
        ///
        virtual const char* Name() const = 0;

        /// This is used by the diagnostic infrastructure to fetch a description of the last executed Job
        /// i.e. The work performed in the last DoWork call.
        /// This call should populate the pdescription buffer with either a static name of the job or,
        /// for tick and PDU processing type jobs, a string detailing the work performed. (see overridden
        /// implementations for examples)
        /// The default implementation here just uses the job name
        ///
        virtual void GetDescription( char* pdescription, uint32_t descriptionSize ) const
        {
            HamJet::RTE::Utilities::StringHelper::Copy( pdescription, descriptionSize, Name() );
        }
    };

    class Job : public IJob
    {
    public:
        Job(HamJet::RTE::Patterns::IFunctor0<bool>* pWork, HamJet::RTE::Patterns::IFunctor0<bool>* pConditional);

        bool NeedsWork() override;
        bool DoWork() override;

    protected:
        HamJet::RTE::Patterns::IFunctor0<bool>* _pWork;
        HamJet::RTE::Patterns::IFunctor0<bool>* _pConditional;

    };

    class UnconditionalJob : public Job
    {
    public:
        UnconditionalJob(HamJet::RTE::Patterns::IFunctor0<bool>* pWork);

    private:
        static HamJet::RTE::Patterns::Function<bool> _unconditional;
        static bool Unconditional() { return true; }
    };

    class OneShotJob : public Job
    {
    public:
        OneShotJob(HamJet::RTE::Patterns::IFunctor0<void>* pWork, HamJet::RTE::Patterns::IFunctor0<bool>* pConditional);

    private:
        HamJet::RTE::Patterns::IFunctor0<void>* _pOneShotWork;
        HamJet::RTE::Patterns::Functor<OneShotJob, bool> _oneShot;
        bool OneShotDoWork();
    };

    class OneShotUnconditionalJob : public Job
    {
    public:
        OneShotUnconditionalJob(HamJet::RTE::Patterns::IFunctor0<void>* pWork);

    private:
        HamJet::RTE::Patterns::IFunctor0<void>* _pOneShotWork;
        HamJet::RTE::Patterns::Functor<OneShotUnconditionalJob, bool> _oneShot;
        bool OneShotDoWork();

        static HamJet::RTE::Patterns::Function<bool> _unconditional;
        static bool Unconditional() { return true; }
    };

    template<typename A>
    class OneShotUnconditionalJob1 : public Job
    {
    public:
        OneShotUnconditionalJob1( HamJet::RTE::Patterns::IFunctor1<void, A>* pWork, HamJet::RTE::Patterns::IFunctor0<A>* pWorkArg );

    private:
        HamJet::RTE::Patterns::IFunctor1<void, A>* _pOneShotWork;
        HamJet::RTE::Patterns::Functor<OneShotUnconditionalJob1, bool> _oneShot;
        HamJet::RTE::Patterns::IFunctor0<A>* _pWorkArg;
        bool OneShotDoWork();

        HamJet::RTE::Patterns::Function<bool> _unconditional;
        static bool Unconditional() { return true; }
    };

    template<typename A>
    OneShotUnconditionalJob1<A>::OneShotUnconditionalJob1( HamJet::RTE::Patterns::IFunctor1<void, A>* pWork, HamJet::RTE::Patterns::IFunctor0<A>* pWorkArg )
        : Job( &_oneShot, &_unconditional ), _pOneShotWork( pWork ), _oneShot( this, &OneShotUnconditionalJob1<A>::OneShotDoWork ),
          _pWorkArg( pWorkArg ), _unconditional( &OneShotUnconditionalJob1<A>::Unconditional )
    {
    }

    template<typename A>
    bool OneShotUnconditionalJob1<A>::OneShotDoWork()
    {
        _TRACE_ASSERT_( _pOneShotWork != nullptr );
        _TRACE_ASSERT_( _pWorkArg != nullptr );

        if ( ( _pOneShotWork != nullptr ) && ( _pWorkArg != nullptr ) )
        {
            ( *_pOneShotWork )( ( *_pWorkArg )( ) );
        }

        // One shots are always complete on the first attempt
        return false;
    }

    template<typename A>
    class Job1 : public IJob
    {
    public:
        Job1(HamJet::RTE::Patterns::IFunctor1<bool, A>* pWork, HamJet::RTE::Patterns::IFunctor0<A>* pWorkArg, HamJet::RTE::Patterns::IFunctor0<bool>* pConditional);

        bool NeedsWork() override;
        bool DoWork() override;

    protected:
        HamJet::RTE::Patterns::IFunctor1<bool, A>* _pWork;
        HamJet::RTE::Patterns::IFunctor0<bool>* _pConditional;
        HamJet::RTE::Patterns::IFunctor0<A>* _pWorkArg;
    };

    template<typename A>
    Job1<A>::Job1(HamJet::RTE::Patterns::IFunctor1<bool, A>* pWork, HamJet::RTE::Patterns::IFunctor0<A>* pWorkArg, HamJet::RTE::Patterns::IFunctor0<bool>* pConditional)
        : _pWork(pWork), _pConditional(pConditional), _pWorkArg(pWorkArg) { }

    template<typename A>
    bool Job1<A>::NeedsWork()
    {
        _TRACE_ASSERT_(_pConditional != nullptr);

        if (_pConditional != nullptr)
        {
            return (*_pConditional)();
        }

        // No conditional set
        return false;
    }

    template<typename A>
    bool Job1<A>::DoWork()
    {
        _TRACE_ASSERT_(_pWork != nullptr);
        _TRACE_ASSERT_(_pWorkArg != nullptr);

        if ((_pWork != nullptr) && (_pWorkArg != nullptr))
        {
            return (*_pWork)((*_pWorkArg)());
        }

        // No work is assigned
        return false;
    }

}
