using System;
using System.IO;

using HamJet.IPC.ProgramControl;
using HamJet.MVVM.ViewModel;

namespace HamJet.HWEmulation.ViewModel
{
    public abstract class CenterableHWEmulatorViewModel : HWEmulatorViewModel
    {
        // Note: Only used by Emulators with multiple Axes to keep all the AutoCentre properties aligned.
        // Single Axis Emulators just use the Axis AutoCentre.
        protected bool _autoCentre = false;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////

        public CenterableHWEmulatorViewModel()
        {
            this.CentreCommand = new CommandViewModel( "Zero", new RelayCommand( action => this.DoCentre() ) );
        }

        ///////////////////////////////////////////////////////////////////////
        // Commands and Handlers
        ///////////////////////////////////////////////////////////////////////

        public CommandViewModel CentreCommand { get; }

        public abstract void DoCentre();


        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        public abstract bool AutoCentre { get; set; }
    }


    public abstract class HWEmulatorViewModel : BaseViewModel
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public HWEmulatorViewModel()
        {
            _ = WindowsProcessHelpers.DisablePowerThrottling();

            this.Exception = new ExceptionViewModel();
        }

        ///////////////////////////////////////////////////////////////////////
        // Commands and Handlers
        ///////////////////////////////////////////////////////////////////////

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public ExceptionViewModel Exception { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        protected string GetHALFilePath( string processorName, string version = "h100" )
        {
            // Provide this as a backwards compatible interface for existing AVX3HWEmulators:
            return this.GetHALFilePathFrom( "./HJHardwareDefinitions", processorName, version );
        }

        protected string GetHALFilePathFrom( string directory, string processorName, string version = "h100" )
        {
            string HALFilePath = String.Empty;

            string[] files = Directory.GetFiles( directory, String.Format( "{0}*{1}*.xml", processorName, version ) );

            if ( files.Length > 0 )
            {
                HALFilePath = files[0];
            }
            else
            {
                throw new Exception( String.Format( "Unable to find HAL definition file for {0} [{1}]", processorName, version ) );
            }

            return HALFilePath;
        }

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
    }
}
