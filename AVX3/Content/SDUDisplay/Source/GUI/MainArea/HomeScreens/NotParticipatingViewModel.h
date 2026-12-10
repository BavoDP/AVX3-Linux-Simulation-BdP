/// Class that models the status of Not Participating Screen for display on the GUI
///

#pragma once

// Includes
#include "SplashScreenSelector.h"

#include "GUI/ViewModel.h"
#include "GUI/GUIAttribute.h"


// Types

namespace AVX3
{
    class NotParticipatingViewModel : public ViewModel
    {
    public:

        explicit NotParticipatingViewModel( const char* pname );

        /// @see ViewModel::Refresh
        ///
        void Refresh() override;

        /// Set the splash screen with the path to the image
        ///
        bool SetSplashScreen( const char* value );

    private:

        // The attributes of this ViewModel
        GUIAttribute<const char*> _splashScreen;
    };

}
