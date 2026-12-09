using System.Windows;
using System.Windows.Controls;
using System.Windows.Input;
using System.Windows.Media;

namespace HamJet.MVVM.Source.ViewResources
{
    // This class adds a ToggleSelection propery to a ListBox (via an attached property)
    // A listbox item can then be de-selected with a click (where normal operation requires ctrl-click)
    // To use:
    // <ListBox viewResources:ListBoxExtensions.ToggleSelection="True" ...
    public static class ListBoxExtensions
    {
        private static DependencyProperty ToggleSelectionProperty
            = DependencyProperty.RegisterAttached( "ToggleSelection",
                                                   typeof( bool ),
                                                   typeof( ListBox ),
                                                   new PropertyMetadata( false,
                                                                         new PropertyChangedCallback(HandleToggleSelectionChanged)) );
        public static bool GetToggleSelection( DependencyObject obj ) => (bool) obj.GetValue( ToggleSelectionProperty );
        public static void SetToggleSelection( DependencyObject obj, bool shouldToggle ) => obj.SetValue( ToggleSelectionProperty, shouldToggle );

        private static void HandleToggleSelectionChanged( DependencyObject sender, DependencyPropertyChangedEventArgs e )
        {
            if ( sender is ListBox listBoxObj )
            {
                bool shouldToggle = GetToggleSelection( sender );
                if ( shouldToggle )
                {
                    listBoxObj.PreviewMouseLeftButtonDown += ToggleListBox_OnPreviewMouseLeftButtonDown;
                }
                else
                {
                    listBoxObj.PreviewMouseLeftButtonDown -= ToggleListBox_OnPreviewMouseLeftButtonDown;
                }
            }
        }

        private static void ToggleListBox_OnPreviewMouseLeftButtonDown( object sender, MouseButtonEventArgs e )
        {
            var item = ( (DependencyObject) e.OriginalSource ).GetParent<ListBoxItem>();
            if ( item != null && item.IsSelected )
            {
                item.IsSelected = false;
                e.Handled = true;
            }
        }

        // PENDING: Create a VisualTreeHelper class and move this extension method there
        // Fetch the parent (in the VisualTree hierachry) of the specified type
        public static T GetParent<T>( this DependencyObject child ) where T : DependencyObject
        {
            // get parent item
            DependencyObject parentObject = VisualTreeHelper.GetParent( child );

            if ( parentObject == null )
            {  // we've reached the end of the tree
                return null;
            }

            if ( parentObject is T parent )
            {
                // We've found the type we're looking for
                return parent;
            }
            else
            {   // look further down the rabbit hole ...
                return GetParent<T>( parentObject );
            }
        }
    }
}
