using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;

namespace HamJet.MVVM.ViewModel
{
    public class PopupViewModel : BaseViewModel
    {
        protected bool _isOpen;

        private string _title;

        private BaseViewModel _content;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public PopupViewModel()
        {
            this.IsOpen = false;

            this.CloseCommand = new CommandViewModel( "X", new RelayCommand( param => this.HandleCloseCommand() ) );
        }

        ///////////////////////////////////////////////////////////////////////
        // Commands and Handlers
        ///////////////////////////////////////////////////////////////////////
        public CommandViewModel CloseCommand { get; private set; }

        private void HandleCloseCommand()
        {
            this.Close();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public virtual bool IsOpen
        {
            get => _isOpen;

            set
            {
                if ( _isOpen != value )
                {
                    _isOpen = value;
                    base.SignalPropertyChanged( nameof( this.IsOpen ) );

                    if ( _isOpen )
                    {
                        this.OnOpen();
                    }
                    else
                    {
                        this.OnClose();
                    }
                }
            }
        }

        public string Title
        {
            get => _title;

            set
            {
                if ( ( _title == null ) || !_title.Equals( value ) )
                {
                    _title = value;
                    base.SignalPropertyChanged( nameof( this.Title ) );
                }
            }
        }

        public BaseViewModel Content
        {
            get => _content;

            set
            {
                if ( ( _content == null ) || ( _content != value ) )
                {
                    _content = value;
                    base.SignalPropertyChanged( nameof( this.Content ) );
                }
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public virtual void Open()
        {
            if ( !this.IsOpen )
            {
                this.IsOpen = true;
                AlwaysOnTopSupressionService.RequestSupression();
            }
        }

        public virtual void Close()
        {
            if ( this.IsOpen )
            {
                this.IsOpen = false;
                AlwaysOnTopSupressionService.CancelSupressionRequest();
            }
        }

        public void SetTitle( string title )
        {
            this.Title = title;
        }

        public void SetContent( BaseViewModel content )
        {
            this.Content = content;
        }

        ///////////////////////////////////////////////////////////////////////
        // Private & Protected Routines
        ///////////////////////////////////////////////////////////////////////

        protected virtual void OnOpen()
        {
        }

        protected virtual void OnClose()
        {
        }
    }
}
