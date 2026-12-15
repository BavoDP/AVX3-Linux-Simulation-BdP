using System;
using System.Collections.Generic;

using HamJet.Data.Utilities;

using Microsoft.VisualStudio.TestTools.UnitTesting;

namespace HamJet.Data.Utilities.UnitTest
{
    [TestClass]
    public class TestConcurrentPriorityQueue
    {
        [TestMethod]
        public void TestEnqueueInPriorityOrder()
        {
            ConcurrentPriorityQueue<string> queue = new ConcurrentPriorityQueue<string>();

            Assert.IsTrue( queue.Enqueue( "zero", 0 ) );
            Assert.IsTrue( queue.Enqueue( "one", 1 ) );
            Assert.IsTrue( queue.Enqueue( "two", 2 ) );

            string item;
            Assert.IsTrue( queue.TryDequeue( out item ) );
            Assert.AreEqual( "zero", item );
            Assert.IsTrue( queue.TryDequeue( out item ) );
            Assert.AreEqual( "one", item );
            Assert.IsTrue( queue.TryDequeue( out item ) );
            Assert.AreEqual( "two", item );
            Assert.IsFalse( queue.TryDequeue( out item ) );
            Assert.IsFalse( queue.TryDequeue( out item ) );
        }

        [TestMethod]
        public void TestEnqueueOutOfOrder()
        {
            ConcurrentPriorityQueue<string> queue = new ConcurrentPriorityQueue<string>();

            Assert.IsTrue( queue.Enqueue( "two", 2 ) );
            Assert.IsTrue( queue.Enqueue( "four", 4 ) );
            Assert.IsTrue( queue.Enqueue( "one", 1 ) );
            Assert.IsTrue( queue.Enqueue( "zero", 0 ) );
            Assert.IsTrue( queue.Enqueue( "ninety-nine", 99 ) );

            string item;
            Assert.IsTrue( queue.TryDequeue( out item ) );
            Assert.AreEqual( "zero", item );
            Assert.IsTrue( queue.TryDequeue( out item ) );
            Assert.AreEqual( "one", item );
            Assert.IsTrue( queue.TryDequeue( out item ) );
            Assert.AreEqual( "two", item );
            Assert.IsTrue( queue.TryDequeue( out item ) );
            Assert.AreEqual( "four", item );
            Assert.IsTrue( queue.TryDequeue( out item ) );
            Assert.AreEqual( "ninety-nine", item );
            Assert.IsFalse( queue.TryDequeue( out item ) );
        }

        [TestMethod]
        public void TestEnqueueMultipleAtSamePriority()
        {
            ConcurrentPriorityQueue<string> queue = new ConcurrentPriorityQueue<string>();

            Assert.IsTrue( queue.Enqueue( "oneA", 1 ) );
            Assert.IsTrue( queue.Enqueue( "zeroA", 0 ) );
            Assert.IsTrue( queue.Enqueue( "oneB", 1 ) );
            Assert.IsTrue( queue.Enqueue( "oneC", 1 ) );
            Assert.IsTrue( queue.Enqueue( "zeroB", 0 ) );
            Assert.IsTrue( queue.Enqueue( "oneD", 1 ) );
            Assert.IsTrue( queue.Enqueue( "zeroC", 0 ) );
            Assert.IsTrue( queue.Enqueue( "zeroD", 0 ) );

            string item;
            Assert.IsTrue( queue.TryDequeue( out item ) );
            Assert.AreEqual( "zeroA", item );
            Assert.IsTrue( queue.TryDequeue( out item ) );
            Assert.AreEqual( "zeroB", item );
            Assert.IsTrue( queue.TryDequeue( out item ) );
            Assert.AreEqual( "zeroC", item );
            Assert.IsTrue( queue.TryDequeue( out item ) );
            Assert.AreEqual( "zeroD", item );

            Assert.IsTrue( queue.TryDequeue( out item ) );
            Assert.AreEqual( "oneA", item );
            Assert.IsTrue( queue.TryDequeue( out item ) );
            Assert.AreEqual( "oneB", item );
            Assert.IsTrue( queue.TryDequeue( out item ) );
            Assert.AreEqual( "oneC", item );
            Assert.IsTrue( queue.TryDequeue( out item ) );
            Assert.AreEqual( "oneD", item );
            Assert.IsFalse( queue.TryDequeue( out item ) );
        }

