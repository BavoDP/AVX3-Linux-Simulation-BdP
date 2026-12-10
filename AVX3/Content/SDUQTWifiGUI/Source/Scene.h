/// The Scene, containing all properties for this GUI
///
/// @file Scene.h
///

#ifndef __SCENE_H__
#define __SCENE_H__

#include <QQmlContext>
#include <QObject>

namespace AVX3
{
    class Scene : public QObject
    {
        Q_OBJECT
        Q_PROPERTY( QString essid READ essid NOTIFY essidChanged );
        Q_PROPERTY( QString passkey READ passkey NOTIFY passkeyChanged );
        Q_PROPERTY( QString time READ time NOTIFY timeChanged );

    public:
        Scene();

        void SetContexts( QQmlContext* pcontext );

        QString essid() { return _essid; }

        QString passkey() { return _passkey; }

        QString time() { return _time; }

    signals:
        void essidChanged();

        void passkeyChanged();

        void timeChanged();

    public slots:
        void Tick();

    private:
        bool PopulateESSID();

        bool PopulatePasskey();

        bool PopulateTime();

        QString _essid;
        QString _passkey;
        QString _time;
    };
} // namespace AVX3

#endif // __SCENE_H__
