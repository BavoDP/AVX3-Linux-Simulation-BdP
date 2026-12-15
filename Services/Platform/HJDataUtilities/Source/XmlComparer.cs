using System.Collections.Generic;
using System.Xml;

namespace HamJet.Data.Utilities
{
    public static class XmlComparer
    {
        public static bool XmlEquivalent(XmlDocument doc1, XmlDocument doc2)
        {
            return CompareNodes(doc1.DocumentElement, doc2.DocumentElement);
        }

        public static bool XmlEquivalent( string file1, string file2 )
        {
            XmlDocument doc1 = LoadNormalized( file1 );
            XmlDocument doc2 = LoadNormalized( file2 );
            return XmlEquivalent( doc1, doc2 );
        }

        private static XmlDocument LoadNormalized( string path )
        {
            var doc = new XmlDocument
            {
                PreserveWhitespace = false
            };
            doc.Load( path );
            return doc;
        }

        private static bool CompareNodes( XmlNode a, XmlNode b )
        {
            if ( a == null || b == null )
            {
                return a == b;
            }
            if ( a.Name != b.Name )
            {
                return false;
            }
            if ( a.InnerText.Trim() != b.InnerText.Trim() )
            {
                return false;
            }
            // compare attributes ignoring order
            if ( !CompareAttributes( a, b ) )
            {
                return false;
            }
            // compare children
            var aChildren = GetChildElements( a );
            var bChildren = GetChildElements( b );
            if ( aChildren.Count != bChildren.Count )
            {
                return false;
            }
            for ( int i = 0; i < aChildren.Count; i++ )
            {
                if ( !CompareNodes( aChildren[i], bChildren[i] ) )
                {
                    return false;
                }
            }
            return true;
        }

        private static bool CompareAttributes( XmlNode a, XmlNode b )
        {
            if ( a.Attributes == null && b.Attributes == null )
            {
                return true;
            }
            if ( a.Attributes?.Count != b.Attributes?.Count )
            {
                return false;
            }
            var dictA = new Dictionary<string, string>();
            foreach ( XmlAttribute att in a.Attributes )
            {
                dictA[att.Name] = att.Value;
            }
            foreach ( XmlAttribute att in b.Attributes )
            {
                if ( !dictA.TryGetValue( att.Name, out var val ) )
                {
                    return false;
                }
                if ( val != att.Value )
                {
                    return false;
                }
            }
            return true;
        }

        private static List<XmlElement> GetChildElements( XmlNode node )
        {
            var children = new List<XmlElement>();
            foreach ( XmlNode n in node.ChildNodes )
            {
                if ( n.NodeType == XmlNodeType.Element )
                {
                    children.Add( (XmlElement)n );
                }
            }
            return children;
        }
    }

}
