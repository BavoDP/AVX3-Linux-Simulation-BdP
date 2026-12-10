using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace HamJet.Models.Support
{
    public class ValidationResult
    {
        private List<string> _summaryErrors = new List<string>();
        private List<string> _detailedErrors = new List<string>();

        public IList<string> SummaryErrors => _summaryErrors;
        public IList<string> DetailedErrors => _detailedErrors;

        // Add the error to the SummaryErrors list if the check is false
        // Returns the check value
        public bool CheckCondition( bool check, string summaryMessage, string detailMessage = null )
        {
            if ( !check )
            {
                RecordError( summaryMessage, detailMessage );
            }

            return check;
        }

        public void RecordError( string summaryMessage, string detailMessage = null )
        {
            if ( !_summaryErrors.Contains( summaryMessage ) )
            {
                _summaryErrors.Add( summaryMessage );
            }
            if ( !string.IsNullOrEmpty( detailMessage ) &&
                 !DetailedErrors.Contains( detailMessage ) )
            {
                _detailedErrors.Add( detailMessage );
            }
        }

        public void AddRange( ValidationResult other )
        {
            _summaryErrors.AddRange( other.SummaryErrors );
            _detailedErrors.AddRange( other.DetailedErrors );
        }
    }
}
