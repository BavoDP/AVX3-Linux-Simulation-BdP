using System;
using System.Linq;
using System.Threading.Tasks;

using HamJet.Diagnostics.App;

namespace HamJet.MVVM.ViewModel
{
    public class ProcedureSelectorViewModel : SelectorViewModel
    {
        ///////////////////////////////////////////////////////////////////////
        // Constructor
        ///////////////////////////////////////////////////////////////////////
        public ProcedureSelectorViewModel( ProcedureCollectionViewModel procedureCollection )
        {
            this.ProcedureCollection = procedureCollection;

            this.IsVisible = true;

            this.AddSelectionHandlers();
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public ProcedureCollectionViewModel ProcedureCollection { get; set; }

        public ProcedureViewModel SelectedProcedure
        {
            get
            {
                if ( this.ProcedureIsSelected )
                {
                    return _selectedItem as ProcedureViewModel;
                }
                else
                {
                    return null;
                }
            }
        }

        public bool ProcedureIsSelected
        {
            get { return this.ItemIsSelected<ProcedureViewModel>(); }
        }

        public bool IsVisible { get; set; }

        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        public override void AddSelectionHandlers()
        {
            this.ProcedureCollection.ItemSelectedHandler -= this.OnItemSelected;
            this.ProcedureCollection.ItemSelectedHandler += this.OnItemSelected;
            this.ProcedureCollection.ItemDeselectedHandler -= this.OnItemDeselected;
            this.ProcedureCollection.ItemDeselectedHandler += this.OnItemDeselected;
        }

        public override void ClearSelectionHandlers()
        {
            this.ProcedureCollection.ItemSelectedHandler -= this.OnItemSelected;
            this.ProcedureCollection.ItemDeselectedHandler -= this.OnItemDeselected;
        }

        public void SelectFirst()
        {
            if ( this.ProcedureCollection.Count > 0 )
            {
                this.ProcedureCollection.Items.ElementAt( 0 ).IsSelected = true;
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // Private Routines
        ///////////////////////////////////////////////////////////////////////
        protected override bool IgnoreSelectItem( ItemViewModel item )
        {
            // Ignore disabled procedures
            var procedure = item as ProcedureViewModel;
            if ( ( procedure != null ) && ( procedure.IsEnabled == false ) )
            {
                return true;
            }
            else
            {
                return false;
            }
        }

        protected override bool SelectParent()
        {
            return false;
        }
        protected override string ItemTypeName( ItemViewModel item )
        {
            string typeName = item.GetType().BaseType.BaseType.Name;

            return typeName.Replace( "ViewModel", String.Empty );

        }

        protected override bool ClearSelectedItemIfNotSelectingParent()
        {
            return true;
        }

        protected override void DoSelectionAction( ItemViewModel item )
        {
            if ( item != null )
            {
                if ( item is ProcedureViewModel )
                {
                    var procedure = item as ProcedureViewModel;

                    this.SignalItemSelected( item );
                }
            }
        }

        protected override void DoDeselectionAction( ItemViewModel item )
        {
            if ( item != null )
            {
                if ( item is ProcedureViewModel )
                {
                    var procedure = item as ProcedureViewModel;

                    this.SignalItemDeselected( item );
                }
            }
        }
    }
}
