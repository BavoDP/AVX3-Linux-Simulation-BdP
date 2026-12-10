using Microsoft.Xaml.Behaviors;
using System.Runtime.Versioning;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Input;

namespace HamJet.MVVM.ViewResources.Behaviors
{
    public class TextBoxLostFocusBehaviour : Behavior<TextBox>
    {
        public ICommand TextBoxLostFocusCommand
        {
            get { return (ICommand)GetValue( TextBoxLostFocusCommandProperty ); }
            set { SetValue( TextBoxLostFocusCommandProperty, value ); }
        }

        public static readonly DependencyProperty TextBoxLostFocusCommandProperty =
            DependencyProperty.RegisterAttached("TextBoxLostFocusCommand", typeof( ICommand ), typeof( TextBoxLostFocusBehaviour ), new PropertyMetadata( null ) );

        [SupportedOSPlatform("windows")]
        protected override void OnAttached()
        {
            AssociatedObject.LostFocus += this.OnLostFocus;
            base.OnAttached();
        }

        [SupportedOSPlatform("windows")]
        protected override void OnDetaching()
        {
            AssociatedObject.LostFocus -= this.OnLostFocus;
            base.OnDetaching();
        }

        private void OnLostFocus( object sender, RoutedEventArgs e )
        {
            if ( this.TextBoxLostFocusCommand != null )
            {
                this.TextBoxLostFocusCommand.Execute( null );
            }
        }
    }
}
