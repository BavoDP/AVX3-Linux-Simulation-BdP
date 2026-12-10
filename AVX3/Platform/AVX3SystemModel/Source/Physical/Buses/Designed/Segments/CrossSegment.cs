using System;
using System.Xml.Serialization;
using System.Collections.ObjectModel;

using HamJet.Models.Support;
using HamJet.Types.AVX3Types;
using System.Collections.Generic;
using System.Linq;

namespace HamJet.Models.SystemModels.AVX3
{
    public class CrossSegment : ModelItem
    {
        ////////////////////////////////////////////////////////////////////////
        // Constructor
        ////////////////////////////////////////////////////////////////////////
        public CrossSegment()
        {
            this.XIUs = new Collection<XIU>();
            this.FFCUs = new Collection<FFCU>();
            this.HWUs = new Collection<HWU>();
            this.HTUs = new Collection<HTU>();
            this.HJUs = new Collection<HJU>();
            this.HRIUs = new Collection<HRIU>();
            this.DLUs = new Collection<DLU>();
            this.SDUs = new Collection<SDU>();
            this.MBUs = new Collection<MBU>();
            this.ACUs = new Collection<ACU>();
            this.ESIUs = new Collection<ESIU>();
            this.XCIUs = new Collection<XCIU>();
            this.VDRIUs = new Collection<VDRIU>();
            this.SJUs = new Collection<SJU>();
            this.MJUs = new Collection<MJU>();
            this.SMJUs = new Collection<SMJU>();
            this.DMIUs = new Collection<DMIU>();
            this.BTCUs = new Collection<BTCU>();
        }

        ////////////////////////////////////////////////////////////////////////
        // Exposed Data
        ////////////////////////////////////////////////////////////////////////
        [XmlArray( "XIUs" )]
        [XmlArrayItem( "XIU" )]
        public Collection<XIU> XIUs { get; set; }

        [XmlArray( "FFCUs" )]
        [XmlArrayItem( "FFCU" )]
        public Collection<FFCU> FFCUs { get; set; }

        [XmlArray( "HWUs" )]
        [XmlArrayItem( "HWU" )]
        public Collection<HWU> HWUs { get; set; }

        [XmlArray( "HTUs" )]
        [XmlArrayItem( "HTU" )]
        public Collection<HTU> HTUs { get; set; }

        [XmlArray( "HJUs" )]
        [XmlArrayItem( "HJU" )]
        public Collection<HJU> HJUs { get; set; }

        [XmlArray( "HRIUs" )]
        [XmlArrayItem( "HRIU" )]
        public Collection<HRIU> HRIUs { get; set; }

        [XmlArray( "DLUs" )]
        [XmlArrayItem( "DLU" )]
        public Collection<DLU> DLUs { get; set; }

        [XmlArray( "SDUs" )]
        [XmlArrayItem( "SDU" )]
        public Collection<SDU> SDUs { get; set; }

        [XmlArray("MBUs")]
        [XmlArrayItem("MBU")]
        public Collection<MBU> MBUs { get; set; }

        [XmlArray( "ACUs" )]
        [XmlArrayItem( "ACU" )]
        public Collection<ACU> ACUs { get; set; }

        [XmlArray( "ESIUs" )]
        [XmlArrayItem( "ESIU" )]
        public Collection<ESIU> ESIUs { get; set; }

        [XmlArray( "XCIUs" )]
        [XmlArrayItem( "XCIU" )]
        public Collection<XCIU> XCIUs { get; set; }

        [XmlArray( "VDRIUs" )]
        [XmlArrayItem( "VDRIU" )]
        public Collection<VDRIU> VDRIUs { get; set; }

        [XmlArray( "SJUs" )]
        [XmlArrayItem( "SJU" )]
        public Collection<SJU> SJUs { get; set; }

        [XmlArray( "MJUs" )]
        [XmlArrayItem( "MJU" )]
        public Collection<MJU> MJUs { get; set; }

