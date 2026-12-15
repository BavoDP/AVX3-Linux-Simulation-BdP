using System;
using System.Xml.Serialization;

namespace HamJet.Models.Support
{

    public abstract class FileSummary : ObservableModelItem
    {
        protected string _repositoryPath;

        private static int _nextIndex = 0;

        public FileSummary( string repositoryPath, string fileName )
        {
            _repositoryPath = repositoryPath;

            this.FileName = fileName;

            this.CreationIndex = _nextIndex++;
        }

        [XmlIgnore()]
        public int CreationIndex { get; private set; }

        public string FileName { get; set; }
    }
}
