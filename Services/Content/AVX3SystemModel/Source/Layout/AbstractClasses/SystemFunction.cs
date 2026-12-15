using System;
using System.Collections.Generic;
using System.Linq;
using System.Xml.Serialization;

using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{
    public abstract class SystemFunction : ModelItem
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public SystemFunction()
        {
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlElement()]
        public UnitReference ProviderReference { get; set; }

        // Derived classes should override this method (as required) and utilise the CollateReferences() helpers so that
        // ProviderReferences returns a distinct (i.e. each unit listed once only) IEnumerable of the providers (units) utilised
        // by that SystemFunction.
        [XmlIgnore]
        public virtual IEnumerable<UnitReference> ProviderReferences => ( this.ProviderReference == null ) ? Enumerable.Empty<UnitReference>()
                                                                                                           : new[] { this.ProviderReference };

    }

    public static class SystemFunctionHelpers
    {
        private static readonly UnitReferenceComparer _unitReferenceComparer = new UnitReferenceComparer();

        // These CollateReferences helpers provide a way of performing a Union on the UnitReferences used by providers in the SystemLayout
        // The Union method inherently performs the 'distinct' operation too ... so any duplicates are eliminated.
        public static IEnumerable<UnitReference> CollateReferences( this IEnumerable<UnitReference> first, SystemFunction second )
        {
            if ( second == null )
            {
                return first;
            }
            else
            {
                return first.Union( second.ProviderReferences, _unitReferenceComparer );
            }
        }

        public static IEnumerable<UnitReference> CollateReferences( this IEnumerable<UnitReference> first, IEnumerable<SystemFunction> second )
        {
            return first.Union( second.SelectMany( systemFunction => systemFunction.ProviderReferences ), _unitReferenceComparer );
        }

        public static IEnumerable<UnitReference> CollateReferences( this IEnumerable<UnitReference> first, IEnumerable<UnitReference> second )
        {
            return first.Union( second, _unitReferenceComparer );
        }
    }
}
