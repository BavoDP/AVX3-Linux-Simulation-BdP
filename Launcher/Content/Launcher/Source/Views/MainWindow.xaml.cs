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
using System.ComponentModel;

using HamJet.MVVM.ViewResources;

namespace Launcher.Views
{
    /// <summary>
    /// Interaction logic for MainWindow.xaml
    /// </summary>
    public partial class MainWindow : Window
    {
        private string WindowBoundsFilename { get; set; }

        public MainWindow( string appIdentifier )
        {
            InitializeComponent();

            this.Title = appIdentifier;

            this.WindowBoundsFilename = String.Format( "{0}{1}", appIdentifier, WindowManager.BaseWindowBoundsFilename );

            WindowManager.RestoreBounds( this, this.WindowBoundsFilename, false );
        }

        protected override void OnClosing( CancelEventArgs e )
        {
            WindowManager.SaveBounds( this.RestoreBounds.ToString(), this.WindowBoundsFilename );
        }
    }
}
