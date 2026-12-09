using Microsoft.Xaml.Behaviors;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Runtime.Versioning;
using System.Text;
using System.Threading.Tasks;
using System.Windows;
using System.Windows.Input;

namespace HamJet.MVVM.ViewResources.Behaviors
{
    public class UIElementKeyDownEventArgs : EventArgs
    {
        public UIElementKeyDownEventArgs( UIElement sender, KeyEventArgs args )
        {
            this.Sender = sender;
            this.KeyEventArgs = args;
        }

        public UIElement Sender { get; private set; }

        public KeyEventArgs KeyEventArgs { get; private set; }
    }

    public class KeyDownWithArgsBehaviour : Behavior<UIElement>
    {
        public ICommand KeyDownCommand
        {
            get => (ICommand)this.GetValue( KeyDownCommandProperty );
            set => this.SetValue( KeyDownCommandProperty, value );
        }

        public static readonly DependencyProperty KeyDownCommandProperty =
            DependencyProperty.Register( "KeyDownCommand", typeof( ICommand ), typeof( KeyDownWithArgsBehaviour ), new UIPropertyMetadata( null ) );

        [SupportedOSPlatform("windows")]
        protected override void OnAttached()
        {
            this.AssociatedObject.PreviewKeyDown += new KeyEventHandler( this.AssociatedObjectKeyDown );
            base.OnAttached();
        }

        [SupportedOSPlatform("windows")]
        protected override void OnDetaching()
        {
            this.AssociatedObject.PreviewKeyDown -= new KeyEventHandler( this.AssociatedObjectKeyDown );
            base.OnDetaching();
        }

        [SupportedOSPlatform("windows")]
        private void AssociatedObjectKeyDown( object sender, KeyEventArgs e )
        {
            if ( this.KeyDownCommand != null )
            {
                this.KeyDownCommand.Execute( new UIElementKeyDownEventArgs( this.AssociatedObject, e ) );
            }
        }
    }
}
