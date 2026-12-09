using HamJet.Models.Support;

namespace HamJet.MVVM.ViewModel
{
    public class Point
    {
        public Point( NumericDataValue x, NumericDataValue y )
        {
            this.X = x;
            this.Y = y;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed data
        ///////////////////////////////////////////////////////////////////////
        public NumericDataValue X { get; }

        public NumericDataValue Y { get; }

    }
}

