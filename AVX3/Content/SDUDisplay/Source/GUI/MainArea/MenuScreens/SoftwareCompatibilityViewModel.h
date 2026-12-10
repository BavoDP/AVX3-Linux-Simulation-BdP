/// Class that models the view of Software Compatibility.
///

#pragma once

#include "GUI/ViewModel.h"
#include "GUI/GUIAttribute.h"

namespace AVX3
{

    class SoftwareCompatibilityViewModel : public ViewModel
    {
    public:
        // PENDING: If you are touching this file, might as well move this enum class to SDUDisplay/Source/GUI/Types.h
        // Note: duplicated in SDUQTGUI Types.h as "enum class SoftwareCompatibilityResult"
        enum class Result
        {
            Checking = 0,
            AutomaticUpdateRequired = 1,
            AutomaticUpdateNotAllowed = 2
        };

        SoftwareCompatibilityViewModel() :
            _result( "sw_compat", "result", static_cast<int32_t>( Result::Checking ) )
        {}

        void Refresh() override { _result.NotifyChanged(); }

        bool SetResult( Result result ) { return _result.SetValue( static_cast<int32_t>( result ) ); }

    private:
        GUIAttribute<int32_t> _result;
    };
}
