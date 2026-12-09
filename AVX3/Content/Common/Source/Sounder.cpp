/// A Sounder that can play simple sounds (sequences of beeps) with optional adjustable volume.
///
/// The Sounder is triggered by calling SetSound().
/// It allows multiple callers to influence the sounder state while taking care of any conflicts.
///

// Includes
#include "Sounder.h"
#include "OperatingConditionManager.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HJHAL/HAL.h"
#include "HJDataUtilities/DataHelpers.h"

using namespace HamJet::RTE::Patterns;

using HamJet::Drivers::HAL;
using HamJet::Types::HJTypes::PercentageShort;
using HamJet::RTE::Diagnostics::Trace;


namespace AVX3
{

    // Constant data

    /// Definition of the animation steps for each sound type.
    /// Each sound starts with Off for a length of startDelayTime to ensure that contiguous sounds are discernible.
    /// Not necessary to put an "Off" at the end of the sequence - the Animate callback automatically turns the
    /// sounder off when a sound is complete.
    const AnimationStep Sounder::_SilenceSteps[] =
    {
        { SounderStep::Off, _StartDelay},
    };
    const AnimationStep Sounder::_OneShortBeepSteps[] =
    {
        { SounderStep::Off, _StartDelay },
        { SounderStep::On, _ShortDelay },
    };
    const AnimationStep Sounder::_TwoShortBeepSteps[] =
    {
        { SounderStep::Off, _StartDelay },
        { SounderStep::On, _ShortDelay },
        { SounderStep::Off, _ShortDelay },
        { SounderStep::On, _ShortDelay },
    };
    const AnimationStep Sounder::_OneLongBeepSteps[] =
    {
        { SounderStep::Off, _StartDelay },
        { SounderStep::On, _LongDelay },
    };
    const AnimationStep Sounder::_TwoLongBeepsSteps[] =
    {
        { SounderStep::Off, _StartDelay },
        { SounderStep::On, _LongDelay },
        { SounderStep::Off, _LongDelay },
        { SounderStep::On, _LongDelay },
    };
    const AnimationStep Sounder::_ThreeVeryShortBeepSteps[] =
    {
        { SounderStep::Off, _StartDelay },
        { SounderStep::On, _VeryShortDelay },
        { SounderStep::Off, _VeryShortDelay },
        { SounderStep::On, _VeryShortDelay },
        { SounderStep::Off, _VeryShortDelay },
        { SounderStep::On, _VeryShortDelay },
    };
    /// The continuous sound will be configured as repeating, and will restart at step 1.
    /// The delay of step 1 doesn't matter as it will constantly loop.
    const AnimationStep Sounder::_CountinousSoundSteps[] =
    {
        { SounderStep::Off, _StartDelay},
        { SounderStep::On, Animator::MaxDelay },
    };

    const Sounder::Sound Sounder::_Sounds[] =
    {
        { SoundType::Silence, { _SilenceSteps, NUM_ELEMS( _SilenceSteps ), 0, false } },
        { SoundType::ThreeVeryShortBeeps, { _ThreeVeryShortBeepSteps, NUM_ELEMS( _ThreeVeryShortBeepSteps ), 0, false } },
        { SoundType::OneShortBeep, { _OneShortBeepSteps, NUM_ELEMS( _OneShortBeepSteps ), 0, false } },
        { SoundType::TwoShortBeeps, { _TwoShortBeepSteps, NUM_ELEMS( _TwoShortBeepSteps ), 0, false } },
        { SoundType::OneLongBeep, { _OneLongBeepSteps, NUM_ELEMS( _OneLongBeepSteps ), 0, false } },
        { SoundType::TwoLongBeeps, { _TwoLongBeepsSteps, NUM_ELEMS( _TwoLongBeepsSteps ), 0, false } },
        { SoundType::Continuous, { _CountinousSoundSteps, NUM_ELEMS( _CountinousSoundSteps ), 1, true } }
    };


    // Local Functions

