using Microsoft.Xaml.Behaviors;
using System.Runtime.Versioning;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Input;

namespace HamJet.MVVM.ViewResources.Behaviors
{
    public class ComboBoxLostFocusBehaviour : Behavior<ComboBox>
    {
        public ICommand ComboBoxLostFocusCommand
        {
            get { return (ICommand)GetValue( ComboBoxLostFocusCommandProperty ); }
            set { SetValue( ComboBoxLostFocusCommandProperty, value ); }
        }

        public static readonly DependencyProperty ComboBoxLostFocusCommandProperty =
            DependencyProperty.RegisterAttached( "ComboBoxLostFocusCommand", typeof( ICommand ), typeof( ComboBoxLostFocusBehaviour ), new PropertyMetadata( null ) );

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
            if ( this.ComboBoxLostFocusCommand != null )
            {
                this.ComboBoxLostFocusCommand.Execute( null );
            }
        }
    }
}
