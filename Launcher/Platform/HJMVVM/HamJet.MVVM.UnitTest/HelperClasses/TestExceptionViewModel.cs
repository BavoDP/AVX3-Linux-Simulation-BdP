using System;
using Microsoft.VisualStudio.TestTools.UnitTesting;

using HamJet.MVVM.ViewModel;

namespace HamJet.MVVM.UnitTest
{
    [TestClass]
    public class TestExceptionViewModel
    {
        [TestMethod]
        public void TestExceptionTextAttribute()
        {
            var testException = new Exception( "This is a test exception" );

            var testExceptionViewModel = new ExceptionViewModel();
            testExceptionViewModel.PopulateWith(  testException );

            Assert.AreEqual( testExceptionViewModel.Text, testException.ToString() );
        }
    }
}
