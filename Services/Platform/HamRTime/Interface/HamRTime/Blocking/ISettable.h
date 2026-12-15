/// Interface for the signalling half of an Event.
///
/// @file   ISettable.h
/// @date   19/04/2015
///

#ifndef __ISETTABLE_H__
#define __ISETTABLE_H__

namespace HamJet {
namespace RTE {
namespace Blocking
{
/// Interface for the signalling half of an event.
/// Used so that various types of events, including groups, can be
/// implemented.
///
class ISettable
{
public:
    /// Signal the event, releasing all waiting threads.
    virtual void Set() = 0;
    virtual bool IsSet() = 0;

    static void SafeSet(ISettable* psettable)
    {
        if (psettable != nullptr)
        {
            psettable->Set();
        }
    }

    virtual ~ISettable() = default;
};

}   // namespace Blocking
}   // namespace RTE
}   // namespace HamJet

#endif // __ISETTABLE_H__