        [XmlArray( "SMJUs" )]
        [XmlArrayItem( "SMJU" )]
        public Collection<SMJU> SMJUs { get; set; }

        [XmlArray( "DMIUs" )]
        [XmlArrayItem( "DMIU" )]
        public Collection<DMIU> DMIUs { get; set; }

        [XmlArray( "BTCUs" )]
        [XmlArrayItem( "BTCU" )]
        public Collection<BTCU> BTCUs { get; set; }

        [XmlIgnore()]
        public IEnumerable<Unit> Units
        {
            get
            {
                return new IEnumerable<Unit>[]
                {
                    this.XIUs,
                    this.FFCUs,
                    this.HWUs,
                    this.HTUs,
                    this.HJUs,
                    this.HRIUs,
                    this.DLUs,
                    this.SDUs,
                    this.MBUs,
                    this.ACUs,
                    this.ESIUs,
                    this.XCIUs,
                    this.VDRIUs,
                    this.SJUs,
                    this.MJUs,
                    this.SMJUs,
                    this.DMIUs,
                    this.BTCUs
                }.SelectMany( unit=> unit );
            }
        }

        [XmlIgnore()]
        public int OperatingPositionUnitCount
        {
            get
            {
                int operatingPositionUnitCount = 0;

                operatingPositionUnitCount += this.DLUs.Count;
                operatingPositionUnitCount += this.HJUs.Count;
                operatingPositionUnitCount += this.HRIUs.Count;
                operatingPositionUnitCount += this.HTUs.Count;
                operatingPositionUnitCount += this.HWUs.Count;
                operatingPositionUnitCount += this.MBUs.Count;
                operatingPositionUnitCount += this.MJUs.Count;
                operatingPositionUnitCount += this.SMJUs.Count;
                operatingPositionUnitCount += this.SDUs.Count;
                operatingPositionUnitCount += this.SJUs.Count;

                return operatingPositionUnitCount;
            }
        }

        [XmlIgnore()]
        public int UnitCount => this.Units.Count();

        ////////////////////////////////////////////////////////////////////////
        // Public Routines
        ////////////////////////////////////////////////////////////////////////
        public bool AddUnit( Unit designedUnit, int position = -1 )
        {
            bool addOk = true;

            // Start added unit in position -1. After update it will
            // be in position 0.

            designedUnit.Position = position;

            if ( designedUnit is ACU acu )
            {
                this.ACUs.Add( acu );
            }
            else if ( designedUnit is BTCU btcu )
            {
                this.BTCUs.Add( btcu );
            }
            else if ( designedUnit is DLU dlu )
            {
                this.DLUs.Add( dlu );
            }
            else if ( designedUnit is FFCU ffcu )
            {
                this.FFCUs.Add( ffcu );
            }
            else if ( designedUnit is HJU hju )
            {
                this.HJUs.Add( hju );
            }
            else if ( designedUnit is HRIU hriu  )
            {
                this.HRIUs.Add( hriu );
            }
            else if ( designedUnit is HTU htu )
            {
                this.HTUs.Add( htu );
            }
            else if ( designedUnit is HWU hwu )
            {
                this.HWUs.Add( hwu );
            }
            else if ( designedUnit is MBU mbu )
            {
                this.MBUs.Add( mbu );
            }
            else if ( designedUnit is MJU mju )
            {
                this.MJUs.Add( mju );
            }
            else if ( designedUnit is SMJU smju )
            {
                this.SMJUs.Add( smju );
            }
            else if ( designedUnit is SDU sdu )
            {
                this.SDUs.Add( sdu );
            }
            else if ( designedUnit is ESIU esiu )
            {
                this.ESIUs.Add( esiu );
            }
            else if ( designedUnit is SJU sju )
            {
                this.SJUs.Add( sju );
            }
            else if ( designedUnit is XCIU xciu )
            {
                this.XCIUs.Add( xciu );
            }
            else if ( designedUnit is XIU xiu )
            {
                this.XIUs.Add( xiu );
            }
            else if ( designedUnit is VDRIU vdriu )
            {
                this.VDRIUs.Add( vdriu );
            }
            else if ( designedUnit is DMIU dmiu )
            {
                this.DMIUs.Add( dmiu );
            }
            else
            {
                addOk = false;
            }

            if ( ( addOk ) && ( position == -1 ) )
            {
                this.UpdateUnitPositionsAfterAdd( this.Units );
            }

            return addOk;
        }

