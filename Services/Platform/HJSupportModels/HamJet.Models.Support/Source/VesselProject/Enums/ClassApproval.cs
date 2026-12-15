using System.ComponentModel;

namespace HamJet.Models.Support.VesselProjects
{
    // ClassApproval must be kept in sync with the ProjectLog.tblClassification table (values 1..18, as of N 2018)
    public enum ClassApproval
    {
        [Description( "ABS Certification" )]
        ABSCertification = 1,
        [Description( "ABS Design Approval Only" )]
        ABSDesignApprovalOnly = 2,
        [Description( "KRS Certification" )]
        KRSCertification = 3,
        [Description( "DNV Certification" )]
        DNVCertification = 4,
        [Description( "DNV Type Approval Only" )]
        DNVTypeApprovalOnly = 5,
        [Description( "BV Certification" )]
        BVCertification = 6,
        [Description( "BV Design Approval Only" )]
        BVDesignApprovalOnly = 7,
        [Description( "Lloyds Certification" )]
        LloydsCertification = 8,
        [Description( "Lloyds Pressure Test Only" )]
        LloydsPressureTestOnly = 9,
        [Description( "Lloyds Design Approval Only" )]
        LloydsDesignApprovalOnly = 10,
        [Description( "USCG FMEA HJ Certificate" )]
        USCGFMEAHJCertificate = 11,
        [Description( "N/A" )]
        NotApplicable = 12,
        [Description( "HamiltonJet QA Certificate" )]
        HamiltonJetQACertificate = 13,
        [Description( "Third Party Inspection" )]
        ThirdPartyInspection = 14,
        [Description( "NKK (Japan)" )]
        NKKJapan = 15,
        [Description( "CCS (China)" )]
        CCSChina = 16,
        [Description( "Gernamischer Lloyds" )]
        GernamischerLloyds = 17,
        [Description( "HamiltonJet Certificate Of Conformity" )]
        HamiltonJetCertificateOfConformity = 18
    }
}
