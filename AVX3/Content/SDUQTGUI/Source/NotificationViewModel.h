/// The ViewModel for Notifications
///
/// There are different kinds of notifications:
/// Alert Notifications, drawn in a box with a Warning/Alarm banner
/// Informational (confirmation and guidance) which have no banner.
///
/// For simplicity they all support the same basic layouts and attributes.
/// and unused attributes will just be ignored.
///
/// @file NotificationViewModel.h
///

#pragma once

#include "ViewModel.h"
#include "Types.h"
#include <QObject>
#include <QUrl>

namespace AVX3
{
    class NotificationViewModel : public ViewModel
    {
        Q_OBJECT
        Q_PROPERTY( bool isAlert READ isAlert CONSTANT )
        Q_PROPERTY( bool show READ show NOTIFY showChanged )
        Q_PROPERTY( int alarmCount READ alarmCount NOTIFY alarmCountChanged )
        Q_PROPERTY( SDUGUITypes::NotificationLevel level READ level NOTIFY levelChanged )
        Q_PROPERTY( SDUGUITypes::NotificationLayout layout READ layout NOTIFY layoutChanged )
        Q_PROPERTY( QString icon0Text READ icon0Text NOTIFY icon0TextChanged )
        Q_PROPERTY( QString icon1Text READ icon1Text NOTIFY icon1TextChanged )
        Q_PROPERTY( QString titleText0 READ titleText0 NOTIFY titleText0Changed )
        Q_PROPERTY( QString titleText1 READ titleText1 NOTIFY titleText1Changed )
        Q_PROPERTY( QUrl icon0 READ icon0 NOTIFY icon0Changed )
        Q_PROPERTY( QUrl icon1 READ icon1 NOTIFY icon1Changed )
        Q_PROPERTY( bool useFixedIconSize0 READ useFixedIconSize0 NOTIFY useFixedIconSize0Changed )
        Q_PROPERTY( bool useFixedIconSize1 READ useFixedIconSize1 NOTIFY useFixedIconSize1Changed )

    public:
        NotificationViewModel( const char* pname, bool isAlert );

        bool isAlert() { return _IsAlert; }

        bool show() { return _show; }

        int alarmCount() { return _alarmCount; }

        SDUGUITypes::NotificationLevel level() { return _level; }

        SDUGUITypes::NotificationLayout layout() { return _layout; }

        QString icon0Text() { return _icon0Text; }

        QString icon1Text() { return _icon1Text; }

        QString titleText0() { return _titleText0; }

        QString titleText1() { return _titleText1; }

        QUrl icon0() { return GetIcon( _icon0 ); }

        QUrl icon1() { return GetIcon( _icon1 ); }

        bool useFixedIconSize0() { return UseFixedIconSize( _icon0 ); }

        bool useFixedIconSize1() { return UseFixedIconSize( _icon1 ); }

    signals:
        void showChanged();

        void alarmCountChanged();

        void levelChanged();

        void layoutChanged();

        void icon0TextChanged();

        void icon1TextChanged();

        void titleText0Changed();

        void titleText1Changed();

        void icon0Changed();

        void icon1Changed();

        void useFixedIconSize0Changed();

        void useFixedIconSize1Changed();

    protected:
        /// @see ViewModel::Populate
        ///
        HamJet::Protocols::GUIProtocol::IPCResult Populate( int32_t argc, char* argv[] ) override;

    private:
        const bool _IsAlert;

        int32_t  _show;
        int32_t _alarmCount;
        SDUGUITypes::NotificationLevel _level;
        SDUGUITypes::NotificationLayout _layout;
        QString _icon0Text;
        QString _icon1Text;
        QString _titleText0;
        QString _titleText1;
        SDUGUITypes::NotificationIcon _icon0;
        SDUGUITypes::NotificationIcon _icon1;

        QUrl GetIcon( SDUGUITypes::NotificationIcon icon );
        bool UseFixedIconSize( SDUGUITypes::NotificationIcon icon );
    };
} // namespace AVX3
