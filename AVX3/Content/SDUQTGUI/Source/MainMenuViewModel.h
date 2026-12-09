/// The ViewModel for the Main Menu Screen
///

#pragma once

#include "ViewModel.h"
#include "SubmenuViewModel.h"

namespace AVX3
{
    class MainMenuViewModel : public ViewModel
    {
        Q_OBJECT
        Q_PROPERTY( int currentIndex READ currentIndex NOTIFY currentIndexChanged )
        Q_PROPERTY( bool enableAdjustments READ enableAdjustments NOTIFY enableAdjustmentsChanged )
        Q_PROPERTY( QList<QObject*> submenu READ submenu NOTIFY submenuChanged )

    public:
        MainMenuViewModel();

        int currentIndex() { return _currentIndex; }

        bool enableAdjustments() { return ( _enableAdjustments != 0 ); }

        QList<QObject*> submenu() { return _submenuList; }

        /// Add a submenu to this ViewModel
        ///
        bool AddSubmenu( SubmenuViewModel& submenu );

    signals:
        void currentIndexChanged();

        void enableAdjustmentsChanged();

        void submenuChanged();

    protected:
        /// @see ViewModel::Populate
        ///
        HamJet::Protocols::GUIProtocol::IPCResult Populate( int32_t argc, char *argv[] ) override;

    private:
        QList<QObject*> _submenuList;
        int32_t _currentIndex;
        int32_t _enableAdjustments;
    };

}

