
#pragma once

#include "TextListViewModel.h"
#include "Types.h"
#include <QString>

namespace AVX3
{

class SelectionListViewModel : public TextListViewModel
{
    Q_OBJECT
    Q_PROPERTY( QString statusText READ statusText NOTIFY statusTextChanged )
    Q_PROPERTY( bool pulseStatus READ pulseStatus NOTIFY pulseStatusChanged )
    Q_PROPERTY( bool showStatus READ showStatus NOTIFY showStatusChanged )
    Q_PROPERTY( QList<bool> textEnabled READ textEnabled NOTIFY textEnabledChanged )

public:
    SelectionListViewModel();
    QString statusText() { return _statusText; }
    bool pulseStatus() { return _pulseStatus; }
    bool showStatus() { return _showStatus; }
    QList<bool> textEnabled() { return _textEnabled; }

signals:
    void statusTextChanged();
    void pulseStatusChanged();
    void showStatusChanged();
    void textEnabledChanged();

protected:
    /// @see ViewModel::Populate
    HamJet::Protocols::GUIProtocol::IPCResult Populate( int32_t argc, char *argv[] ) override;

private:
    QString _statusText;
    bool _pulseStatus;
    bool _showStatus;
    QList<bool> _textEnabled;
};

}
