using System;
using System.Collections.Generic;

using HamJet.Diagnostics.App;

namespace HamJet.SystemAccess.AVX3.NetworkAccess
{
    public class PGFieldList : List<PGField>
    {
        private readonly bool _Trace = false;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public PGFieldList()
            : base()
        {
        }

        public PGFieldList( IEnumerable<PGField> collection ) : base( collection )
        {}

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public new void Add( PGField pgField )
        {
            if ( pgField is PGValueField )
            {
                var valueField = pgField as PGValueField;

                if ( _Trace )
                {
                    Record.Detail( String.Format( "Name={0} Value={1} Position={2} Width={3}",
                                              valueField.Name, valueField.Value, valueField.Position, valueField.Width ),
                                   "FieldList" );
                }
            }

            base.Add( pgField );
        }
    }
}
