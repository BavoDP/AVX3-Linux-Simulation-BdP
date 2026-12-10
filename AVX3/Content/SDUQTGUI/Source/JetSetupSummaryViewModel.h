/// The ViewModel for the jet setup summary
///

#pragma once

#include "CollectionViewModel.h"
#include "Types.h"
#include <QString>

namespace AVX3
{
    class JetSetupSummaryViewModel : public CollectionViewModel
    {
        Q_OBJECT
        Q_PROPERTY( QList<qreal> high0 READ high0 NOTIFY high0Changed )
        Q_PROPERTY( QList<qreal> mid0 READ mid0 NOTIFY mid0Changed )
        Q_PROPERTY( QList<qreal> low0 READ low0 NOTIFY low0Changed )
        Q_PROPERTY( QList<qreal> high1 READ high1 NOTIFY high1Changed )
        Q_PROPERTY( QList<qreal> mid1 READ mid1 NOTIFY mid1Changed )
        Q_PROPERTY( QList<qreal> low1 READ low1 NOTIFY low1Changed )
        Q_PROPERTY( QList<qreal> deadbandPlus READ deadbandPlus NOTIFY deadbandPlusChanged )
        Q_PROPERTY( QList<qreal> deadbandMinus READ deadbandMinus NOTIFY deadbandMinusChanged )

    public:
        JetSetupSummaryViewModel();

        QList<qreal> high0() { return _high0; }
        QList<qreal> mid0() { return _mid0; }
        QList<qreal> low0() { return _low0; }
        QList<qreal> high1() { return _high1; }
        QList<qreal> mid1() { return _mid1; }
        QList<qreal> low1() { return _low1; }
        QList<qreal> deadbandPlus() { return _deadbandPlus; }
        QList<qreal> deadbandMinus() { return _deadbandMinus; }

    signals:

        void high0Changed();
        void mid0Changed();
        void low0Changed();
        void high1Changed();
        void mid1Changed();
        void low1Changed();
        void deadbandPlusChanged();
        void deadbandMinusChanged();

    protected:
        /// @see ViewModel::Populate
        HamJet::Protocols::GUIProtocol::IPCResult Populate( int32_t argc, char *argv[] ) override;

    private:
        QList<qreal> _high0;
        QList<qreal> _mid0;
        QList<qreal> _low0;
        QList<qreal> _high1;
        QList<qreal> _mid1;
        QList<qreal> _low1;
        QList<qreal> _deadbandPlus;
        QList<qreal> _deadbandMinus;
    };

}
