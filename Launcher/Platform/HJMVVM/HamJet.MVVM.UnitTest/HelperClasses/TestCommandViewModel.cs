using System;
using System.Windows.Input;

using Microsoft.VisualStudio.TestTools.UnitTesting;

using HamJet.MVVM.ViewModel;

namespace HamJet.MVVM.UnitTest
{
    [TestClass]
    public class TestCommandViewModel
    {
        private string _testString;
        private void TestCommandHandler(string param)
        {
            _testString = param;
        }

        [TestMethod]
        public void TestCommandViewModelHasCommand()
        {
            string initial = "initial";
            _testString = initial;

            string expectedString = "testString";

            RelayCommand relay = new RelayCommand((param => this.TestCommandHandler((string)param)));
            CommandViewModel cvm = new CommandViewModel("testDisplayName", relay);
            cvm.Command.Execute(expectedString);
            Assert.AreEqual(expectedString, _testString);
        }
    }
}
