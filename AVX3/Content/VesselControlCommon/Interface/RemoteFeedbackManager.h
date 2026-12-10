/// Remote Feedback Manager
///
/// Sends the VesselVectorFeedback message
///

#pragma once

//Includes
#include "AVX3SystemModel/Layout/RemoteController.h"

#include "RateLimitedSender.h"


namespace AVX3
{
    // Types

    class RemoteFeedbackManager
    {
    public:

        /// Sends the vessel vector feedback at the fast rate, if required.
        ///
        /// @attribute Handler(FeedbackSync, Function)
        ///
        static void HandleFeedbackSync( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController );

        /// Sends the vessel vector feedback regularly at the default rate.
        /// PENDING - Currently just sending once per second because no-one
        /// is actually using this method
        ///
        /// @attribute Handler(CommandTick, 1000)
        ///
        static void Tick() { SendFeedback( false ); }

    private:

        static void SendFeedback( bool immediately );

        static RateLimitedSender _feedbackSender;
    };

}
// namespace AVX3

