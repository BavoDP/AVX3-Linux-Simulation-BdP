/// The ViewModel for the Wifi Settimgs Screen
/// Also handles messages for the Wifi Indicator on the Main Area
///
/// @file WifiSettingsViewModel.h
///

#ifndef __WIFI_SETTINGS_VIEWMODEL_H__
#define __WIFI_SETTINGS_VIEWMODEL_H__

#include "Types.h"
#include "ViewModel.h"
#include "SettingViewModel.h"

namespace AVX3
{
    class WifiSettingsViewModel : public ViewModel
    {
        Q_OBJECT
        Q_PROPERTY( QObject* wifiEnableSetting READ wifiEnableSetting CONSTANT )
        Q_PROPERTY( QString essid READ essid NOTIFY essidChanged )
        Q_PROPERTY( QString passkey READ passkey NOTIFY passkeyChanged )
        Q_PROPERTY( SDUGUITypes::WifiState wifiState READ wifiState NOTIFY wifiStateChanged )

    public:
        WifiSettingsViewModel();

        QObject* wifiEnableSetting() { return &_enableSetting; }

        QString essid() { return _essid; }

        QString passkey() { return _passkey; }

        SDUGUITypes::WifiState wifiState() { return _wifiState; }

    signals:
        void essidChanged();

        void passkeyChanged();

        void wifiStateChanged();

    protected:
        /// @see ViewModel::Populate
        ///
        HamJet::Protocols::GUIProtocol::IPCResult Populate( int32_t argc, char *argv[] ) override;

    private:
        SettingViewModel _enableSetting;

        SDUGUITypes::WifiState _wifiState;
        QString _essid;
        QString _passkey;
    };
} // namespace AVX3

#endif // __WIFI_SETTINGS_VIEWMODEL_H__

