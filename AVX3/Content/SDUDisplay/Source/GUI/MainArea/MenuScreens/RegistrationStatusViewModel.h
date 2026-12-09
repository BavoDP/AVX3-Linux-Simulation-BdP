/// Class that models the View of the Registration Status.
///

#pragma once

// Includes
#include "GUI/ViewModel.h"
#include "GUI/GUIAttribute.h"
#include "HamRTime/Utilities/CrockfordBase32.h"

// Defines

// Types

namespace AVX3 {

    class RegistrationStatusViewModel : public ViewModel
    {
    public:
        // PENDING: If you are touching this file, might as well move this enum class to SDUDisplay/Source/GUI/Types.h
        // Note: duplicated in SDUQTGUI Types.h
        enum class RegistrationStatus
        {
            Unknown = 0,
            Exempt = 1,
            UpToDate = 2,
            Required = 3,
            Mismatch = 4,
            RequiredWithUpdateData = 5,
            Count
        };

        /// Construct the RegistrationStatusViewModel
        ///
        RegistrationStatusViewModel();

        /// @see ViewModel::Refresh
        ///
        void Refresh() override;


        /// Set the Registration Status
        ///
        bool SetStatus( RegistrationStatus status );

        /// Set the Vessel Key. Note: Will encode it for a friendlier
        /// user experience. Will also cache the value so this can be
        /// set repeatedly with no performance concerns.
        ///
        bool SetVesselKey( HamJet::Types::HJTypes::Key32 vesselKey );

    protected:
        // The attributes of this ViewModel
        GUIAttribute<uint32_t> _status;
        GUIAttribute<const char*> _vesselKey;
        HamJet::Types::HJTypes::Key32 _lastVesselKey;
        HamJet::RTE::Utilities::CrockfordBase32::Buffer _vesselKeyBuffer;
    };
}
