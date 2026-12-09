using System;
using System.Collections.Generic;
using System.Collections.ObjectModel;
using System.Runtime.InteropServices;
using System.Windows.Threading;

using HamJet.Data.Utilities;


namespace HamJet.MVVM.ViewModel
{
    public class ChannelNameSelectedArgs : EventArgs
    {
        public ChannelNameSelectedArgs( string channelName, bool isUDPChannel )
        {
            this.ChannelName = channelName;
            this.IsUdpChannel = isUDPChannel;
        }

        public string ChannelName { get; private set; }

        // false for Pipe name, true for UDP channel
        public bool IsUdpChannel { get; private set; }
    }

    //TODO: Rename to ChannelNameSelectorViewModel, and rename file too
    public class PipeNameSelectorViewModel : BaseViewModel
    {
        private const string _MatchHJPipe = "HJ.CAN";
        private const string _PipeSuffix = " (pipe)";
        private const string _ChannelEmpty = "";
        private bool _includePipes;

        private string _selectedChannelName;

        private DispatcherTimer _selectionTimer;
        private string _preferredChannelName;

        ///////////////////////////////////////////////////////////////////////
        // Events
        ///////////////////////////////////////////////////////////////////////
        /// <summary>
        /// Raised when a channel name is selected from a list of channel names.
        /// Handler must be provided at construction time as it may get called immediately by connecting to a preferred channel.
        /// If not required then it may be set to `null`, but the event will never ever be raised in that case.
        /// At the time of writing EVERY use of `PipeNameSelectorViewModel` outside of Unit Tests added a handler, so this
        /// should be an uncontroversial limitation.
        /// </summary>
        private event EventHandler<ChannelNameSelectedArgs> _channelSelectedHandler;


        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////

