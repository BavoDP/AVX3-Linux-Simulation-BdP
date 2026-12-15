using System;
using System.Collections;
using System.Collections.Generic;

using HamJet.Types.AVX3Types;

namespace HamJet.Models.SystemModels.AVX3.Diagnostics
{
    public class DiagnosticCollection : IEnumerable<DiagnosticCode>
    {

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public DiagnosticCollection(String name, String label, List<DiagnosticCode> items)
        {
            this.Name = name;
            this.Label = label;
            this.Items = items;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public List<DiagnosticCode> Items { get; private set; }

        public String Name { get; private set; }
        public String Label { get; private set; }

        public IEnumerator<DiagnosticCode> GetEnumerator()
        {
            return this.Items.GetEnumerator();
        }

        IEnumerator IEnumerable.GetEnumerator()
        {
            return this.GetEnumerator();
        }

    }
}