        public bool RemoveUnit( Unit unit )
        {
            bool removeOk = true;

            if ( unit is ACU acu )
            {
                removeOk = this.ACUs.Remove( acu );
            }
            else if ( unit is BTCU btcu )
            {
                removeOk = this.BTCUs.Remove( btcu );
            }
            else if ( unit is DLU dlu )
            {
                removeOk = this.DLUs.Remove( dlu );
            }
            else if ( unit is FFCU ffcu )
            {
                removeOk = this.FFCUs.Remove( ffcu );
            }
            else if ( unit is HJU hju )
            {
                removeOk = this.HJUs.Remove( hju );
            }
            else if ( unit is HRIU hriu )
            {
                removeOk = this.HRIUs.Remove( hriu );
            }
            else if ( unit is HTU htu )
            {
                removeOk = this.HTUs.Remove( htu );
            }
            else if ( unit is HWU hwu )
            {
                removeOk = this.HWUs.Remove( hwu );
            }
            else if ( unit is MBU mbu )
            {
                removeOk = this.MBUs.Remove( mbu );
            }
            else if ( unit is MJU mju )
            {
                removeOk = this.MJUs.Remove( mju );
            }
            else if ( unit is SMJU smju )
            {
                removeOk = this.SMJUs.Remove( smju );
            }
            else if ( unit is SDU sdu )
            {
                removeOk = this.SDUs.Remove( sdu );
            }
            else if ( unit is ESIU esiu )
            {
                removeOk = this.ESIUs.Remove( esiu );
            }
            else if ( unit is SJU sju )
            {
                removeOk = this.SJUs.Remove( sju );
            }
            else if ( unit is XCIU xciu )
            {
                removeOk = this.XCIUs.Remove( xciu );
            }
            else if ( unit is XIU xiu )
            {
                removeOk = this.XIUs.Remove( xiu );
            }
            else if ( unit is VDRIU vdriu )
            {
                removeOk = this.VDRIUs.Remove( vdriu );
            }
            else if ( unit is DMIU dmiu )
            {
                removeOk = this.DMIUs.Remove( dmiu );
            }
            else
            {
                removeOk = false;
            }

            if ( removeOk )
            {
                this.UpdateUnitPositionsAfterRemove( unit.Position, this.Units );
            }

            return removeOk;
        }

        public void Clear()
        {
            this.ACUs.Clear();
            this.BTCUs.Clear();
            this.DLUs.Clear();
            this.FFCUs.Clear();
            this.HJUs.Clear();
            this.HTUs.Clear();
            this.HWUs.Clear();
            this.HRIUs.Clear();
            this.MBUs.Clear();
            this.MJUs.Clear();
            this.SMJUs.Clear();
            this.SDUs.Clear();
            this.SJUs.Clear();
            this.VDRIUs.Clear();
            this.XCIUs.Clear();
            this.XIUs.Clear();
            this.ESIUs.Clear();
            this.DMIUs.Clear();
        }

        ////////////////////////////////////////////////////////////////////////
        // Private Routines
        ////////////////////////////////////////////////////////////////////////
        private void UpdateUnitPositionsAfterAdd( IEnumerable<Unit> units )
        {
            foreach ( Unit designedUnit in units )
            {
                designedUnit.Position += 1;
            }
        }

        private void UpdateUnitPositionsAfterRemove( int removedUnitPosition, IEnumerable<Unit> units )
        {
            foreach ( Unit designedUnit in units )
            {
                // Move units above the removed unit down by one place
                if ( designedUnit.Position > removedUnitPosition )
                {
                    designedUnit.Position -= 1;
                }
            }
        }
    }
}

