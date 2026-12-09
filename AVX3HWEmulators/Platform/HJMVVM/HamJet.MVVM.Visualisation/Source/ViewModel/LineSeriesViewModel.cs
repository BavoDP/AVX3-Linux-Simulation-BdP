using System;
using System.Collections.Generic;
using System.Collections.Specialized;
using System.Drawing;
using System.Linq;

namespace HamJet.MVVM.ViewModel
{
    public interface ILineSeriesViewModel : ISeriesViewModel
    {
        IList<Point> Points { get; }
        event EventHandler<NotifyCollectionChangedEventArgs> CollectionChangedHandler;
    }

    public class LineSeriesViewModel : BaseSeriesViewModel, ILineSeriesViewModel
    {
        public event EventHandler<NotifyCollectionChangedEventArgs> CollectionChangedHandler;

        /// <summary>
        /// Construct a new series where the points are stored in an IList<Point> defined outside the class
        /// </summary>
        /// <param name="label">Series label</param>
        /// <param name="pointsList">The list of points
        /// <param name="collectionChangedSource">An object implementing
        /// INotifiyCollectionChanged, used to update the graph when points
        /// are added/renmoved. This would generally be the source ObservableCollection.
        /// May be null if the source data does not change
        /// </param>
        /// <param name="colour"></param>
        /// <param name="yAxis"></param>
        /// <param name="fillColour"></param>
        /// <param name="lineStyle"></param>
        public LineSeriesViewModel( string label, IList<Point> pointsList, INotifyCollectionChanged collectionChangedSource,
            Color colour, YAxisViewModel yAxis, Color? fillColour, System.Drawing.Drawing2D.DashStyle? lineStyle,
            float lineWidth = 2, MarkerStyle markerStyle = MarkerStyle.None, float markerSize = 2 )
            : base( label, colour, yAxis, fillColour, lineStyle, lineWidth, markerStyle, markerSize )
        {
            if (collectionChangedSource != null)
            {
                collectionChangedSource.CollectionChanged += this.OnPointsSourceChanged;
            }
            this.Points = pointsList;
        }


        private void OnPointsSourceChanged( object sender, NotifyCollectionChangedEventArgs e )
        {
            this.CollectionChangedHandler?.Invoke( this, e );
        }

        public IList<Point> Points { get; private set; }

    }

    // A series where the points to be graphed are represented as objects that aren't of type Point
    public class LineSeriesViewModel<T> : BaseSeriesViewModel, ILineSeriesViewModel
    {
        private Func<T, Point> _converter;
        IList<T> _underlyingList;

        public event EventHandler<NotifyCollectionChangedEventArgs> CollectionChangedHandler;

        /// <summary>
        /// Construct a new series where the points are stored in an IList<T> defined outside the class
        /// The caller must provide a function for converting from T to Point
        /// </summary>
        /// <param name="label">Series label</param>
        /// <param name="pointsList">The list of points
        /// <param name="converter">A function that can convert from T to Point
        /// <param name="pointsSource">An object implementing
        /// INotifiyCollectionChanged, used to update the graph when points
        /// are added/renmoved. This would generally be the source ObservableCollection.
        /// May be null if the source data does not change
        /// </param>
        /// <param name="colour"></param>
        /// <param name="yAxis"></param>
        /// <param name="fillColour"></param>
        /// <param name="lineStyle"></param>
        /// <param name="lineWidth"></param>
        public LineSeriesViewModel( string label, IList<T> pointsList, Func<T,Point> converter, INotifyCollectionChanged collectionChangedSource,
            Color colour, YAxisViewModel yAxis, Color? fillColour, System.Drawing.Drawing2D.DashStyle? lineStyle, float lineWidth = 2, MarkerStyle markerStyle = MarkerStyle.None )
            : base( label, colour, yAxis, fillColour, lineStyle, lineWidth, markerStyle )
        {
            if (collectionChangedSource != null)
            {
                collectionChangedSource.CollectionChanged += this.OnPointsSourceChanged;
            }
            _underlyingList = pointsList;
            _converter = converter;
        }


        private void OnPointsSourceChanged( object sender, NotifyCollectionChangedEventArgs e )
        {
            var oldItems = new List<Point>();
            if (e.OldItems != null)
            {
                foreach (var item in e.OldItems)
                {
                    if( item is T oldItem)
                    {
                        oldItems.Add( _converter( oldItem ) );
                    }
                }
            }
            var newItems = new List<Point>();
            if ( e.NewItems != null )
            {
                foreach ( var item in e.NewItems )
                {
                    if ( item is T newItem )
                    {
                        newItems.Add( _converter( newItem ) );
                    }
                }
            }
            this.CollectionChangedHandler?.Invoke( this, new NotifyCollectionChangedEventArgs( NotifyCollectionChangedAction.Replace, newItems, oldItems ) );
        }

        public IList<Point> Points => _underlyingList.Select( _converter ).ToList();
    }

}
