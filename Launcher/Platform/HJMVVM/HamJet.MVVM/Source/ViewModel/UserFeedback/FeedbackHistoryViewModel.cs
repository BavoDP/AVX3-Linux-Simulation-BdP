using System;

namespace HamJet.MVVM.ViewModel
{
    public class FeedbackHistoryViewModel : BaseViewModel
    {
        private string[] _testEntries;
        private FeedbackSetViewModel[] _entries;
        private uint _historyCapacity;
        private uint _historyEntryCount;
        private int _insertIndex;
        private int _retrieveIndex;

        private bool _isOpen;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public FeedbackHistoryViewModel( uint historyCapacity = 10 )
        {
            _historyCapacity = historyCapacity;

            _testEntries = new string[_historyCapacity];
            _entries = new FeedbackSetViewModel[_historyCapacity];
            _historyEntryCount = 0;
            _insertIndex = 0;
            _retrieveIndex = -1;

            _isOpen = false;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public bool IsOpen
        {
            get { return _isOpen; }
        }

        public FeedbackSetViewModel CurrentFeedbackSet
        {
            get 
            {
                if ( _retrieveIndex == -1 )
                {
                    return null;
                }
                else
                {
                    return ( _entries[_retrieveIndex] as FeedbackSetViewModel );
                }
            }
        }

        public string Current
        {
            get
            {
                if ( _retrieveIndex == -1 )
                {
                    return null;
                }
                else
                {
                    return _testEntries[_retrieveIndex];
                }
            }
        }

        public bool BackIsAvailable
        {
            get
            {
                if ( _historyEntryCount > 1 )
                {
                    if ( ( _insertIndex == _historyCapacity ) &&
                         ( _retrieveIndex == 0 ) )
                    {
                        return false;
                    }
                    else
                    {
                        if ( _historyEntryCount < _historyCapacity )
                        {
                            return ( _retrieveIndex > 0 );
                        }
                        else
                        {
                            return ( _retrieveIndex != _insertIndex );
                        }
                    }
                }
                else
                {
                    return false;
                }
            }
        }

        public bool ForwardIsAvailable
        {
            get
            {
                return ( _retrieveIndex != ( _insertIndex - 1 ) );
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public void Open()
        {
            _isOpen = true;

            _retrieveIndex = _insertIndex - 1;

            base.SignalPropertyChanged( "CurrentFeedbackSet" );
        }

        public void Close()
        {
            _isOpen = false;
        }

        public void Add( FeedbackSetViewModel taskFeedbackSet )
        {
            this.InternalAdd( taskFeedbackSet );
        }

        //public void Add( NetworkTaskFeedbackSetViewModel networkTaskFeedbackSet )
        //{
        //    this.InternalAdd( networkTaskFeedbackSet );
        //}

        public void GoBack()
        {
            if ( _isOpen && this.BackIsAvailable )
            {
                if ( _retrieveIndex > 0 )
                {
                    _retrieveIndex -= 1;
                }
                else
                {
                    _retrieveIndex = ( (int)_historyCapacity - 1 );
                }

                base.SignalPropertyChanged( "CurrentFeedbackSet" );
            }
        }

        public void GoForward()
        {
            if ( _isOpen && this.ForwardIsAvailable )
            {
                if ( _retrieveIndex == ( _historyCapacity - 1 ) )
                {
                    _retrieveIndex = 0;
                }
                else
                {
                    _retrieveIndex += 1;
                }

                base.SignalPropertyChanged( "CurrentFeedbackSet" );
            }
        }

        public void Add( string entry )
        {
            if ( _insertIndex == _historyCapacity )
            {
                _insertIndex = 0;
            }
            else
            {
                _historyEntryCount += 1;
            }

            _testEntries[_insertIndex] = entry;

            if ( _isOpen )
            {
                if ( _insertIndex == _retrieveIndex )
                {
                    // Current entry is going to be overwritten
                    // so make current entry the new oldest entry.
                    if ( _retrieveIndex == ( _historyCapacity - 1 ) )
                    {
                        _retrieveIndex = 0;
                    }
                    else
                    {
                        _retrieveIndex += 1;
                    }
                }

                base.SignalPropertyChanged( "Current" );
            }
            else
            {
                // First entry to retrieve is last one added.
                _retrieveIndex = _insertIndex;
            }

            _insertIndex += 1;
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private void InternalAdd( FeedbackSetViewModel entry )
        {
            if ( _insertIndex == _historyCapacity )
            {
                _insertIndex = 0;
            }
            else
            {
                _historyEntryCount += 1;
            }

            _entries[_insertIndex] = entry;

            if ( _isOpen )
            {
                if ( _insertIndex == _retrieveIndex )
                {
                    // Current entry is going to be overwritten
                    // so make current entry the new oldest entry.
                    if ( _retrieveIndex == ( _historyCapacity - 1 ) )
                    {
                        _retrieveIndex = 0;
                    }
                    else
                    {
                        _retrieveIndex += 1;
                    }
                }
            }
            else
            {
                // First entry to retrieve is last one added.
                _retrieveIndex = _insertIndex;
            }

            _insertIndex += 1;

            base.SignalPropertyChanged( "CurrentFeedbackSet" );
        }
    }
}
