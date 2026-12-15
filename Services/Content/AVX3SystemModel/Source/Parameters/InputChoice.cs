using System;

namespace HamJet.Models.SystemModels.AVX3
{
    public class InputChoice
    {
        private string _label;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public InputChoice( string value, string label, string filter="" )
        {
            _label = label;

            this.Value = value;
            this.Filter = filter;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public string Value { get; }

        public string Filter { get; }

        public string Label => ( string.IsNullOrEmpty( _label ) ? this.Value : _label );
    }
}
