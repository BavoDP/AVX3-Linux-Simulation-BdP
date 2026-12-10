using Microsoft.Win32;

namespace HamJet.MVVM.ViewModel
{
    public class SaveFieViewModel : BaseViewModel
    {

        private string _selectedPath;
        private string _initialDirectory;
        private string _filter;
        private bool _pathIsSelected = false;

        ///////////////////////////////////////////////////////////////////////
        // Constructors
        ///////////////////////////////////////////////////////////////////////
        public SaveFieViewModel( string initialDirectory = "", string filter="" )
        {
            _initialDirectory = initialDirectory;
            _filter = filter;
            _pathIsSelected = false;
        }

        ///////////////////////////////////////////////////////////////////////
        // Exposed Data
        ///////////////////////////////////////////////////////////////////////
        public string SelectedPath
        {
            get
            {
                if ( ! _pathIsSelected )
                {
                    this.ExecuteSaveFileDialog();
                }
                return _selectedPath;
            }

            private set
            {
                _selectedPath = value;
                SignalPropertyChanged( nameof( this.SelectedPath ) );
            }
        }


        ///////////////////////////////////////////////////////////////////////
        // Public Routines
        ///////////////////////////////////////////////////////////////////////
        private void ExecuteSaveFileDialog()
        {
            var dialog = new SaveFileDialog{ InitialDirectory = _initialDirectory, Filter = _filter };
            if ( dialog.ShowDialog() ?? false)
            {
                _pathIsSelected = true;
                this.SelectedPath = dialog.FileName;
            }
        }
    }
}
