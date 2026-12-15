using System;
using System.Xml;
using System.IO;
using System.Text.RegularExpressions;

using HamJet.Diagnostics.App;
using System.Linq;

namespace HamJet.Data.Utilities
{
    public static class XmlHelpers
    {
        ///////////////////////////////////////////////////////////////////////
        // Document Operations
        ///////////////////////////////////////////////////////////////////////
        public static XmlDocument LoadXmlDocument( string filePathAndName )
        {
            try
            {
                using ( XmlReader xmlReader = XmlReader.Create( filePathAndName ) )
                {
                    var xmlDoc = new XmlDocument();
                    xmlDoc.Load( xmlReader );
                    return xmlDoc;
                }
            }
            catch ( Exception e )
            {
                Record.Error( $"Unable to load {filePathAndName}", "LoadXML" );
                Record.Exception( e );
                return null;
            }
        }

        public static void SaveXmlDocument( XmlDocument xmlDoc, string filePathAndName )
        {
            try
            {
                var settings = new XmlWriterSettings()
                {
                    Indent = true
                };

                using ( XmlWriter xmlWriter = XmlWriter.Create( filePathAndName, settings ) )
                {
                    xmlDoc.WriteTo( xmlWriter );
                }
            }
            catch ( Exception e )
            {
                throw new AggregateException( $"Exception whilst saving {filePathAndName}", e );
            }
        }

        ///////////////////////////////////////////////////////////////////////
        // XML Operations - using dotted path format
        ///////////////////////////////////////////////////////////////////////

        public static void DeleteElement( XmlNode context, string nameOfElementToDelete )
        {
            if ( context != null )
            {
                foreach ( XmlNode candidateNode in context.ChildNodes )
                {
                    if ( candidateNode.Name == nameOfElementToDelete )
                    {
                        context.RemoveChild( candidateNode );
                        break;
                    }
                }
            }
        }

        public static void ReplaceElementValueAttribute( XmlNode context, string nameOfElement, string oldValue, string newValue )
        {
            if ( context != null )
            {
                foreach ( XmlNode childNode in context.ChildNodes )
                {
                    if ( childNode.Name == nameOfElement )
                    {
                        if ( childNode is XmlElement dataValueElement )
                        {
                            foreach ( XmlAttribute attribute in childNode.Attributes )
                            {
                                if ( ( attribute.Name == "Value") &&
                                     ( attribute.Value == oldValue ) )
                                {
                                    dataValueElement.SetAttribute( "IsDefault", "false" );
                                    dataValueElement.SetAttribute( "Value", newValue );
                                    break;
                                }
                            }
                            break;
                        }
                    }
                }
            }
        }

        public static XmlNode GetContext( XmlDocument document, string path )
        {
            return GetContext( document, null, path );
        }

        public static XmlNode GetContext( XmlDocument document, XmlNode context, string path )
        {
            string[] pathItems = path.Split( '.' );

            foreach ( string pathItem in pathItems )
            {
                if ( context == null )
                {
                    context = document.DocumentElement.SelectSingleNode( pathItem );
                }
                else
                {
                    context = context.SelectSingleNode( pathItem );
                }
            }

            return context;
        }

        public static XmlNode GetRelativeContext( XmlNode context, string relativePath )
        {
            string[] pathItems = relativePath.Split( '.' );

            foreach ( string pathItem in pathItems )
            {
                context = context.SelectSingleNode( pathItem );

                if ( context == null )
                {
                    break;
                }
            }

            return context;
        }

        ///////////////////////////////////////////////////////////////////////
        // XPath operations
        ///////////////////////////////////////////////////////////////////////
        // XPath is a convenient way to select nodes and attributes in XML documents.
        // Some quick reminders (see https://www.w3schools.com/xml/xpath_syntax.asp)
        //    nodename  Selects all nodes with the name "nodename"
        //    /         Selects from the root node
        //    //        Selects nodes in the document from the current node that match
        //              the selection no matter where they are
        //    @         Selects attributes
        //    []        filters nodes by the containing element or attribute expression
        // Examples:
        //    //title[@lang]                        Selects all title nodes that
        //                                          have a lang attribute
        //    //title[@lang='en']                   Selects all title nodes that
        //                                          have a lang attribute of 'en'
        //    /bookstore/book[price>35.00]/@title   Select book title attributes for books that:
        //                                          - are children of the root bookstore node, and
        //                                          - have a price element > 35

        public static XmlElement AddElement( this XmlDocument xmlDocument, string elementName )
        {
            var element = xmlDocument.CreateElement( elementName );
            xmlDocument.AppendChild( element );
            return element;
        }

        public static XmlElement AddElement( this XmlElement xmlElement, string elementName )
        {
            var xmlDocument = xmlElement.OwnerDocument;
            var element = xmlDocument.CreateElement( elementName );
            xmlElement.AppendChild( element );
            return element;
        }

        public static XmlElement AddAttribute( this XmlElement xmlElement, string attributeName, string attributeValue )
        {
            xmlElement.SetAttribute( attributeName, attributeValue );
            return xmlElement;
        }

