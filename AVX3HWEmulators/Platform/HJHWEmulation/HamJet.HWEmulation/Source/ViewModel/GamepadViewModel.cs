using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading;
using System.Threading.Tasks;
using System.Windows.Threading;
using HamJet.MVVM.ViewModel;
using HamJet.MVVM.ViewResources;
using XInputDotNetPure;

namespace HamJet.HWEmulation.ViewModel
{
    public class GamepadViewModel : BaseViewModel
    {
        private uint _FSD = 100;
        private bool _active;
        private Task _pollTask;
        private const int _pollTaskDelay = 10;

        // These are the Axes which this Gamepad will update on Poll.
        private BaseAxisViewModel _lsX;
        private BaseAxisViewModel _lsY;
        private BaseAxisViewModel _rsX;
        private BaseAxisViewModel _rsY;

        private BaseButtonViewModel _btnA;
        private BaseButtonViewModel _btnB;
        private BaseButtonViewModel _btnX;
        private BaseButtonViewModel _btnY;

        private BaseButtonViewModel _btnLB;
        private BaseButtonViewModel _btnRB;

        // Triggers can be treated as Axes, and/or buttons with a threshold
        // Caution: If both are bound at the same time, both will be used
        private BaseAxisViewModel _ltAxis;
        private BaseAxisViewModel _rtAxis;
        private BaseButtonViewModel _btnLT;
        private double _btnLTThreshold;
        private BaseButtonViewModel _btnRT;
        private double _btnRTThreshold;

         ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public GamepadViewModel(string name) :
            base(name)
        {
            _lsX = null;
            _lsY = null;
            _rsX = null;
            _rsY = null;
            _btnA = null;
            _btnB = null;
            _btnX = null;
            _btnY = null;
            _btnLB = null;
            _btnRB = null;
            _ltAxis = null;
            _rtAxis = null;
            _btnLT = null;
            _btnRT = null;

            _active = false;
        }

        public bool Active
        {
            get { return _active; }
            set
            {
                _active = value;
                // Set up a Polling Task that only runs when _active is true.
                if (!_active)
                {
                    if (_pollTask != null)
                    {
                        // The Poll Task will return once it sees that this ViewModel is no longer Active
                        // Wait for 2x the delay time to be safe
                        _pollTask.Wait(_pollTaskDelay * 2);
                        if (_pollTask.IsCompleted)
                        {
                            _pollTask = null;
                        }
                    }
                }
                else
                {
                    // Start the polling task if it's not already running
                    if (_pollTask == null)
                    {
                        _pollTask = new Task(() =>
                        {
                            while (_active)
                            {
                                Poll();
                                Thread.Sleep(_pollTaskDelay);
                            }
                        });
                        _pollTask.Start();
                    }
                }

            }
        }

        public void BindLSx(BaseAxisViewModel leftStickX)
        {
            _lsX = leftStickX;
        }

        public void BindLSy(BaseAxisViewModel leftStickY)
        {
            _lsY = leftStickY;
        }

        public void BindRSx(BaseAxisViewModel rightStickX)
        {
            _rsX = rightStickX;
        }

        public void BindRSy(BaseAxisViewModel rightStickY)
        {
            _rsY = rightStickY;
        }

        public void BindBtnA(BaseButtonViewModel buttonA)
        {
            _btnA = buttonA;
        }

        public void BindBtnB(BaseButtonViewModel buttonB)
        {
            _btnB = buttonB;
        }

        public void BindBtnX(BaseButtonViewModel buttonX)
        {
            _btnX = buttonX;
        }

        public void BindBtnY(BaseButtonViewModel buttonY)
        {
            _btnY = buttonY;
        }

        public void BindBtnLB(BaseButtonViewModel buttonLB)
        {
            _btnLB = buttonLB;
        }

        public void BindBtnRB(BaseButtonViewModel buttonRB)
        {
            _btnRB = buttonRB;
        }

        public void BindLT(BaseAxisViewModel leftTrigger)
        {
            _ltAxis = leftTrigger;
        }

        public void BindRT(BaseAxisViewModel rightTrigger)
        {
            _rtAxis = rightTrigger;
        }

        public void BindBtnLT(BaseButtonViewModel buttonLT, double threshold)
        {
            _btnLT = buttonLT;
            _btnLTThreshold = threshold;
        }

        public void BindBtnRT(BaseButtonViewModel buttonRT, double threshold)
        {
            _btnRT = buttonRT;
            _btnRTThreshold = threshold;
        }

        private void Poll()
        {
            // Note that when the gamepad is unplugged this function returns a default state
            GamePadState state = GamePad.GetState(PlayerIndex.One);
            // Thumbsticks
            if (_lsX != null)
            {
                double lsXValue = _FSD * state.ThumbSticks.Left.X;
                _lsX.Input = lsXValue;
            }
            if (_lsY != null)
            {
                double lsYValue = _FSD * state.ThumbSticks.Left.Y;
                _lsY.Input = lsYValue;
            }
            if (_rsX != null)
            {
                double rsXValue = _FSD * state.ThumbSticks.Right.X;
                _rsX.Input = rsXValue;
            }
            if (_rsY != null)
            {
                double rsYValue = _FSD * state.ThumbSticks.Right.Y;
                _rsY.Input = rsYValue;
            }
            // Face Buttons
            if (_btnA != null)
            {
                if ( state.Buttons.A == ButtonState.Pressed )
                {
                    _btnA.PressCommand.Command.Execute(null);
                }
            }
            if (_btnB != null)
            {
                if (state.Buttons.B == ButtonState.Pressed)
                {
                    _btnB.PressCommand.Command.Execute(null);
                }
            }
            if (_btnX != null)
            {
                if (state.Buttons.X == ButtonState.Pressed)
                {
                    _btnX.PressCommand.Command.Execute(null);
                }
            }
            if (_btnY != null)
            {
                if (state.Buttons.Y == ButtonState.Pressed)
                {
                    _btnY.PressCommand.Command.Execute(null);
                }
            }
            // Trigger Axes
            if (_ltAxis != null)
            {
                double ltValue = _FSD * state.Triggers.Left;
                _ltAxis.Input = ltValue;
            }
            if (_rtAxis != null)
            {
                double rtValue = _FSD * state.Triggers.Right;
                _rtAxis.Input = rtValue;
            }
            // Trigger Buttons
            if (_btnLB != null)
            {
                if (state.Buttons.LeftShoulder == ButtonState.Pressed)
                {
                    _btnLB.PressCommand.Command.Execute(null);
                }
            }
            if (_btnRB != null)
            {
                if (state.Buttons.RightShoulder == ButtonState.Pressed)
                {
                    _btnRB.PressCommand.Command.Execute(null);
                }
            }
            if (_btnLT != null)
            {
                if (state.Triggers.Left > _btnLTThreshold )
                {
                    _btnLT.PressCommand.Command.Execute(null);
                }
            }
            if (_btnRT != null)
            {
                if (state.Triggers.Right > _btnRTThreshold)
                {
                    _btnRT.PressCommand.Command.Execute(null);
                }
            }
        }
    }
}
