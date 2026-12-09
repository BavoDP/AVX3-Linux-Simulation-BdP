namespace HamJet.HWEmulation.Model
{
    public class ChangeDetector<T>
    {
        private T _lastValue;

        // Default Constructor will use an initial value given by T's default constructor
        public ChangeDetector() { }

        public ChangeDetector(T initialValue)
        {
            _lastValue = initialValue;
        }

        // Implicit type conversion
        public static implicit operator T( ChangeDetector<T> changeDetector )
        {
            return changeDetector._lastValue;
        }

        public bool Update( T newValue )
        {
            bool changed = false;
            if ( !newValue.Equals( _lastValue ) )
            {
                changed = true;

                _lastValue = newValue;
            }

            return changed;
        }
    }
}

