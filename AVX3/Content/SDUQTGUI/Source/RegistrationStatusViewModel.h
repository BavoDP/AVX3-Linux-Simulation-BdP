/// The ViewModel for the Registration Status Screen
///

#pragma once

#include "ViewModel.h"
#include "Types.h"
#include "TableViewModel.h"
#include <QString>

namespace AVX3
{
    class RegistrationStatusViewModel : public ViewModel
    {
        Q_OBJECT
        Q_PROPERTY( SDUGUITypes::RegistrationStatus status READ status NOTIFY statusChanged )
        Q_PROPERTY( QObject* table READ table CONSTANT )
        Q_PROPERTY( QString vesselKey READ vesselKey NOTIFY vesselKeyChanged )

    public:
        RegistrationStatusViewModel();

        QObject* table() { return &_table; }
        SDUGUITypes::RegistrationStatus status() { return _status; }
        QString vesselKey() { return _processedVesselKey; }

    signals:
        void statusChanged();
        void vesselKeyChanged();

    protected:
        /// @see ViewModel::Populate
        HamJet::Protocols::GUIProtocol::IPCResult Populate( int32_t argc, char *argv[] ) override;

    private:
        void UpdateProcessedVesselKey();

        SDUGUITypes::RegistrationStatus _status;
        TableViewModel _table;
        QString _key;
        QString _processedVesselKey;
    };
}
