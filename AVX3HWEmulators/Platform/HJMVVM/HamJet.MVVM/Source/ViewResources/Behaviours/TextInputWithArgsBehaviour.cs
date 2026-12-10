using Microsoft.Xaml.Behaviors;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Runtime.Versioning;
using System.Text;
using System.Threading.Tasks;
using System.Windows;
using System.Windows.Input;

namespace HamJet.MVVM.ViewResources
{
    public class TextInputWithArgsBehavior : Behavior<UIElement>
    {
        public ICommand TextInputCommand
        {
            get { return (ICommand)GetValue(TextInputCommandProperty); }
            set { SetValue(TextInputCommandProperty, value); }
        }

        public static readonly DependencyProperty TextInputCommandProperty =
            DependencyProperty.Register("TextInputCommand", typeof(ICommand), typeof(TextInputWithArgsBehavior), new UIPropertyMetadata(null));


        [SupportedOSPlatform("windows")]
        protected override void OnAttached()
        {
            AssociatedObject.TextInput += new TextCompositionEventHandler(AssociatedObjectTextInput);
            base.OnAttached();
        }

        [SupportedOSPlatform("windows")]
        protected override void OnDetaching()
        {
            AssociatedObject.TextInput -= new TextCompositionEventHandler(AssociatedObjectTextInput);
            base.OnDetaching();
        }

        private void AssociatedObjectTextInput(object sender, TextCompositionEventArgs e)
        {
            if (TextInputCommand != null)
            {
                TextInputCommand.Execute(e.Text);
            }
        }
    }
}
