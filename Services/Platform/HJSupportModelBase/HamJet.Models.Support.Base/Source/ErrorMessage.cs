using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace HamJet.Models.Support
{
    public class ErrorMessage
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public ErrorMessage( string text )
        {
            this.Text = text;
        }

        public ErrorMessage( string identifier, string text )
        {
            this.Identifier = identifier;
            this.Text = text;
        }

        public ErrorMessage( string identifier, string text, IEnumerable<ErrorMessage> errors )
        {
            this.Identifier = identifier;
            this.Text = text;
            this.ErrorMessages.AddRange( errors );
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        public string Identifier { get; private set; }

        public string Text { get; private set; }

        public List<ErrorMessage> ErrorMessages { get; } = new List<ErrorMessage>();

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////

        public void AddError( string text )
        {
            this.ErrorMessages.Add( new ErrorMessage( text ) );
        }

        public void AddError( string identifier, string text )
        {
            this.ErrorMessages.Add( new ErrorMessage( identifier, text ) );
        }

        public void AddErrors( IEnumerable<ErrorMessage> errors )
        {
            this.ErrorMessages.AddRange( errors );
        }

        public override string ToString()
        {
            var result = new StringBuilder();

            result.AppendLine( ( this.Identifier != null ) ? $"{this.Identifier} : {this.Text}" : this.Text );

            foreach ( var errorMessage in this.ErrorMessages )
            {
                result.Append( $"      {errorMessage.ToString()}" );
            }

            return result.ToString();
        }
    }
}
