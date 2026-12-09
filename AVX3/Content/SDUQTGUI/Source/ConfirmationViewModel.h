/// A View Model for a screen that contains a "Confirmation" style interface:
/// These screens have a title, display some text, and have a single button to confirm the action and advance to the next step.
///
/// Examples of these screens are:
/// ClearElectricalSystemFaultsConfirmationScreen,
/// EnterSetupWarningScreen,
/// JetSetupScreen,
/// NTUCANTerminationWarningScreen,
/// ReplacementConfirmationProgressScreen,
/// ShoreChargingScreen,
/// SoftwareCompatibilityScreen,
/// SoftwareUpdateProgressScreen,
/// SystemRecoveryScreen,
/// UnitReplacementUnavailableScreen,
/// ... and basically any screen that uses the Button.qml Component.
///
/// However, these screens (except the ClearElectricalSystemFaultsConfirmationScreen) do not currently use this ViewModel.
/// Other screens depend on hard-coded text, or custom View Models where state is mapped to hard-coded text in the View.
///
/// This ViewModel has been added with the intention that, in future, the required customisation points
/// (e.g. text, button label, button availability) can be added here and the views refactored as necessary.
/// This would allow unifying several Views that are currently uniquely specified with hard-coded values.
///
/// This is why despite containing only a Title for now, this isn't a "TitleViewModel" - it has been named by what it's
/// intended usage is, not just what it currently provides.
///

#include "ViewModel.h"
#include <QString>

namespace AVX3
{
    class ConfirmationViewModel : public ViewModel
    {
        Q_OBJECT
        Q_PROPERTY( QString title READ title NOTIFY titleChanged )
        // PENDING: Currently there's only the ClearElectricalSystemFaultsConfirmationScreen, which still has
        // the colour, text and button label hard-coded.
    public:
        ConfirmationViewModel( const char* pname );

        QString title() { return _title; }

    signals:
        void titleChanged();

    protected:
        /// @see ViewModel::Populate
        ///
        HamJet::Protocols::GUIProtocol::IPCResult Populate( int32_t argc, char* argv[] );

    private:
        QString _title;
    };
}
