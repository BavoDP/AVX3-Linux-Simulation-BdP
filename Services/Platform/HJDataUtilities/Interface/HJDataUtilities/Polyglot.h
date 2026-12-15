/// A poly(morphic) glo(bal) t(ype).
/// The intended use case is to "translate" the language of static member function calls to one of a number of possible implementations.
/// It will dispatch against a static Instance that provides an Interface to an object of whatever internal type it is currently holding.
///

#pragma once

#include "Builder.h"

namespace HamJet::Data::Utilities
{
    /// Usage:
    /// Given:
    /// struct Road
    /// {
    ///     virtual void Take() = 0;
    /// };
    /// and
    /// struct HighRoad : public Road { void Take() override {...} }
    /// struct LowRoad : public Road { void Take() override {...} }
    ///
    /// You can use Polyglot to create:
    /// struct RoadToLochLomond : public Polyglot<RoadToLochLomond, Road, HighRoad, LowRoad> {...}
    ///
    /// To allow global dispatch (ie, from anywhere) to whatever implementation is Made or Emplaced internally.
    ///
    /// Usage is similar to HamRTimes Highlander:
    /// if ( RoadToLochLomond::Exists() )
    /// {
    ///     RoadToLochLomond::Instance().Take();
    /// }
    ///
    /// With the caveat that you MUST be rigourous about checking. Sometimes with a Highlander you will get away with not checking,
    /// as at certain points in time you can reasonably expect them to Exist, as Highlanders are mostly created at a known point in time,
    /// and are Immortal (as per their namesake).
    /// Polyglots on the other hand may phase in and out of existence based on runtime information, so naively calling
    /// RoadToLochLomond::Instance().Take() is much, much more likely to be a bug that will bite you only at certain times and only in
    /// certain configurations.
    ///
    /// IMPORTANT: It is a valid thing for a Polyglot to do to Destroy its implementation in order to disable a feature!
    ///
    /// Access to a Polyglot is also not thread-safe unless assured by external synchronisation.
    /// There is no protection to stop a change of implementation in the middle of a function call (or to Destroy after a check to Exists).
    /// So, use must be limited such that configuration and access are done on the same thread, or sychronised by other means.
    ///
    /// For the same reason you should never try to cache the Instance of a Polyglot outside of its class.
    ///
    /// In summary, with a Highlander: "There can be only one". With a Polyglot: "There can be only one at a time, and quite often none".
    ///
    /// Note that the TagT CRTP here is ONLY as a tag type. This addition allows you to define multiple instances of the same interface
    /// and types without clashing with other definitions.
    /// There is no requirement placed on TagT other than that it is a unique type, and the type just being declared
    /// as an inheritor is just a perfect one to pick.
    ///
    /// With that said, do NOT do
    /// class RoadToLochLomond : public Polyglot<struct Tag{}, Road, HighRoad, LowRoad> {...}
    /// as while it may work for a time, another struct Tag{} declaration somewhere else may later interfere with it.
    /// This is even the case if you think you're safe inside your own namespace!
    ///
    template<typename TagT, typename InterfaceT, typename... Ts>
    class Polyglot
    {
    public:
        /// This must be checked each time before accessing Instance
        ///
        static bool Exists() { return _builder.Exists(); }

        /// Get the Instance in terms of the common Interface
        ///
        static InterfaceT& Instance()
        {
            // The Builder would also assert in this case, however doing it here may ease debugging
            _TRACE_ASSERT_( _builder.Exists() );
            return _builder.Get();
        }

    protected:
        // The inheriting class (and solely the inheriting class) is responsible for the Making, Emplacing, and/or Destroying the concrete
        // implementations of InterfaceT listed as Ts....
        static inline Builder<InterfaceT, Ts...> _builder;
    };
}
