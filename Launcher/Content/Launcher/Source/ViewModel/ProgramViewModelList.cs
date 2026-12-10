using System.Linq;
using System.Collections.ObjectModel;
using System.Threading;

using HamJet.IPC.ProgramControl;
using HamJet.Models.Simulation;
using HamJet.MVVM;

namespace Launcher.ViewModel
{
    public class ProgramViewModelList
    {
        private readonly Collection<ProgramViewModel> _programs;

        private bool _busy;
        private bool _halted;

        private readonly LauncherSettings _settings;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public ProgramViewModelList()
        {
            _settings = ProcessHelpers.LoadSettings<LauncherSettings>().Value;

            _programs = new Collection<ProgramViewModel>();

            _busy = false;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public bool ChangesToSave
        {
            get
            {
                bool changesToSave = false;

                foreach ( var program in _programs )
                {
                    if ( program.DiffersFromOriginal )
                    {
                        changesToSave = true;
                        break;
                    }
                }

                return changesToSave;
            }
        }

        public int Count => _programs.Count;

        public int RunningCount
        {
            get
            {
                int runningCount = 0;

                foreach ( ProgramViewModel program in _programs )
                {
                    if ( program.ProgramState == ProgramState.Running )
                    {
                        runningCount += 1;
                    }
                }

                return runningCount;
            }
        }

        public int NonRunningCount
        {
            get
            {
                int nonRunningCount = 0;

                foreach ( ProgramViewModel program in _programs )
                {
                    if ( program.ProgramState != ProgramState.Running )
                    {
                        nonRunningCount += 1;
                    }
                }

                return nonRunningCount;
            }
        }

        public int HiddenCount
        {
            get
            {
                int hiddenCount = 0;

                foreach ( ProgramViewModel program in _programs )
                {
                    if ( program.IsHidden )
                    {
                        hiddenCount += 1;
                    }
                }

                return hiddenCount;
            }
        }

        public int NotHiddenCount
        {
            get
            {
                int notHiddenCount = 0;

                foreach ( ProgramViewModel program in _programs )
                {
                    if ( !program.IsHidden )
                    {
                        notHiddenCount += 1;
                    }
                }

                return notHiddenCount;
            }
        }

        public int IndirectRunnerCount
        {
            get
            {
                int indirectRunnerCount = 0;

                foreach ( ProgramViewModel program in _programs )
                {
                    if ( program.RunnerIsIndirect )
                    {
                        indirectRunnerCount += 1;
                    }
                }

                return indirectRunnerCount;
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void Run()
        {
            // Someone clicked run! Un-halt
            _halted = false;

            if ( !_busy )
            {
                _busy = true;

                int startOrder = -1;

                // Halt and Run run on separate threads - they need to wait for each other to finish
                // before operating on the programs
                lock ( _programs )
                {
                    foreach ( var program in _programs.OrderBy( p => p.StartOrder ) )
                    {
                        // If we're in this loop when Halt was clicked, ensure no further apps run
                        if ( _halted )
                        {
                            break;
                        }

                        if ( startOrder == -1 )
                        {
                            startOrder = program.StartOrder;
                        }

                        if ( startOrder != program.StartOrder )
                        {
                            // Give an extra second between Bus/Emulator/NodeApp categories
                            Thread.Sleep( _settings.InterCategoryDelay );

                            startOrder = program.StartOrder;
                        }


                        if (  program.ProgramState != ProgramState.Running )
                        {
                            program.Run();

                            // Give NodeApps a little extra time to perform their startup
                            switch ( program.Type )
                            {
                                case ProgramType.NodeApp:
                                    Thread.Sleep( _settings.InterNodeAppDelay );
                                    break;
                                case ProgramType.HWEmulator:
                                    Thread.Sleep( _settings.InterHWEmulatorDelay );
                                    break;
                                case ProgramType.BusEmulator:
                                    Thread.Sleep( _settings.InterBusEmulatorDelay );
                                    break;
                                case ProgramType.DevTool:
                                    Thread.Sleep( _settings.InterDevToolDelay );
                                    break;
                            }
                        }
                    }
                }

                _busy = false;
            }
        }

        public void Halt()
        {
            _halted = true;

            // Halt and Run run on separate threads - they need to wait for each other to finish
            // before operating on the programs
            lock ( _programs )
            {
                // Now Halt has the programs - burn them all
                foreach ( var program in _programs )
                {
                    program.Halt();
                }
            }
        }

        public void Show()
        {
            if ( !_busy )
            {
                _busy = true;

                foreach ( var program in _programs )
                {
                    program.Show();
                }

                _busy = false;
            }
        }

        public void HideConsoles()
        {
            if ( !_busy )
            {
                _busy = true;

                foreach ( var program in _programs )
                {
                    if ( ( program.Type == ProgramType.BusEmulator ) ||
                         ( program.Type == ProgramType.NodeApp ) )
                    {
                        program.Hide();
                    }
                }

                _busy = false;
            }
        }

        public void Clear()
        {
            if ( !_busy )
            {
                _busy = true;

                _programs.Clear();

                _busy = false;
            }
        }

        public bool AddItem( TreeItemViewModel item )
        {
            if ( !_busy )
            {
                _busy = true;

                this.AddItem( _programs, item );

                _busy = false;

                return true;
            }
            else
            {
                return false;
            }
        }

        public bool RemoveItem( TreeItemViewModel item )
        {
            if ( !_busy )
            {
                _busy = true;

                this.RemoveItem( _programs, item );

                _busy = false;

                return true;
            }
            else
            {
                return false;
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private void AddItem( Collection<ProgramViewModel> programList, TreeItemViewModel item )
        {
            // Check that the group or child isn't already in the list
            if ( !programList.Contains( item as ProgramViewModel ) )
            {
                if ( item is ProgramViewModel )
                {
                    programList.Add( item as ProgramViewModel );
                }
                else
                {
                    // Item is a group so add children to the list
                    foreach ( var child in item.Children )
                    {
                        this.AddItem( programList, child );
                    }
                }
            }
        }

        private void RemoveItem( Collection<ProgramViewModel> programList, TreeItemViewModel item )
        {
            if ( item is ProgramViewModel program && programList.Contains( program ) )
            {
                programList.Remove( program );
            }

            foreach ( var child in item.Children )
            {
                this.RemoveItem( programList, child );
            }
        }
    }
}
