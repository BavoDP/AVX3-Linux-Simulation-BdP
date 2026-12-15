using System;

namespace HamJet.Models.SystemModels.AVX3
{
    public abstract class LayoutCondition
    {
        private Func<bool> _conditionIsMet;
        private Func<string> _generateMessage;

        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public LayoutCondition( Func<bool> conditionIsMet, Func<string> generateMessage )
        {
            _conditionIsMet = conditionIsMet;
            _generateMessage = generateMessage;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public bool IsMet => _conditionIsMet();

        public string Message => _generateMessage();
    }

    public class ProhibitedLayoutCondition : LayoutCondition
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public ProhibitedLayoutCondition( ProhibitedLayoutConditionType conditionType, Func<bool> conditionIsMet, Func<string> generateMessage )
            : base( conditionIsMet, generateMessage )
        {
            this.ConditionType = conditionType;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public ProhibitedLayoutConditionType ConditionType { get; set; }
    }

    public class RestrictedLayoutCondition : LayoutCondition
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public RestrictedLayoutCondition( RestrictedLayoutConditionType conditionType, Func<bool> conditionIsMet, Func<string> generateMessage )
            : base( conditionIsMet, generateMessage )
        {
            this.ConditionType = conditionType;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public RestrictedLayoutConditionType ConditionType { get; set; }

        public bool IsApproved { get; set; }

        public string Approver { get; set; }

        public DateTime ApprovalDate { get; set; }

        public string ApprovalJustification { get; set; }
    }
}

