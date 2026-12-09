using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

using HamJet.MVVM.ViewModel;

namespace HamJet.MVVM.ViewModel
{
    public class ColumnHeaderViewModel : BaseViewModel
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public ColumnHeaderViewModel( string line1 )
        {
            this.Line1 = line1;
            this.Line2 = null;
        }

        public ColumnHeaderViewModel( string line1, string line2 )
        {
            this.Line1 = line1;
            this.Line2 = line2;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public string Line1 { get; private set; }

        public string Line2 { get; private set; }
    }
}