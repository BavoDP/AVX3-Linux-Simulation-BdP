using Microsoft.Xaml.Behaviors;
using System;
using System.Runtime.Versioning;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Controls.Primitives;
using System.Windows.Input;

namespace HamJet.MVVM.ViewResources.Behaviors
{
    public class SliderDragStoppedBehavior : Behavior<Slider>
    {
        public ICommand SliderDragStoppedCommand
        {
            get => (ICommand)GetValue( SliderDragStoppedCommandProperty );
            set => SetValue( SliderDragStoppedCommandProperty, value );
        }

        public static readonly DependencyProperty SliderDragStoppedCommandProperty =
            DependencyProperty.RegisterAttached( "SliderDragStoppedCommand", typeof( ICommand ),
                                                 typeof( SliderDragStoppedBehavior ),
                                                 new PropertyMetadata( null ) );

        protected override void OnAttached()
        {
            if ( OperatingSystem.IsWindowsVersionAtLeast( 7 ) )
            {
                AssociatedObject.AddHandler( Thumb.DragCompletedEvent, (DragCompletedEventHandler)Slider_DragCompleted );
                base.OnAttached();
            }
            else
            {
                throw new PlatformNotSupportedException( "SliderDragStoppedBehavior is only supported on Windows 7 or later." );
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
                AssociatedObject.RemoveHandler( Thumb.DragCompletedEvent, (DragCompletedEventHandler)Slider_DragCompleted );
            }
            else
            {
                throw new PlatformNotSupportedException( "SliderDragStoppedBehavior is only supported on Windows 7 or later." );
            }
        }


        private void Slider_DragCompleted( object sender, System.Windows.Controls.Primitives.DragCompletedEventArgs e )
        {
            if ( this.SliderDragStoppedCommand != null )
            {
                this.SliderDragStoppedCommand.Execute( null );
            }
        }
    }
}
