using System.Windows;
using System.Windows.Media;

namespace HamJet.MVVM.HelperClasses
{
    public static class CodeBehindHelpers
    {

        /// <summary>
        /// Copilot-generated helper method to find a child control by name and type in the visual tree
        /// </summary>
        /// <typeparam name="T">The type of the control we are hunting : eg FindChild<ListBox></typeparam>
        /// <param name="parent">The tippy-top of the tree we want to traverse - probably 'Application.Current.MainWindow'</param>
        /// <param name="childName"> The assigned name of the control we are hunting for, in the .xaml file eg,
        ///                          <ListBox Name="BoxWithAListInIt"> </param>
        /// <returns>The T we're hunting, or null if it wasn't found</returns>
        public static T FindChild<T>( DependencyObject parent, string childName )
            where T : DependencyObject
        {
            if ( ( parent == null ) || string.IsNullOrEmpty( childName ) )
            {
                return null;
            }

            T foundChild = null;

            int childrenCount = VisualTreeHelper.GetChildrenCount( parent );

            for ( int i = 0; i < childrenCount; i++ )
            {
                var child = VisualTreeHelper.GetChild( parent, i );

                // If the child is not of the requested type, recurse
                if ( !( child is T target ) )
                {
                    foundChild = FindChild<T>( child, childName );

                    if ( foundChild != null )
                    {
                        break;
                    }
                }
                else
                {
                    if ( ( child is FrameworkElement frameworkElement ) &&
                         ( frameworkElement.Name == childName ) )
                    {
                        foundChild = target;
                        break;
                    }

                    // Name didn't match - keep searching deeper
                    foundChild = FindChild<T>( child, childName );

                    if ( foundChild != null )
                    {
                        break;
                    }
                }
            }

            return foundChild;
        }
    }
}
