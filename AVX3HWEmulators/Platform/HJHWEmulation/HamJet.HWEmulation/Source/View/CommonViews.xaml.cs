using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Data;
using System.Windows.Documents;
using System.Windows.Input;
using System.Windows.Media;
using System.Windows.Media.Imaging;
using System.Windows.Navigation;
using System.Windows.Shapes;
using HamJet.HWEmulation.ViewModel;

namespace HamJet.HWEmulation.Source.View
{
    /// <summary>
    /// Interaction logic for CommonViews.xaml
    /// </summary>
    public partial class CommonViews : ResourceDictionary
    {
        public CommonViews()
        {
            InitializeComponent();
        }

        private void ByteBufferTextBox_TextBox_TextChanged(object sender, TextChangedEventArgs e)
        {
            ((TextBox)sender).ScrollToEnd();

        }

        private void DoPortSelectorUpdate( object sender, EventArgs e )
        {
            if ( sender is ComboBox comboBox )
            {
                if ( comboBox.DataContext is USARTCOMLinkViewModel viewModel )
                {
                    string selectedPortName = viewModel.ConnectedPort;

                    viewModel.UpdatePortNames();

                    comboBox.SelectedItem = selectedPortName;
                }
            }
        }
    }
}
