using System;
using System.Threading;
using System.Windows;
using System.Windows.Media.Imaging;
using System.Windows.Controls;
using System.Windows.Threading;

namespace HamJet.MVVM.ViewResources.CustomControls
{
    public class AnimatedGIF : System.Windows.Controls.Image
    {
        private GifBitmapDecoder _GIFDecoder;
        private Timer _frameTimer;
        private bool _frameChangePending;
        private int _frameIndex;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public AnimatedGIF()
        {
            _frameChangePending = false;
            _frameIndex = 0;

            base.Unloaded += OnAnimatedGIFUnloaded;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public static readonly DependencyProperty GIFSourceProperty = DependencyProperty.Register( "GIFSource",
                                                                                                   typeof( Uri ),
                                                                                                   typeof( AnimatedGIF ),
                                                                                                   new FrameworkPropertyMetadata( null, OnGIFSourceChanged ) );
        public Uri GIFSource
        {
            get { return (Uri)GetValue( GIFSourceProperty ); }

            set { SetValue( GIFSourceProperty, value ); }
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        private void GIFSourceSet()
        {
            this.KillCurrentTimer();

            if ( this.GIFSource == null )
            {
                _GIFDecoder = null;
            }
            else
            {
                _GIFDecoder = new GifBitmapDecoder( this.GIFSource, BitmapCreateOptions.PreservePixelFormat, BitmapCacheOption.Default );
                _frameIndex = 0;
                _frameTimer = new Timer( this.ShowFrame, null, 0, 100 );
            }
        }

        private void ShowFrame( object State )
        {
            // Avoid getting flooded with event calls since the timer doesn't pay
            // any attention to whether we are keeping up or not.

            if ( _frameChangePending )
            {
                return;
            }

            _frameChangePending = true;

            Dispatcher.InvokeAsync( new Action( this.OnFrameChanged ) );

        }

        private void OnFrameChanged()
        {
            if ( _GIFDecoder != null )
            {
                base.Source = _GIFDecoder.Frames[_frameIndex];

                _frameIndex += 1;

                if ( _frameIndex == _GIFDecoder.Frames.Count )
                {
                    _frameIndex = 0;
                }
            }
            _frameChangePending = false;
        }

        private void KillCurrentTimer()
        {
            if ( _frameTimer != null )
            {
                AutoResetEvent frameTimerDisposed = new AutoResetEvent( false );

                // Set the Timeout to inifnity as we don't want this timer to
                // call the callback anymore - it will be disposed soon.
                _frameTimer.Change( Timeout.InfiniteTimeSpan, Timeout.InfiniteTimeSpan );
                _frameTimer = null;

                _frameChangePending = false;
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////
        private static void OnGIFSourceChanged( DependencyObject sender, DependencyPropertyChangedEventArgs e )
        {
            ((AnimatedGIF)sender).GIFSourceSet();
        }

        private void OnAnimatedGIFUnloaded( object sender, System.Windows.RoutedEventArgs e )
        {
            this.KillCurrentTimer();
        }
    }
}
