using HamJet.Types.HJTypes;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace HamJet.Models.Support
{
    public class HoldingRegisterAddressDataValue : NumericDataValue<HoldingRegisterAddress, HoldingRegisterAddress.Values>
    {
        public HoldingRegisterAddressDataValue() : base()
        { }

        public HoldingRegisterAddressDataValue( HoldingRegisterAddress address ) : base( address )
        { }

        public HoldingRegisterAddressDataValue( HoldingRegisterAddress.Values address ) : base( address )
        { }
    }

}