        [TestMethod]
        public void TestEnqueueDequeue()
        {
            ConcurrentPriorityQueue<string> queue = new ConcurrentPriorityQueue<string>();

            string item;

            Assert.IsTrue( queue.Enqueue( "oneA", 1 ) );

            Assert.IsTrue( queue.TryDequeue( out item ) );
            Assert.AreEqual( "oneA", item );

            Assert.IsTrue( queue.Enqueue( "zeroA", 0 ) );

            Assert.IsTrue( queue.TryDequeue( out item ) );
            Assert.AreEqual( "zeroA", item );

            Assert.IsTrue( queue.Enqueue( "oneB", 1 ) );

            Assert.IsTrue( queue.TryDequeue( out item ) );
            Assert.AreEqual( "oneB", item );

            Assert.IsTrue( queue.Enqueue( "fourA", 4 ) );
            Assert.IsTrue( queue.TryDequeue( out item ) );
            Assert.AreEqual( "fourA", item );

            Assert.IsFalse( queue.TryDequeue( out item ) );
        }

        [TestMethod]
        public void TestDequeueFromEmpty()
        {
            ConcurrentPriorityQueue<string> queue = new ConcurrentPriorityQueue<string>();

            string item;
            Assert.IsFalse( queue.TryDequeue( out item ) );
        }

        [TestMethod]
        public void TestEnqueueDuplicate()
        {
            ConcurrentPriorityQueue<string> queue = new ConcurrentPriorityQueue<string>();

            Assert.IsTrue( queue.Enqueue( "one", 2 ) );
            Assert.IsFalse( queue.Enqueue( "one", 4 ) );

            string item;
            Assert.IsTrue( queue.TryDequeue( out item ) );
            Assert.AreEqual( "one", item );
            Assert.IsFalse( queue.TryDequeue( out item ) );
        }

        [TestMethod]
        public void TestEnqueueDequeueEnqueue()
        {
            ConcurrentPriorityQueue<string> queue = new ConcurrentPriorityQueue<string>();

            Assert.IsTrue( queue.Enqueue( "one", 2 ) );
            Assert.IsFalse( queue.Enqueue( "one", 4 ) );

            string item;
            Assert.IsTrue( queue.TryDequeue( out item ) );
            Assert.AreEqual( "one", item );
            Assert.IsFalse( queue.TryDequeue( out item ) );

            Assert.IsTrue( queue.Enqueue( "one", 2 ) );

            Assert.IsTrue( queue.TryDequeue( out item ) );
            Assert.AreEqual( "one", item );
            Assert.IsFalse( queue.TryDequeue( out item ) );
        }

        [TestMethod]
        public void TestReprioritize()
        {
            ConcurrentPriorityQueue<string> queue = new ConcurrentPriorityQueue<string>();

            Assert.IsTrue( queue.Enqueue( "two", 2 ) );
            Assert.IsTrue( queue.Enqueue( "four", 4 ) );
            Assert.IsTrue( queue.Enqueue( "one", 50 ) );
            Assert.IsTrue( queue.Enqueue( "zero", 100 ) );
            Assert.IsTrue( queue.Enqueue( "ninety-nine", 99 ) );

            Assert.IsTrue( queue.Reprioritize( "zero", 0 ) );
            Assert.IsTrue( queue.Reprioritize( "one", 1 ) );

            string item;
            Assert.IsTrue( queue.TryDequeue( out item ) );
            Assert.AreEqual( "zero", item );
            Assert.IsTrue( queue.TryDequeue( out item ) );
            Assert.AreEqual( "one", item );
            Assert.IsTrue( queue.TryDequeue( out item ) );
            Assert.AreEqual( "two", item );
            Assert.IsTrue( queue.TryDequeue( out item ) );
            Assert.AreEqual( "four", item );
            Assert.IsTrue( queue.TryDequeue( out item ) );
            Assert.AreEqual( "ninety-nine", item );
            Assert.IsFalse( queue.TryDequeue( out item ) );
        }

        [TestMethod]
        public void TestReprioritizeIntoExistingQueue()
        {
            ConcurrentPriorityQueue<string> queue = new ConcurrentPriorityQueue<string>();

            Assert.IsTrue( queue.Enqueue( "two", 2 ) );
            Assert.IsTrue( queue.Enqueue( "four", 4 ) );
            Assert.IsTrue( queue.Enqueue( "four-a", 50 ) );
            Assert.IsTrue( queue.Enqueue( "four-b", 50 ) );

            Assert.IsTrue( queue.Reprioritize( "four-a", 4 ) );
            Assert.IsTrue( queue.Reprioritize( "four-b", 4 ) );

            string item;
            Assert.IsTrue( queue.TryDequeue( out item ) );
            Assert.AreEqual( "two", item );
            Assert.IsTrue( queue.TryDequeue( out item ) );
            Assert.AreEqual( "four", item );
            Assert.IsTrue( queue.TryDequeue( out item ) );
            Assert.AreEqual( "four-a", item );
            Assert.IsTrue( queue.TryDequeue( out item ) );
            Assert.AreEqual( "four-b", item );
            Assert.IsFalse( queue.TryDequeue( out item ) );
        }

