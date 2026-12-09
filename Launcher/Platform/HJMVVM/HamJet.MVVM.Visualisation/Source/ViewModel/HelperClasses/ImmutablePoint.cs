namespace HamJet.MVVM.ViewModel
{
    public readonly struct ImmutablePoint
    {
        public ImmutablePoint( double x, double y)
        {
            this.X = x;
            this.Y = y;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed data
        ///////////////////////////////////////////////////////////////////////
        public double X { get; }

        public double Y { get; }

    }
}

