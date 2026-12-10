using System;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Input;

namespace HamJet.MVVM.ViewResources.Behaviors
{
    public sealed class DoubleClickBehaviour
    {
        public static readonly DependencyProperty CommandProperty = DependencyProperty.RegisterAttached(
            "Command", typeof( ICommand ), typeof( DoubleClickBehaviour ), new PropertyMetadata( default( ICommand ), OnComandChanged ) );

        public static void SetCommand( DependencyObject element, ICommand value )
        {
            element.SetValue( CommandProperty, value );
        }

        public static ICommand GetCommand( DependencyObject element )
        {
            return (ICommand)element.GetValue( CommandProperty );
        }

        public static readonly DependencyProperty CommandParameterProperty = DependencyProperty.RegisterAttached(
            "CommandParameter", typeof( object ), typeof( DoubleClickBehaviour ), new PropertyMetadata( default( object ) ) );

        public static void SetCommandParameter( DependencyObject element, object value )
        {
            element.SetValue( CommandParameterProperty, value );
        }

        public static object GetCommandParameter( DependencyObject element )
        {
            return (object)element.GetValue( CommandParameterProperty );
        }

        private static void OnComandChanged( DependencyObject dependencyObject, DependencyPropertyChangedEventArgs e )
        {
            var control = dependencyObject as Control;

            if ( control == null )
            {
                throw new InvalidOperationException( $"can only be attached to {nameof( Control )}" );
            }

            control.MouseDoubleClick -= OnDoubleClick;

            if ( GetCommand( control ) != null )
            {
                control.MouseDoubleClick += OnDoubleClick;
            }
        }

        private static void OnDoubleClick( object sender, MouseButtonEventArgs e )
        {
            var dependencyObject = sender as DependencyObject;

            if ( dependencyObject == null )
            {
                return;
            }

            var command = GetCommand( dependencyObject );

            if ( command == null )
            {
                return;
            }

            var parameter = GetCommandParameter( dependencyObject );

            if ( !command.CanExecute( parameter ) )
            {
                return;
            }

            command.Execute( parameter );
        }
    }
}