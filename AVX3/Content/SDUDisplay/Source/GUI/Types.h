/// A collection of enums for the GUI.
/// Not code-gen yet (but should be)
///

#pragma once

namespace SDUDisplayTypes
{
    /// These all must be kept aligned with the enums in the SDUQTGUI

    enum class LockState
    {
        NotLockable = 0,
        Unlocked = 1,
        Locked = 2
    };

    // JETfighterStatus
    //  - NotFitted: Vessel has no FFS. JETfighter icon is not shown.
    //  - Active: A JETfighter vessel with FiFi currently in Active state.
    //  - Inactive: A JETfighter vessel and FiFi is not active. Grayed out icon is shown.
    //  - Priming: A JETfighter vessel in Priming state. JETfighter icon is flashing
    enum class JETfighterStatus
    {
        NotFitted = 0,
        Active = 1,
        Inactive = 2,
        Priming = 3
    };

}
