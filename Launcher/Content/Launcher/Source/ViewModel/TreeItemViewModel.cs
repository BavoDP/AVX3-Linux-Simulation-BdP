using System;
using System.Collections.Generic;
using System.Collections.ObjectModel;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Input;

using HamJet.MVVM.ViewModel;

namespace Launcher.ViewModel
{
    public class TreeItemViewModel : BaseViewModel
    {
        private const uint _IndentPerLevel = 19;

        private TreeItemViewModel _parent;
        protected ObservableCollection<TreeItemViewModel> _children;

        private bool _isSelected;
        private bool _isExpanded;
        private bool _isChosen;
        private bool _optionalFlagIsChecked;
        private bool _optionalFlagIsEnabled;

        private uint _levelCount;

        protected bool _isProgram;

        ///////////////////////////////////////////////////////////////////////
        // Events
        ///////////////////////////////////////////////////////////////////////
        public event EventHandler<EventArgs> ItemChosenHandler;
        public event EventHandler<EventArgs> ItemUnchosenHandler;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        protected TreeItemViewModel( TreeItemViewModel parent )
        {
            _parent = parent;

            _levelCount = 5;

            if ( parent == null )
            {
                this.Level = 0;
            }
            else
            {
                this.Level = parent.Level + 1;
            }

            _children = new ObservableCollection<TreeItemViewModel>();

            _isSelected = false;
            _isExpanded = false;
            _isChosen = false;

            this.OptionalFlagIsChecked = false;
            this.OptionalFlagIsEnabled = true;
            this.OptionalFlagIsVisible = false;

            _isProgram = false;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public ObservableCollection<TreeItemViewModel> Children
        {
            get { return _children; }
        }

        public TreeItemViewModel Parent
        {
            get { return _parent; }
        }

        public virtual string Name { get; set; }

        /// <summary>
        /// Gets/sets whether the TreeItem associated with this object is expanded.
        /// </summary>
        public bool IsExpanded
        {
            get { return _isExpanded; }
            set
            {
                if ( value != _isExpanded )
                {
                    _isExpanded = value;
                    base.SignalPropertyChanged( nameof(IsExpanded) );
                }

                // Expand all the way up to the root.
                if ( _isExpanded && _parent != null )
                    _parent.IsExpanded = true;
            }
        }

        /// <summary>
        /// Gets/sets whether the TreeItem associated with this object is selected.
        /// </summary>
        public bool IsSelected
        {
            get { return _isSelected; }
            set
            {
                // Unselect the treeview item as we are using IsChosen to show selected
                _isSelected = false;

                // Call the event handlers
                if ( value == true )
                {
                    if ( this.ItemChosenHandler != null )
                    {
                        this.ItemChosenHandler( this, new EventArgs() );
                    }
                }
                else
                {
                    if ( this.ItemUnchosenHandler != null )
                    {
                        this.ItemUnchosenHandler( this, new EventArgs() );
                    }
                }
            }
        }

        public bool IsChosen
        {
            get { return _isChosen; }
            set
            {
                _isChosen = value;

                base.SignalPropertyChanged( nameof(IsChosen) );
            }
        }

        public bool IsProgram
        {
            get { return _isProgram; }
        }

        public virtual bool NeedsRelaunch
        {
            get { return false; }
        }

        public virtual bool DiffersFromOriginal
        {
            get { return false; }
        }

        public bool OptionalFlagIsChecked
        {
            get => _optionalFlagIsChecked;

            set
            {
                _optionalFlagIsChecked = value;

                this.OnOptionalFlagIsUpdated();

                base.SignalPropertyChanged( nameof( this.OptionalFlagIsChecked ) );
            }
        }

        public bool OptionalFlagIsEnabled
        {
            get => _optionalFlagIsEnabled;

            set
            {
                _optionalFlagIsEnabled = value;

                this.OnOptionalFlagIsUpdated();

                base.SignalPropertyChanged( nameof( this.OptionalFlagIsEnabled ) );
            }
        }

        public bool OptionalFlagIsVisible { get; protected set; }

        public UInt32 Level { get; set; }

        public UInt32 IndentWidth
        {
            get { return ( ( _IndentPerLevel * (_levelCount + 1) ) - ( _IndentPerLevel * Level ) ); }
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Data
        ///////////////////////////////////////////////////////////////////////
        private bool CtrlPressed
        {
            // true only while left ctrl key is pressed
            get { return System.Windows.Input.Keyboard.IsKeyDown( Key.LeftCtrl ); }
        }

        ///////////////////////////////////////////////////////////////////////
        // Protected Routines
        ///////////////////////////////////////////////////////////////////////
        protected virtual void OnOptionalFlagIsUpdated()
        {
        }
    }
}
