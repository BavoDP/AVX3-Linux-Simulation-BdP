using System;

namespace HamJet.Data.NodeRecords.AVX3.Base
{
    public class ParameterTypeMismatchException : Exception
    {
        public ParameterTypeMismatchException()
        {
        }

        public ParameterTypeMismatchException( string message )
            : base( message )
        {
        }

        public ParameterTypeMismatchException( string message, Exception inner )
            : base( message, inner )
        {
        }
    }
}
