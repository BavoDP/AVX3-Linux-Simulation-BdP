using System;
using Microsoft.VisualStudio.TestTools.UnitTesting;

using HamJet.MVVM.ViewModel;

namespace HamJet.MVVM.UnitTest
{
    [TestClass]
    public class TestRelayCommand
    {
        private string _testString;
        private void TestCommandHandler(string param)
        {
            _testString = param;
        }

        [TestMethod]
        public void TestExecute()
        {
            string expectedString = "testingtesting123";
            _testString = "";
            RelayCommand relay = new RelayCommand((param => this.TestCommandHandler((string)param)));
            relay.Execute(expectedString);
            Assert.AreEqual(expectedString, _testString);
        }

        [TestMethod]
        public void TestCanExecute()
        {
            string initialString = "initial";
            _testString = initialString;

            string longString = "thisisareallylongstring";
            string shortString = "short";

            RelayCommand relay = new RelayCommand((param => this.TestCommandHandler((string)param)), x => x.ToString().Length > 10);
            Assert.IsFalse(relay.CanExecute(shortString));
            Assert.IsTrue(relay.CanExecute(longString));
        }

        [TestMethod]
        public void TestCanExecuteDefaultsTrue()
        {
            string shortString = "short";
            RelayCommand relay = new RelayCommand((param => this.TestCommandHandler((string)param)));
            Assert.IsTrue(relay.CanExecute(shortString));
        }
    }
}
