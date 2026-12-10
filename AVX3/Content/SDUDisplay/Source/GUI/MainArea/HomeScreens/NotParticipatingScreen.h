/// Static class to manage the Not Participating Screen in the MainScreen area
///

#pragma once

// Includes
#include "NotParticipatingViewModel.h"

// Types

namespace AVX3
{
    class NotParticipatingScreen
    {
    public:
        /// Refresh all ViewModels in this manager
        ///
        static void Refresh();

        static void SetSplashScreen( const char* value );

    private:
        // Private constructor as this is a static class
        NotParticipatingScreen() = delete;

        static NotParticipatingViewModel _screenViewModel;
    };
}