        /// The "Channel Selected" Event Handler must be provided at construction time as it may get called immediately by
        /// connecting to a preferred channel.
        /// If not required then it may be set to `null`, but the event will never ever be raised in that case.
        ///
        /// The `preferredChannelName` parameter is a hint used to select a channel name from the list of available channels.
        /// If the channel does not exist, the selection will remain at None.
        /// Once the user manually selects a different channel, the preferred channel will be ignored, even if it becomes
        /// available later.
        /// The `preferredChannelName` will first be compared as-is to match UDP channels and when using the name of the pipe
        /// as it appears in the list of channels (i.e. _without_ a "HJ.CAN" prefix and _with_ a " (pipe)" suffix).
        /// If that fails - if we are using pipes AND if the `preferredChannelName` does NOT already have a " (pipe)" suffix,
        /// then any "HJ.CAN" prefix will be removed and the " (pipe)" suffix will be added and compared again.
        /// If THAT doesn't match we will have one last go by removing any "CAN" prefix, adding " (pipe)" and comparing for a final time.
        /// To summarize:
        ///     - UDP preferred names are matched verbatim, and if they match, they are selected.
        ///     - "NAME (pipe)" preferred names are matched verbatim, and if they match, they are selected.
        ///     - "NAME" will be matched to UDP "NAME"
        ///         *OR* Pipe "NAME (pipe)" [\\.\pipe\HJ.CANNAME] (in that order)
        ///     - "CANNAME" will be matched to UDP "CANNAME"
        ///         *OR* Pipe "NAME (pipe)" [\\.\pipe\HJ.CANNAME] (in that order)
        ///     - "HJ.CANNAME" will be matched to UDP "HJ.CANNAME"
        ///         *OR* Pipe "NAME (pipe)" [\\.\pipe\HJ.CANNAME] (in that order)
        /// In this way we can match to anything the user might pass in - including a command-line argument like "RINGA", "CANRINGA", or
        /// "HJ.CANRINGA" *OR* a saved channel name like "RINGA (pipe)"; while correctly preferring UDP names first.
        ///
        public PipeNameSelectorViewModel( EventHandler<ChannelNameSelectedArgs> channelSelectedHandler,
                                          string label = "", bool includePipes = true, string preferredChannelName = null )
        {
            _includePipes = includePipes;
            _selectionTimer = new DispatcherTimer();
            _selectionTimer.Tick += ( sender, args ) => this.TrySelectPreferredChannel();
            _channelSelectedHandler += channelSelectedHandler;

            this.Label = label;
            this.SelectedChannelName = string.Empty;
            this.ChannelNames = new ObservableCollection<string>
            {
                // Add 'None'
                _ChannelEmpty
            };

            _preferredChannelName = preferredChannelName;
            if ( !String.IsNullOrEmpty( _preferredChannelName ) )
            {
                // Try this once on startup, and if it fails we will poll until we get a selection...
                this.TrySelectPreferredChannel();
            }
            else
            {
                // Do the first update here - subsequent ones are expected to be triggered by opening the drop-down...
                this.UpdateChannelNames();
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public string Label { get; private set; }

        public ObservableCollection<string> ChannelNames { get; private set; }

        public string SelectedChannelName
        {
            get => _selectedChannelName;
            set
            {
                if ( _selectedChannelName != value )
                {
                    _selectedChannelName = value;

                    base.SignalPropertyChanged( nameof( this.SelectedChannelName ) );

                    string selectedChannelName = null;
                    bool isUDPChannelName = false;
                    if ( string.IsNullOrEmpty( _selectedChannelName ) )
                    {
                        selectedChannelName = null;
                    }
                    else if ( _selectedChannelName.EndsWith( _PipeSuffix ) )
                    {
                        // It's a Pipe
                        selectedChannelName = _selectedChannelName.Substring( 0, _selectedChannelName.Length - _PipeSuffix.Length );
                        isUDPChannelName = false;
                    }
                    else
                    {
                        // It's a UDP channel
                        selectedChannelName = _selectedChannelName;
                        isUDPChannelName = true;
                    }

                    // Handler shouldn't be `null` now - unless `null` was passed into the constructor...
                    _channelSelectedHandler?.Invoke( this, new ChannelNameSelectedArgs( selectedChannelName, isUDPChannelName ) );
                }
            }
        }


        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        public void UpdateChannelNames()
        {
            List<string> currentChannelNames = new List<string>();

            // Add UDP channel names
            int count = 0;
            try
            {
                count = DllGetChannelCount();
            }
            catch ( Exception )
            {
                // The Directory DLL is unavailable - there'll be no UDP for you!
            }

            for ( ushort i = 0; i < count; ++i )
            {
                System.Text.StringBuilder channelName = new System.Text.StringBuilder( 40 );
                DllGetChannelName( i, channelName, channelName.Capacity );

                currentChannelNames.Add( channelName.ToString() );
            }

            if ( _includePipes )
            {
                // Add Pipe names
                string[] listOfPipeNames = System.IO.Directory.GetFiles( @"\\.\pipe\" );

                foreach ( string pipeName in listOfPipeNames )
                {
                    if ( pipeName.Contains( _MatchHJPipe ) )
                    {
                        currentChannelNames.Add( pipeName.Remove( 0, pipeName.IndexOf( _MatchHJPipe ) + _MatchHJPipe.Length ) + _PipeSuffix );
                    }
                }
            }

            // Remove channels that no longer exist
            List<string> toRemove = new List<string>();
            foreach ( string channelName in this.ChannelNames )
            {
                if ( channelName != _ChannelEmpty && !currentChannelNames.Contains( channelName ) )
                {
                    toRemove.Add( channelName );
                }
            }
            toRemove.ForEach( channel => this.ChannelNames.Remove( channel ) );

            // Add any new channels
            foreach ( string channelName in currentChannelNames )
            {
                if ( !this.ChannelNames.Contains( channelName ) )
                {
                    this.ChannelNames.Add( channelName );
                }
            }
        }


        ///////////////////////////////////////////////////////////////////////
        // Private Methods
        ///////////////////////////////////////////////////////////////////////

        private void TrySelectPreferredChannel()
        {
            _selectionTimer.Stop();
            if ( String.IsNullOrEmpty( this.SelectedChannelName ) )
            {
                this.UpdateChannelNames();
                if ( this.ChannelNames.Contains( _preferredChannelName ) )
                {
                    // Matched!!!
                    this.SelectedChannelName = _preferredChannelName;
                }
                else if ( _includePipes && !_preferredChannelName.EndsWith( _PipeSuffix ) )
                {
                    // Using Pipes. This gets a bit more complicated...
                    // When adding pipes to ChannelNames we manipulate them by removing 'HJ.CAN' and adding a " (pipe)" suffix.
                    // We need to do the same here, otherwise if the user passes a command-line argument like 'HJ.CANRINGA' it won't match
                    // We also check again after removing any leading "CAN" prefix, because some users might pass that in as well.
                    // In this way "RINGA, "CANRINGA", "HJ.CANRINGA" will all match the same "RINGA (pipe)" pipe.
                    // "RINGA (pipe)" would have been matched above - and if the " (pipe)" suffix is in the preferred name it must match
                    // EXACTLY with no manipulation. This is 'cos these are usually saved channel names from last time...
                    //
                    string match = _preferredChannelName.RemoveFromStart( _MatchHJPipe )
                                                        + _PipeSuffix ;
                    if ( this.ChannelNames.Contains( match ) )
                    {
                        // Matched!!!
                        this.SelectedChannelName = match;
                    }
                    else
                    {
                        // Have one last go in case the user passed in a "CAN" prefix instead of "HJ.CAN"...
                        match = _preferredChannelName.RemoveFromStart( "CAN" )
                                                     + _PipeSuffix;
                        if ( this.ChannelNames.Contains( match ) )
                        {
                            // Matched!!!
                            this.SelectedChannelName = match;
                        }
                    }
                }
                else
                {
                    // Do nothing - only using UDP and they are matched verbatim...
                }
                // Did we match? If not, we will try again in a second (if the User doesn't select a channel)...
                if ( String.IsNullOrEmpty( this.SelectedChannelName ) )
                {
                    _selectionTimer.Interval = new TimeSpan( 0, 0, 1 );
                    _selectionTimer.Start();
                }
            }
        }


        ///////////////////////////////////////////////////////////////////////
        // Marshalled calls to the IPC Directory DLL
        ///////////////////////////////////////////////////////////////////////

        [DllImport( @"HamJet.IPC.Directory.v1.dll",
                    CallingConvention = CallingConvention.Cdecl,
                    EntryPoint = "GetChannelCount" )]
        private static extern ushort DllGetChannelCount();


        [DllImport( @"HamJet.IPC.Directory.v1.dll",
                    CallingConvention = CallingConvention.Cdecl,
                    CharSet = CharSet.Ansi, EntryPoint = "GetChannelName" )]
        private static extern void DllGetChannelName( [MarshalAs( UnmanagedType.U2 )] ushort channelIndex,
                                                      [MarshalAs( UnmanagedType.LPStr )] System.Text.StringBuilder channelName,
                                                      [MarshalAs( UnmanagedType.I4 )] int channelNameCapacity );
    }
}
