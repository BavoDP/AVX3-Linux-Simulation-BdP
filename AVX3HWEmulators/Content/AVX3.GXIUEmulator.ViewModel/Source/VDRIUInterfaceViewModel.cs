using System.Collections.Generic;
using HamJet.HWEmulation.Model;
using HamJet.HWEmulation.ViewModel;

namespace AVX3.GXIUEmulator.ViewModel
{
    public class VDRIUInterfaceViewModel : GXIUInterfaceViewModel
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public VDRIUInterfaceViewModel( USART usart1, USART usart2, string aux1NamedPipe, string aux2NamedPipe )
        {
            // PENDING: Should it allow both named pipe to be selectable in each USART Link?
            // First item in the list is the default named pipe it opens
            this.SerialPort1 = new USARTCOMLinkViewModel( usart1, new List<string> { aux1NamedPipe, aux2NamedPipe } );
            this.SerialPort2 = new USARTCOMLinkViewModel( usart2, new List<string> { aux2NamedPipe, aux1NamedPipe } );
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        public USARTCOMLinkViewModel SerialPort1 { get; private set; }

        public USARTCOMLinkViewModel SerialPort2 { get; private set; }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////


        ///////////////////////////////////////////////////////////////////////
        // Event Handlers
        ///////////////////////////////////////////////////////////////////////

    }
}