    Sounder::Sounder( HamJet::Drivers::HWMap::OutputPin onOff, AdjustableIndicator* pvolume ) :
        // Sounder On/Off Control is immune to the global "Indication Is Enabled" flag - it is managed separately (within this class)
        _onOffControl( onOff, true ),
        _pvolumeControl( pvolume ),
        // We default to DISABLED as the consequences of mistakenly making sound when we're meant to be silent may be far, far worse than
        // mistakenly being silent when we're meant to make sound...
        _isEnabled( false ),
        _volumeRange( (pvolume == nullptr) ? PercentageShort::Values::NotFitted : PercentageShort::Maximum ),
        _animateCallback( this, &Sounder::Animate ),
        _animator( &_animateCallback )
    {
        if ( _pvolumeControl != nullptr )
        {
            _pvolumeControl->Init();
        }

        // PENDING: Without adjustments, the actual volume will always be the maximum of the volume range.
        SetVolume( PercentageShort::Maximum );
        SetState( false );
    }

    void Sounder::Start( SoundType sound )
    {
        Trace::WriteLine( "%s: %d", __FUNCTION__, sound );
        // Find the Sound
        const Sound* psoundToPlay = nullptr;
        for ( auto& item : _Sounds )
        {
            if ( sound == item.Type)
            {
                psoundToPlay = &item;
                break;
            }
        }
        // Unsupported beep type given
        _DEBUG_ASSERT_( psoundToPlay != nullptr );
        if ( psoundToPlay != nullptr )
        {
            _animator.Run( &(psoundToPlay->Sequence), true );
        }
    }

    void Sounder::Poll()
    {
        _animator.Tick();
    }

    void Sounder::Animate( Animator* panimator, uint8_t step )
    {
        // Cast the step to the enum so that we can detect any unhandled values
        // in the switch statement. Note that currently nothing in our tool
        // chain WILL detect this, but it might in the future...
        SounderStep stepEnum = static_cast<SounderStep>( step );
        if ( panimator->GetState() == Animator::State::Running )
        {
            switch ( stepEnum )
            {
                case SounderStep::Off:
                    Trace::WriteLineIf( _Trace, "%s: Sounder Off", __FUNCTION__ );
                    SetState( false );
                    break;

                case SounderStep::On:
                    Trace::WriteLineIf( _Trace, "%s: Sounder On", __FUNCTION__ );
                    SetState( true );
                    break;
                default:
                    // Step value is invalid - Turn the sounder OFF
                    Trace::WriteLineIf( _Trace, "%s: Sounder Invalid", __FUNCTION__ );
                    SetState( false );
                    _DEBUG_ASSERT_( false );
                    break;
            }
        }
        else if ( panimator->GetState() == Animator::State::Starting )
        {
            // No action required
        }
        else if ( panimator->GetState() == Animator::State::Completed )
        {
            SetState( false );
        }
        else
        {
            // Suspended or Resuming, do nothing
        }
    }

    void Sounder::SetVolume( PercentageShort percentage )
    {
        uint32_t volume = 0;
        if ( HamJet::Types::IsInRange( percentage ) )
        {
            volume = (_volumeRange *  UINT16_MAX * percentage ) / ( 100 * 100 * PercentageShort::Scale * PercentageShort::Scale );
            if ( volume > UINT16_MAX )
            {
                volume = UINT16_MAX;
            }
        }

        if ( _pvolumeControl != nullptr )
        {
            _pvolumeControl->SetState( true );
            _pvolumeControl->SetLevel( static_cast<uint16_t>( volume ), false, false );

            // Make sure the volume is set
            HamJet::Drivers::HAL::FlushAllPWMs();
        }
    }

    void Sounder::SetState( bool on )
    {
        // Never turn on the sounder if it's been disabled or we're not operational
        if ( !_isEnabled || ( OperatingConditionManager::IsOperational() == false ) )
        {
            on = false;
        }
        _onOffControl.SetState( on );
    }


    void Sounder::HandleParametersUpdated( bool isEnabled, PercentageShort volumeRange /*= PercentageShort::NotFitted*/ )
    {
        // This function may be called in an Application where the Sounder has been set to Not Fitted,
        // in which case there will be no instance http://hamctl/trac/ticket/7467
        if ( Exists() )
        {
            Instance().SetEnabled( isEnabled );
            Instance().SetVolumeRange( volumeRange );
        }
    }

}
// namespace AVX3
