using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

using HamJet.Diagnostics.System;
using HamJet.Types.HJTypes;
using HamJet.Types.AVX3Types;
using HamJet.Models.Support;

namespace HamJet.Models.SystemModels.AVX3
{

    public interface IRetrievableSourceDiagnostic : IRetrievableDiagnostic
    {
        // Has to be a UInt16 not InstanceCode to allow serialization
        UInt16 Instance { get; set; }
    }
}
