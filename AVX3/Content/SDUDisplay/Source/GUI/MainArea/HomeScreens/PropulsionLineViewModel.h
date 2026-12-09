/// Class that models a PropulsionLine for display on the GUI
///

#pragma once

// Includes
#include "GUI/ViewModel.h"
#include "GUI/Types.h"
#include "GUI/GUIAttribute.h"
#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"
#include "AVX3SystemModel/SystemConstraints.h"

// Defines

// Types

namespace AVX3 {

class PropulsionLineViewModel : public ViewModel
{
public:

    static constexpr uint32_t MaximumDisplayedPropulsionLines = 6;

    // Not the same as AVX3Types!
    // Duplicated in SDUQTGUI/Types.h
    enum class PropulsionLineMode
    {
        Unknown = 0,
        NotFitted = 1,
        Initial = 2,
        ThrottleShutdown = 3,
        Local = 4,
        Backup = 5,
        Remote = 6,
        Direct1 = 7,
        Direct2 = 8,
        Direct3 = 9,
        Count
    };

    /// Construct a PropulsionLine ViewModel, containing text for all possible Propulsion-Lines
    ///
    PropulsionLineViewModel();

    /// @see ViewModel::Refresh
    ///
    void Refresh() override;

    /// Set the state of the Mode attribute for the given Location
    ///
    bool SetMode( PropulsionLineMode value, uint32_t screenLocation );

    /// Set Engine In Local
    ///
    bool SetEngineInLocal( bool local, uint32_t screenLocation );

    /// Set Electric Machine In Local
    ///
    bool SetElectricMachineInLocal( bool local, uint32_t screenLocation );

    /// Set Hybrid Failsafe
    ///
    bool SetHybridFault( bool local, uint32_t screenLocation );
    bool HybridFaultIsSet( uint32_t screenLocation );

    /// Set FiFi Status
    ///
    bool SetFiFiStatus( SDUDisplayTypes::JETfighterStatus status, uint32_t screenLocation );

    /// Set the Jet Role for the given Location
    ///
    bool SetRole( HamJet::Types::HJTypes::JetRole value, uint32_t screenLocation );

    bool SetNextMode( PropulsionLineMode value, uint32_t screenLocation );

    /// Set Message
    ///
    bool SetMessage( const char* pmessage );

private:
    // The attributes of this ViewModel
    GUIAttributeList<uint32_t, MaximumDisplayedPropulsionLines> _plines;
    GUIAttributeList<bool, MaximumDisplayedPropulsionLines> _engineLocal;
    GUIAttributeList<bool, MaximumDisplayedPropulsionLines> _electricMachineInLocal;
    GUIAttributeList<bool, MaximumDisplayedPropulsionLines> _hybridFault;
    GUIAttributeList<uint32_t, MaximumDisplayedPropulsionLines> _fifiStatus;
    GUIAttributeList<uint32_t, MaximumDisplayedPropulsionLines> _role;
    GUIAttributeList<uint32_t, MaximumDisplayedPropulsionLines> _nextMode;
    GUIAttribute<const char*> _message;
};
}
