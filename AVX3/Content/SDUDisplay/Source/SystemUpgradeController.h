/// Static class for controlling system upgrade
///

#pragma once

// Includes

// Defines

// Types

namespace AVX3
{
class SystemUpgradeController
{
public:

    enum class State
    {
        Starting,
        InProgress,
        Succeeded,
        Failed
    };

    /// Ticks the controller's state
    /// @attribute Handler(CommandTick, 500)
    ///
    static void Tick();

private:
    // Private constructor as this is a static class
    SystemUpgradeController() = delete;
    ~SystemUpgradeController() = delete;

    static State _state;

    static void SetState( State state );

    static bool StartingFileExits();
    static void RemoveStartingFile();

};
}

// Global data

// Macros

// Functions