        [TestMethod]
        public void TestReprioritizeOutOfQueue()
        {
            ConcurrentPriorityQueue<string> queue = new ConcurrentPriorityQueue<string>();

            Assert.IsTrue( queue.Enqueue( "two", 4 ) );
            Assert.IsTrue( queue.Enqueue( "four", 4 ) );
            Assert.IsTrue( queue.Enqueue( "one", 1 ) );
            Assert.IsTrue( queue.Enqueue( "zero", 1 ) );
            Assert.IsTrue( queue.Enqueue( "ninety-nine", 99 ) );

            Assert.IsTrue( queue.Reprioritize( "four", 4 ) );
            Assert.IsTrue( queue.Reprioritize( "zero", 0 ) );

            string item;
            Assert.IsTrue( queue.TryDequeue( out item ) );
            Assert.AreEqual( "zero", item );
            Assert.IsTrue( queue.TryDequeue( out item ) );
            Assert.AreEqual( "one", item );
            Assert.IsTrue( queue.TryDequeue( out item ) );
            Assert.AreEqual( "two", item );
            Assert.IsTrue( queue.TryDequeue( out item ) );
            Assert.AreEqual( "four", item );
            Assert.IsTrue( queue.TryDequeue( out item ) );
            Assert.AreEqual( "ninety-nine", item );
            Assert.IsFalse( queue.TryDequeue( out item ) );
        }

        [TestMethod]
        public void TestReprioritizeNonExistant()
        {
            ConcurrentPriorityQueue<string> queue = new ConcurrentPriorityQueue<string>();

            Assert.IsTrue( queue.Enqueue( "two", 2 ) );
            Assert.IsTrue( queue.Enqueue( "one", 1 ) );
            Assert.IsTrue( queue.Enqueue( "zero", 0 ) );

            Assert.IsFalse( queue.Reprioritize( "foo", 0 ) );
            Assert.IsFalse( queue.Reprioritize( "bar", 1 ) );
            Assert.IsFalse( queue.Reprioritize( "baz", 99 ) );

            string item;
            Assert.IsTrue( queue.TryDequeue( out item ) );
            Assert.AreEqual( "zero", item );
            Assert.IsTrue( queue.TryDequeue( out item ) );
            Assert.AreEqual( "one", item );
            Assert.IsTrue( queue.TryDequeue( out item ) );
            Assert.AreEqual( "two", item );
            Assert.IsFalse( queue.TryDequeue( out item ) );
        }

        [TestMethod]
        public void TestReprioritizeSamePriorityDoesNotChangeOrder()
        {
            ConcurrentPriorityQueue<string> queue = new ConcurrentPriorityQueue<string>();

            Assert.IsTrue( queue.Enqueue( "first", 1 ) );
            Assert.IsTrue( queue.Enqueue( "second", 1 ) );

            Assert.IsTrue( queue.Reprioritize( "first", 1 ) );

            string item;
            Assert.IsTrue( queue.TryDequeue( out item ) );
            Assert.AreEqual( "first", item );
            Assert.IsTrue( queue.TryDequeue( out item ) );
            Assert.AreEqual( "second", item );
            Assert.IsFalse( queue.TryDequeue( out item ) );
        }

        [TestMethod]
        public void TestRemoveAndClear()
        {
            ConcurrentPriorityQueue<string> queue = new ConcurrentPriorityQueue<string>();

            Assert.IsTrue( queue.Enqueue( "one", 1 ) );
            Assert.IsTrue( queue.Enqueue( "two", 2 ) );

            Assert.IsTrue( queue.Remove( "one" ) );

            string item;
            Assert.IsTrue( queue.TryDequeue( out item ) );
            Assert.AreEqual( "two", item );
            Assert.IsFalse( queue.TryDequeue( out item ) );

            Assert.IsTrue( queue.Enqueue( "three", 3 ) );
            queue.Clear();

            Assert.IsFalse( queue.TryDequeue( out item ) );
            Assert.IsTrue( queue.Enqueue( "four", 4 ) );
            Assert.IsTrue( queue.TryDequeue( out item ) );
            Assert.AreEqual( "four", item );
            Assert.IsFalse( queue.TryDequeue( out item ) );
        }


    }
}
