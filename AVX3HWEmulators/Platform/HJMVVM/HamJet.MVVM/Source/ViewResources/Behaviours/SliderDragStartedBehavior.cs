using Microsoft.Xaml.Behaviors;
using System;
using System.Runtime.Versioning;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Controls.Primitives;
using System.Windows.Input;

namespace HamJet.MVVM.ViewResources.Behaviors
{
    public class SliderDragStartedBehavior : Behavior<Slider>
    {
        public ICommand SliderDragStartedCommand
        {
            get => (ICommand)this.GetValue( SliderDragStartedCommandProperty );
            set => this.SetValue( SliderDragStartedCommandProperty, value );
        }

        public static readonly DependencyProperty SliderDragStartedCommandProperty =
            DependencyProperty.RegisterAttached( "SliderDragStartedCommand", typeof( ICommand ),
                                                 typeof( SliderDragStartedBehavior ),
                                                 new PropertyMetadata( null ) );


        protected override void OnAttached()
        {
            if ( OperatingSystem.IsWindowsVersionAtLeast( 7 ) )
            {
                AssociatedObject.AddHandler( Thumb.DragStartedEvent, (DragStartedEventHandler)Slider_DragStarted );
                base.OnAttached();
            }
            else
            {
                throw new PlatformNotSupportedException( "SliderDragStartedBehavior is only supported on Windows 7 or later." );
            }
        }

        /// <summary>
        /// On behavior detaching.
        /// </summary>
        protected override void OnDetaching()
        {
            if ( OperatingSystem.IsWindowsVersionAtLeast( 7 ) )
            {
                base.OnDetaching();
                AssociatedObject.RemoveHandler( Thumb.DragStartedEvent, (DragStartedEventHandler)Slider_DragStarted );
            }
            else
            {
                throw new PlatformNotSupportedException( "SliderDragStartedBehavior is only supported on Windows 7 or later." );
            }
        }

        private void Slider_DragStarted( object sender, DragStartedEventArgs e )
        {
            if ( this.SliderDragStartedCommand != null )
            {
                this.SliderDragStartedCommand.Execute( null );
            }
        }

    }
}
