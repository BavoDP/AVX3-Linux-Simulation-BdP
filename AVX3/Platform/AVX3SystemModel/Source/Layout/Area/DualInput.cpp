/// A Dual-Input in the System Model - Part of a Standard Control Set.
/// Owns Sources for inputs for two Input Targets (e.g. Port and Starboard); and is bound to a DLU.
///

// Includes
#include "AVX3SystemModel/Layout/Area/DualInput.h"
#include "AVX3SystemModel/Layout/Area/StandardControlSet.h"

#include "HamRTime/Diagnostics/Trace.h"

using namespace HamJet::RTE::Patterns;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types;


// Functions
namespace HamJet {
namespace Models {
namespace SystemModels {
namespace AVX3
{
    DualInput::DualInput( StandardControlSet& parent, UnitConfiguration config ) :
        _configuration( config ),
        // Start at Default Timeout
        _input{ InputSource{ config },
                InputSource{ config } },
        // There's always at least one parent
        _parentCount( 1 )
    {
        _parents[0] = &parent;
    }

    void DualInput::AddSecondaryParent( StandardControlSet& parent )
    {
        // Must not allow too many Parents
        // NOTE that we can't check the Parent Operating Position here as the new Standard Control Set is not linked to its parent yet...
        if ( _parentCount < SystemConstraints::MaximumSharedDualInputParents )
        {
            _parents[_parentCount] = &parent;
            _parentCount++;
        }
    }

    // DO NOT USE - just here to satisfy the interface.
    // Use Tick( SourceEvents eventFlags ) instead...
    void DualInput::Tick()
    {
        _TRACE_ASSERT_( false );
    }

    void DualInput::Tick( SourceEvents& eventFlags )
    {
        // Tick DualInput sources
        for ( uint_fast8_t i = 0; i < MaxInputs; i++ )
        {
            _input[i].Source.Tick( eventFlags );
        }
    }

    bool DualInput::Host( IVisitor<IModelItem&>& visitor )
    {
        // Visit DualInput sources
        bool keepHosting = true;

        for ( uint_fast8_t i = 0; (i < MaxInputs) && keepHosting; i++ )
        {
            keepHosting = visitor.Visit( _input[i].Source );
        }

        return keepHosting;
    }


    void DualInput::SetSourceExpiryTimes( uint16_t timeout, uint16_t overtime )
    {
        for ( uint_fast8_t i = 0; i < MaxInputs; i++ )
        {
            _input[i].Source.SetTimeout( timeout );
            _input[i].Source.SetOvertime( overtime );
        }
    }

    InputTargetedSignalBipolarSource* DualInput::Input( uint32_t instance )
    {
        return ( instance < MaxInputs ) ? &_input[instance].Source : nullptr;
    }

    HamJet::Types::HJTypes::ControlSurface DualInput::InputSurface( uint32_t instance ) const
    {
        return ( instance < MaxInputs ) ? ( _input[instance].Controlsurface ) : HamJet::Types::HJTypes::ControlSurface::Steering;
    }

    void DualInput::AssignInput( uint32_t instance,
                                 HamJet::Types::HJTypes::InputTarget target,
                                 HamJet::Types::HJTypes::ControlSurface surface )
    {
        if ( instance < MaxInputs )
        {
            _input[instance].Source.SetTarget( target );
            _input[instance].Controlsurface = surface;
        }
    }

    const StandardControlSet* DualInput::Parent( uint32_t index ) const
    {
        if ( index < _parentCount )
        {
            return _parents[index];
        }
        return nullptr;
    }

    const StandardControlSet& DualInput::PrimaryParent() const
    {
        return *_parents[0];
    }

    bool DualInput::AnyParentIsInControl() const
    {
        for ( uint_fast8_t i = 0; i < _parentCount; i++ )
        {
            if ( _parents[i]->IsInControl() )
            {
                return true;
            }
        }
        return false;
    }

    StandardControlSet* DualInput::InControlParent()
    {
        StandardControlSet* pinControlParent = nullptr;

        for ( uint_fast8_t i = 0; i < _parentCount; i++ )
        {
            if ( _parents[i]->IsInControl() )
            {
                if ( pinControlParent == nullptr )
                {
                    pinControlParent = _parents[i];
                }
                else
                {
                    // Should never get here, multiple parents in control.
                    return nullptr;
                }
            }
        }
        return nullptr;
    }

    void DualInput::UpdateControlInputSources( const ControlInput& message, uint8_t sourceNetwork, SourceEvents& eventFlags )
    {
        static_assert(DualInput::MaxInputs >= 2, "ERROR: Not enough inputs in DualInput");

        for ( uint_fast8_t i = 0; i < MaxInputs; i++ )
        {
            _input[i].Source.Update( message.Position[i], sourceNetwork, eventFlags );
        }
    }


    DiagnosticCode DualInput::InputSource::GetDiagnosticCode( UnitConfiguration config ) const
    {
        switch ( config )
        {
        case UnitConfiguration::Reverse:
            return DiagnosticCode::ReverseInput;
        case UnitConfiguration::Throttle:
            return DiagnosticCode::ThrottleInput;
        case UnitConfiguration::Combined:
            return DiagnosticCode::CombinedInput;
        case UnitConfiguration::Mixed:
            return DiagnosticCode::MixedInput;
        default:
            return DiagnosticCode::Invalid;
        }
    }

}
}
}
}
// namespace HamJet::Models::SystemModels::AVX3
