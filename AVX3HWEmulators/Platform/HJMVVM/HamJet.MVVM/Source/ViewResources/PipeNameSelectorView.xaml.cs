using System;
using System.Windows;
using System.Windows.Input;
using System.Windows.Media;
using System.Windows.Controls;
using System.Collections.ObjectModel;

using HamJet.MVVM.ViewModel;

namespace HamJet.MVVM.ViewResources
{
    partial class PipeNameSelectorDictionary : ResourceDictionary
    {
        public void DoPipeNameSelectorUpdate( object sender, EventArgs e )
        {
            if ( sender is ComboBox comboBox )
            {
                if ( comboBox.DataContext is PipeNameSelectorViewModel pipeNameSelector )
                {
                    pipeNameSelector.UpdateChannelNames();
                }
            }
        }
    }
}