        public static XmlElement AddAttribute( this XmlElement xmlElement, string attributeName, bool attributeValue )
        {
            xmlElement.SetAttribute( attributeName, attributeValue ? "true" : "false" );
            return xmlElement;
        }

        public static void RenameElements( this XmlDocument xmlDocument, string xpathElementSelector, string newElementName )
        {
            var affectedElements = xmlDocument.SelectNodes( xpathElementSelector )
                                              .OfType<XmlElement>();
            foreach ( var oldElement in affectedElements )
            {
                // Create a new Element, with the new name, ...
                XmlElement newElement = xmlDocument.CreateElement( newElementName );

                // ... copy each child element to it ...
                foreach ( XmlNode childNode in oldElement.ChildNodes )
                {
                    newElement.AppendChild( childNode.CloneNode( true ) );
                }

                // ... and copy each attribute to it
                foreach ( XmlAttribute attribute in oldElement.Attributes )
                {
                    newElement.SetAttribute( attribute.LocalName, attribute.Value );
                }

                // Finally, replace oldElement with newElement in our document
                var parent = oldElement.ParentNode;
                parent.RemoveChild( oldElement );
                parent.AppendChild( newElement );
            }
        }

        // Move and Rename the xpathElementSelector elements to a new location specified by newXpathLocation
        // newXpathLocation can be an absolute xpath location (i.e. begins with '/') or relative to the
        // selected element's _parent_ location (i.e. '..' will move up one element in hierarchy, and '../..' will move
        // up two). 'ancestor' and other Axis selectors are also usable
        // Any elements specified in the newXpathLocation that don't currently exist, will be created.
        public static void RelocateElements( this XmlDocument xmlDocument, string xpathElementSelector, string newXpathLocation )
        {
            if ( newXpathLocation.Contains("//") )
            {
                throw new NotSupportedException( $"// not supported in {nameof(newXpathLocation)} - you must uniquely specify the new location" );
            }

            var affectedElements = xmlDocument.SelectNodes( xpathElementSelector )
                                              .OfType<XmlElement>();
            foreach ( var oldElement in affectedElements )
            {
                // Remove element from existing location
                var parent = oldElement.ParentNode;
                parent.RemoveChild( oldElement );

                string[] pathItems = newXpathLocation.Split( '/' );

                // Find/create our new location ...
                XmlNode newNode = parent;
                foreach ( string pathItem in pathItems )
                {
                    if ( string.IsNullOrEmpty( pathItem ) )
                    {
                        // Root specified
                        newNode = oldElement.OwnerDocument;
                    }
                    else if ( newNode.SelectSingleNode( pathItem ) is XmlElement newContext )
                    {
                        newNode = newContext;
                    }
                    else
                    {
                        var createdElement = xmlDocument.CreateElement( pathItem );
                        newNode = newNode.AppendChild( createdElement );
                    }
                }

                // ... copy each child element to it ...
                foreach ( XmlNode childNode in oldElement.ChildNodes )
                {
                    newNode.AppendChild( childNode.CloneNode( true ) );
                }

                // ... and copy each attribute to it
                // Note that when newNode is the OwnerDocument (XmlDocument) we can't (and don't) copy attributes to it
                if ( newNode is XmlElement newElement )
                {
                    foreach ( XmlAttribute attribute in oldElement.Attributes )
                    {
                        newElement.SetAttribute( attribute.LocalName, attribute.Value );
                    }
                }
            }
        }

        public static void RemoveElements( this XmlDocument xmlDocument, string xpathElementSelector )
        {
            var affectedElements = xmlDocument.SelectNodes( xpathElementSelector )
                                              .OfType<XmlElement>();
            foreach ( var node in affectedElements )
            {
                node.ParentNode.RemoveChild( node );
            }
        }

        public static void RemoveAttributes( this XmlDocument doc, string xpathAttributeSelector )
        {
            var affectedAttributes = doc.SelectNodes( xpathAttributeSelector )
                                        .OfType<XmlAttribute>();
            foreach ( var attribute in affectedAttributes )
            {
                attribute.OwnerElement.Attributes.Remove( attribute );
            }
        }

        public static void RemoveComments( this XmlDocument doc )
        {
            var commentNodes = doc.SelectNodes( "//comment()" )
                                  .OfType<XmlComment>();
            foreach ( var comment in commentNodes )
            {
                comment.ParentNode.RemoveChild( comment );
            }
        }

        public static void ReplaceAttributeValues( this XmlDocument xmlDocument, string xpathAttributeSelector, string newAttributeValue )
        {
            var affectedAttributes = xmlDocument.SelectNodes( xpathAttributeSelector )
                                                .OfType<XmlAttribute>();
            foreach ( var attribute in affectedAttributes )
            {
                attribute.Value = newAttributeValue;
            }
        }

        public static XmlElement InsertNewElementAfter( XmlDocument doc,
                                                        XmlElement parentElement,
                                                        XmlElement targetElement,
                                                        string newElementName,
                                                        string newElementValue )
        {
            XmlElement newElement = doc.CreateElement( newElementName );
            
            if ( !string.IsNullOrEmpty( newElementValue ) )
            {
                newElement.InnerText = newElementValue;
            }

            parentElement.InsertAfter( newElement, targetElement );

            return newElement;
        }
    }
}