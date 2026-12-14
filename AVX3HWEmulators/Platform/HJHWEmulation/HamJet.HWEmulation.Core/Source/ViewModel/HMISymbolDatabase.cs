using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace HamJet.HWEmulation.ViewModel
{

    public class HMISymbolDatabase
    {
        // HIU and MBU
        public static string HelmSymbol = "\u2388";
        // MBU
        public static string AnchorSymbol = "\u2693";
        public static string StationKeepingSymbol = "\u26F4";
        public static string HoldSymbol = "\u26F6";
        // BIU and LCU
        public static string PowerSymbol = "\u25EF"; // Ideally would use "\u23FB" but it's only in Unicode standard 9.0, and .NET 4.5 only supports 6.0...;
        public static string GearSymbol = "\u2699";
        public static string PlusSymbol = "\u2795";
        public static string MinusSymbol = "\u2796";
        public static string LeftArrow = "\u25C0";
        public static string RightArrow = "\u25B6";
        // BIU, LCU and SDU
        public static string UpArrow = "\u25B2";
        public static string DownArrow = "\u25BC";
        // SDU
        public static string SoftButton = "\u25A2";
        public static string EnterButton = "\u2B1B";
        public static string AlarmSymbol = "\u26A0";


    }
}
