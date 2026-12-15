using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace HamJet.Models.Support
{
    public class Quaternion : ModelItem, IEquatable<Quaternion>
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor(s)
        ///////////////////////////////////////////////////////////////////////
        public Quaternion( double qw, double qx, double qy, double qz )
        {
            this.Qw = qw;
            this.Qx = qx;
            this.Qy = qy;
            this.Qz = qz;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////

        public double Qw { get; private set; }
        public double Qx { get; private set; }
        public double Qy { get; private set; }
        public double Qz { get; private set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////

        public bool Equals( Quaternion quaternion )
        {
            bool equals = false;

            if ( ( this.Qw == quaternion.Qw ) &&
                 ( this.Qx == quaternion.Qx ) &&
                 ( this.Qy == quaternion.Qy ) &&
                 ( this.Qz == quaternion.Qz ) )
            {
                equals = true;
            }

            return equals;
        }

        public override int GetHashCode()
        {
            var hashCode = -14929602;

            hashCode = ( ( hashCode * -1521134295 ) + this.Qw.GetHashCode() );
            hashCode = ( ( hashCode * -1521134295 ) + this.Qx.GetHashCode() );
            hashCode = ( ( hashCode * -1521134295 ) + this.Qy.GetHashCode() );
            hashCode = ( ( hashCode * -1521134295 ) + this.Qz.GetHashCode() );

            return hashCode;
        }
    }
}
