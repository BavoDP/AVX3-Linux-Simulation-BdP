/// A static class to initialise the common classes provided by this library, and to provide declarations of
/// functions usually provided by a Node App class, so that consumers can implement them to route calls
/// inside this library to the actual Node App class.

#pragma once

#include "xJUCommon/xJUConsoleInputMap.h"
#include "InputButton.h"

namespace AVX3
{
class xJUCommon
{
public:
    /// Initialise common static classes.
    /// Intended to be called at the start of the Node App constructor,
    /// before things like Input Mappings are used.
    ///
    static void Init();

    /// @see Node::NodeRecordVersionFaultIsPresent.
    /// Must be implemented in the Node App itself.
    ///
    static bool NodeRecordVersionFaultIsPresent();

    /// @see Node::NodeRecordContentFaultIsPresent.
    /// Must be implemented in the Node App itself.
    ///
    static bool NodeRecordContentFaultIsPresent();

    /// Function to determine whether a Source FunctionalityFault is present.
    /// Must be implemented in the Node App itself.
    ///
    static bool SourceFunctionalityFaultIsPresent();

    /// Function to determine whether a System Constraints Exceeded Fault is present.
    /// Must be implemented in the Node App itself.
    ///
    static bool SystemConstraintsExceeded();

    /// Function to determine if a particular button is ok (not Stuck and not Unknown)
    ///
    /// @param   function  The Button Function to check
    ///
    /// @return  True if is IsUp, IsNotFitted, IsPressed or IsHeld. False otherwise.
    ///
    static bool ButtonIsOk( Button::Function function );

    /// Function to determine the state of the Dead-Man Switch Failsafe
    ///
    /// @return True if Dead-Man Switch is NOT FITTED, OR is Ok AND is 'Active' (the Man is "Alive")
    ///         False if the switch is fitted AND state cannot be determined OR is 'Inactive' (the Man is "Presumed Dead")
    ///
    static bool FailsafeIsConnected();

private:
    static InputButton _takeControlButton;
    static HamJet::RTE::Collections::ReferenceVector<Button, xJUConsoleInputMap::ButtonCount - 1> _otherButtons;
};
}
