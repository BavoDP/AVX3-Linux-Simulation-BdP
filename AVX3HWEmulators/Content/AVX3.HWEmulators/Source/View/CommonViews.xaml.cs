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

namespace AVX3.HWEmulators.Source.View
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
    }
}
