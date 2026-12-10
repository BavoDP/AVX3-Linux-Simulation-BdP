/// The ViewModel for the currently adjusting Adjustment
///
/// @file   AdjustmentViewModel.h
///

#pragma once

#include "ViewModel.h"
#include "Types.h"
#include <QString>

namespace AVX3
{
    class AdjustmentViewModel : public ViewModel
    {
        Q_OBJECT
        Q_PROPERTY( QString title READ title NOTIFY titleChanged )
        Q_PROPERTY( SDUGUITypes::AdjustmentType type READ type NOTIFY typeChanged )
        Q_PROPERTY( int value READ value NOTIFY valueChanged )
        Q_PROPERTY( QString text READ text NOTIFY textChanged )
        Q_PROPERTY( QString plusText READ plusText NOTIFY plusTextChanged )
        Q_PROPERTY( QString minusText READ minusText NOTIFY minusTextChanged )

    public:
        AdjustmentViewModel();

        QString title() { return _title; }

        SDUGUITypes::AdjustmentType type() { return _type; }

        int32_t value() { return _value; }

        QString text() { return _text; }

        QString plusText() { return _plusText; }

        QString minusText() { return _minusText; }

    signals:
        void titleChanged();

        void typeChanged();

        void valueChanged();

        void textChanged();

        void plusTextChanged();

        void minusTextChanged();

    protected:
        /// @see ViewModel::Populate
        HamJet::Protocols::GUIProtocol::IPCResult Populate( int32_t argc, char *argv[] ) override;

    private:
        QString _title;
        SDUGUITypes::AdjustmentType _type;
        int32_t _value;
        QString _text;
        QString _plusText;
        QString _minusText;
    };

}
