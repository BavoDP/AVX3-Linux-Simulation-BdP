/// ConcurrentPriorityQueue
///
/// Represents a prioritised queue of items where each item in the queue must be unique.
/// Uniqueness is determined by Object.Equals, which defaults to
/// reference equality, unless T has an alternative implemation for Object.Equals.
/// Once queued, items can be re-prioritised
///

using System.Collections.Generic;
using System.Collections.Concurrent;
using System.Linq;

namespace HamJet.Data.Utilities
{
    public class ConcurrentPriorityQueue<T>
    {
        private readonly SortedDictionary<int, ConcurrentQueue<T>> _queues = new SortedDictionary<int, ConcurrentQueue<T>>();
        private readonly HashSet<T> _allItems = new HashSet<T>();
        private readonly object _lock = new object();

        public bool Enqueue( T item, int priority )
        {
            lock ( _lock )
            {
                var addedOK = _allItems.Add( item );

                if ( addedOK )
                {
                    this.AddToQueue( item, priority );
                }

                return addedOK;
            }
        }

        private void AddToQueue( T item, int priority )
        {
            lock ( _lock )
            {
                if ( !_queues.TryGetValue( priority, out var queue ) )
                {
                    // Don't have a queue for the given priority yet,
                    // so add one
                    queue = new ConcurrentQueue<T>();
                    _queues.Add( priority, queue );
                }
                queue.Enqueue( item );
            }
        }

        public bool TryDequeue( out T result )
        {
            lock ( _lock )
            {
                bool success = false;
                result = default;

                if ( _queues.Any() )
                {
                    var queue = _queues.First();
                    success = queue.Value.TryDequeue( out result );
                    _ = _allItems.Remove( result );
                    if ( queue.Value.IsEmpty )
                    {
                        _ = _queues.Remove( queue.Key );
                    }
                }
                return success;
            }
        }

        public bool Reprioritize( T item, int newPriority )
        {
            return this.Rearrange( item, true, newPriority );
        }

        public bool Remove( T item )
        {
            return this.Rearrange( item, false );
        }

        /// Rearrange an item in the Queue. If reprioritize is true, it will remove the item
        /// from the Queue it's in and insert it in the queue reflecting its new priority.
        /// If reprioritize is false it will just remove it.
        ///
        private bool Rearrange( T item, bool reprioritize, int newPriority = 0 )
        {
            lock ( _lock )
            {
                if ( !_allItems.Contains( item ) )
                {
                    return false;
                }
               int itemPriority = -1;


                foreach ( var q in _queues )
                {
                    if ( q.Value.Contains( item ) )
                    {
                        itemPriority = q.Key;
                    }
                }
                if ( itemPriority == -1 )
                {
                    // Didn't find the item!
                    return false;
                }
                else if ( ( reprioritize ) && ( itemPriority == newPriority ) )
                {
                    // No action needed. Item already had the newPriority
                }
                else
                {
                    // We're either Reprioritizing and the itemPriority is different to newPriority,
                    // Or we're not and we're just removing the item.

                    // Remove item from the queue by replacing the queue with one that does not contain item.
                    // PENDING: This can be slow, so if frequent reprioritization is needed it would be better to
                    // implement the actual queues as LinkedLists rather than ConcurrentQueues
                    _queues[itemPriority] = new ConcurrentQueue<T>( _queues[itemPriority].Where( queueItem => ( !EqualityComparer<T>.Default.Equals( item, queueItem ) ) ) );
                    if ( _queues[itemPriority].IsEmpty )
                    {
                        _ = _queues.Remove( itemPriority );
                    }
                    if ( reprioritize )
                    {
                        this.AddToQueue( item, newPriority );
                    }
                    else
                    {
                        _ = _allItems.Remove( item );
                    }
                }
            }
            return true;
        }

        /// <summary>
        /// Clear all Items from the Queue
        /// </summary>
        public void Clear()
        {
            lock ( _lock )
            {
                _queues.Clear();
                _allItems.Clear();
            }
        }
    }
}