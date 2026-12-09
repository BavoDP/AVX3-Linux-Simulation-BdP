"""A simple XML to Python class binding where the schema is specificed in Python.

For example, to parse the following XML::
 <protocol>
   <pgn name="Foo" id="345">
      <description>My description</description>
   </pgn>
   <pgn .../>
   <pgn .../>
   ...

where 'description' is optional, use::
 class PGN(Node):
     name = String()
     id = Integer()
     description = Value('')

 class Protocol(Node):
    pgns = List(PGN)
"""
import sys
import re

from lxml import etree


def flatten(klass):
    """Flattens the class heirachy to pull attributes from parent
    classes.
    """
    ret = {}

    for base in klass.__bases__:
        ret.update(flatten(base))

    ret.update(klass.__dict__)
    return ret

class ModelValidationException(Exception):
        """ This exception may be raised where the xml is
            determined to not fit the requirements of the model.
        """
        def __init__(self, value):
            self.value = value
        def __str__(self):
            return repr(self.value)

class Primitive(object):
    """A primitive type that is stored in an attribute"""
    def __init__(self, default = None):
        """Marks an attribute.  If default is supplied then it will be
        used if the attribute is missing.  Otherwise the attribute is
        required.
        """
        self._default = default

    def _parse(self, parent, name, value):
        """Parses the string and returns the parsed type."""
        if value != None:
            return self._eval(value)
        elif self._default != None:
            return self._default
        else:
            parent._error("Required attribute '%s' is missing" % name)

class String(Primitive):
    """A string attribute"""
    def _eval(self, value) -> str:
        return value.replace('&amp;', '&').replace('&lt;', '<')

    def __str__(self) -> str:
        return super().__str__()

class Integer(Primitive):
    """A integer attribute.  May be in base 2, 8, 10 or 16 using the
    standard 0b0101, 0o1234, 1234, 0x1234 forms.

    >>> p = Integer()
    >>> p._eval('123')
    123
    >>> p._eval('-456')
    -456
    >>> p._eval('0xbeef')
    48879
    >>> p._eval('0b101010')
    42
    >>> p._eval('0o52')
    42
    """
    def _eval(self, value):
        return int(value, 0)

class OptionalInteger(Integer):
    def _parse(self, parent, name, value):
        if value == None:
            return value
        else:
            return super(OptionalInteger, self)._parse(parent,name,value)

class Float(Primitive):
    """A floating point attribute.

    >>> p = Float()
    >>> p._eval('123')
    123.0
    >>> p._eval('-456')
    -456.0
    >>> p._eval('0.5')
    0.5
    >>> p._eval('1.05')
    1.05
    """
    def _eval(self, value):
        return float(value)

class OptionalFloat(Float):
    def _parse(self,parent,name,value):
        if value == None:
            return value
        else:
            return super(OptionalFloat, self)._parse(parent,name,value)

class DottedInteger(Primitive):
    """A fractional attribute returned as 2 integers -
    the Whole Number part and the Fractional Number part
    NOTE: Any leading zeros in the Fractional part are LOST! 40.04 -> (40, 4)
    NOTE: Any trailing zeros in the Fractional part are USED! 40.40 -> (40, 40)

    >>> p = DottedInteger()
    >>> p._eval('3.4')
    (3, 4)
    >>> p._eval('0.1')
    (0, 1)
    >>> p._eval('7')
    (7, 0)
    >>> p._eval('.7')
    (0, 7)
    >>> p._eval('7.')
    (7, 0)
    >>> p._eval('3.145')
    (3, 145)
    >>> p._eval('.')
    (0, 0)
    >>> p._eval('40.04')
    (40, 4)
    >>> p._eval('40.40')
    (40, 40)
    """
    def _eval(self, value):
        vals = value.split('.')
        if len(vals) > 2:
            raise ValueError("Too many decimal points in DottedInteger")
        if len(vals) == 2:
            whole, fract = vals
        else:
            whole, fract = vals[0], 0
        if whole == '':
            whole = 0
        if fract == '':
            fract = 0
        return int(whole), int(fract)

class OptionalDottedInteger(DottedInteger):
    def _parse(self,parent,name,value):
        if value == None:
            return value
        else:
            return super(OptionalDottedInteger, self)._parse(parent,name,value)

class DottedAlphanumeric(Primitive):
    """A fractional attribute returned as 2 strings -
    the Whole part and the Fractional part

    >>> p = DottedAlphanumeric()
    >>> p._eval('A.B')
    ('A', 'B')
    >>> p._eval('abc.xyz')
    ('abc', 'xyz')
    >>> p._eval('3.4')
    ('3', '4')
    >>> p._eval('0.1')
    ('0', '1')
    >>> p._eval('7')
    ('7', '0')
    >>> p._eval('.7')
    ('0', '7')
    >>> p._eval('7.')
    ('7', '0')
    >>> p._eval('3.145')
    ('3', '145')
    >>> p._eval('.')
    ('0', '0')
    >>> p._eval('40.04')
    ('40', '04')
    >>> p._eval('40.40')
    ('40', '40')
    """
    def _eval(self, value):
        vals = value.split('.')
        if len(vals) > 2:
            raise ValueError("Too many decimal points in DottedAlphanumeric")
        if len(vals) == 2:
            whole, fract = vals
        else:
            whole, fract = vals[0], '0'
        if whole == '':
            whole = '0'
        if fract == '':
            fract = '0'
        if not whole.isalnum() or not fract.isalnum():
            raise ValueError("Value is not alphanumeric")
        return whole, fract

class Boolean(Primitive):
    """A boolean value attribute. May be '1', 'true', 'True', or 'TRUE' for True; or
       '0', 'false', 'False', or 'FALSE' for False.

    >>> p = Boolean()
    >>> p._eval('1')
    True
    >>> p._eval('true')
    True
    >>> p._eval('True')
    True
    >>> p._eval('0')
    False
    >>> p._eval('false')
    False
    >>> p._eval('False')
    False
    >>> p._eval('y')
    Traceback (most recent call last):
        ...
    ValueError: Invalid boolean value 'y'
    >>> p._eval('n')
    Traceback (most recent call last):
        ...
    ValueError: Invalid boolean value 'n'
    """
    def _eval(self, value):
        # Accept all Boolean expressions for the languages we use:
        #   'TRUE'/'FALSE' = C
        #   'true'/'false' = C++/C#
        #   'True'/'False' = Python
        if value in ['1', 'true', 'True', 'TRUE']:
            return True
        elif value in ['0', 'false', 'False', 'FALSE']:
            return False
        else:
            raise ValueError("Invalid boolean value '%s'" % value)

class Enum(Primitive):
    """A string that may take one of many values."""
    def __init__(self, values, default = None):
        super(Enum, self).__init__(default)
        self._values = values

        if default != None:
            assert default in self._values

    def _eval(self, value):
        if value in self._values:
            return value
        else:
            raise ValueError("Invalid enum value '%s'.  Must be one of %s" % (value, self._values))

class Value:
    """The string value of a child node.  Used for extracting long
    strings such as a description child.

    Example::

     class PGN(Node):
         description = Value()

     <pgn ...>
         <description>The long description</description>
     </pgn>

    pgn.description contains the text 'The long description'
    """
    def __init__(self, default = None):
        self._default = default

    def _parse(self, name, value):
        if value != None:
            if value.text != None:
                return value.text.strip().replace('&amp;', '&').replace('&lt;', '<')
            else:
                # Empty Values are allowed
                return ''
        elif self._default != None:
            return self._default
        else:
            raise ValueError("Required child %s is missing" % name)


class List:
    """Describes a node that may be repeated and that will be stored as a list of instances.
       NOTE that the name is expected to have an 's' suffix to indicate 'plural' - and this is stripped when matching to XML nodes.
       The 'singular' term may be explicity set (see below)
    Example::
     <protocol>
         <pgn .../>
         <pgn .../>
         <pgn .../>
         ...

     class PGN( Node ):
         ...
     class Protocol( Node ):
         pgns = List(PGN)

    This Produces a Protocol instance with a list of three PGN instances stored in the 'pgns' field.

    To create a circular or self link (i.e. for nested lists), use the string name of the class instead of the class itself.
    Example::
     <group name="Group1">
         <item .../>
         <item .../>
         <group name="SubGroup1A">
             <item .../>
             <item .../>
         </group>
     </group>
     <group name="Group2">
         <group name="SubGroup2A">
             <item .../>
             <item .../>
         </group>
     </group>

     class MyGroup( Node ):
        name = String()
        items = List( MyItem, [] )
        groups = List( 'MyGroup', [] )

    For "encapsulated" Lists (lists that are encapsulated into their own element), use the class in a list (of one).
    Example::
     <document>
         <bars>
             <bar name="Foo1">
                 <item .../>
                 <item .../>
             </bar>
             <bar name="Foo2">
                 <item .../>
                 <item .../>
             </bar>
         </bars>
     </document>

     class Foo( Node ):
        name = String()
        items = List(SomeItem, [])

     class Document( Node ):
        bars = List( [Foo] )

    You can also have lists of Values - both encapsulated or unencapsulated.
    Example::
     <things>
        <thing>Thing One</thing>
        <thing>Thing Two</thing>
        <thing>Thing San</thing>
     </things>
     <thang>Thang One</thang>
     <thang>Thang Two</thang>
     <thang>Thang San</thang>

     class Foo( Node ):
        things = List( [Value], [] )
        thangs = List( Value, [] )

    You can also deliberately specify the name of singular items in the list.
    Example::
     <itemses>
        <item number="69"/>
        <item number="42"/>
        <item number="7"/>
     </itemses>

     class MyItem( Node ):
        number = Integer()

     class Foo:
        itemses = List( [MyItem], singular='item' )

    """
    def __init__(self, type, default = None, singular = None):
        """Define a new list of nodes of the given type.

        @param type:     The node type class. Must descend from L{Node}.

        @param default:  The default value. If None then this item is required.

        @param singular: The exact name to search for when building the list of nodes.
                         If None then it wil default to 'myname' minus a single trailing 's'.
        """
        self._type = type
        self._default = default
        self._singular = singular

    def singular( self, name ):
        if isinstance( self._singular, str ) and self._singular != '':
            return self._singular
        elif name[-1] == 's':
            return name[:-1]
        else:
            return name

    def _parse(self, parent, myname, nodes, strict):
        if isinstance(self._type, str):
            # Fix up a deferred (nested) type
            module = sys.modules[parent.__module__]
            targettype = module.__dict__[self._type]
        elif isinstance(self._type, list):
            # Fix up an encapsulated type
            assert len( self._type ) == 1, "There can be only ONE encapsulated list type"
            temp = []
            # ALL sub-list instances at the same level are collapsed into a single list
            for node in nodes:
                temp += node.findall( self.singular( myname ) )
            nodes = temp
            targettype = self._type[0]
        else:
            targettype = self._type

        if nodes:
            if isinstance( targettype(), Node ):
                children = [targettype()._parse(parent, myname, x, strict) for x in nodes]
                for i, child in enumerate(children):
                    child._index = i
            elif isinstance( targettype(), Value ):
                children = [targettype()._parse(myname, x) for x in nodes]
            # It is not possible to have a List of anything else - we can't have lists of attributes (such as Primitives)
            else:
                children = []

            return children

        elif self._default != None:
            # Fine
            return self._default
        else:
            parent._error("Required children '%s' are missing" % myname)

class TreeWrapper:
    """Wraps an ElementTree object to provide an Element style
    interface onto the top node.  Used so that the binder can verify
    that the top node is of the right type.
    """
    def __init__(self, top):
        self._top = top
        self.attrib = {}

    def findall(self, name):
        return [self._top.getroot()]

    def get(self, name):
        print(name)

    def __iter__(self):
        return [self._top.getroot()].__iter__()

class Node(object):
    """A node in the document with attributes and children.

    Use descendants of L{Primitive} to create attributes and
    descendants of L{Node} to create child nodes.  Use L{List} to
    create a list of child nodes.

    @ivar _node:       the lxml node this was parsed from
    @ivar _attributes: a dictonary of name to value for all of the
                       attributes
    @ivar _children:   a dictonary of name to child for all of the
                       child nodes.  Note that repeated nodes done via
                       L{List} will be arrays.
    @ivar _ordered:    a list of the children in the order they
                       appeared.  Used to re-create the order of items
                       in different List()s.
    """
    def __init__(self, optional = False):
        self._optional = optional
        self._attributes = {}
        self._children = {}

    def _error(self, msg):
        """Fires of an error message caused during parsing"""
        raise ValueError('%s(%s): %s' % (self._fqn, self.__class__.__name__, msg))

    def _get_single(self, node, name):
        """Gets the only tag with the given name, failing if many
        exist.
        """
        matches = node.findall(name)

        if len(matches) > 1:
            self._error("Duplicate single value node %s (matches=%s)" % (name, [" ".join(m.itertext()) for m in matches]))

        return matches[0] if matches else None

    def _parse(self, parent, myname, node, strict):
        """Internal function that parses this node, attributes, and
        all children.
        """
        #: The parent of this node
        self._parent = parent
        self._name = myname
        #: The node this was created from
        self._node = node

        # Build up a fully qualified path name.  Useful for debugging
        if parent and parent._fqn:
            self._fqn = '%s.%s' % (parent._fqn, myname)
        else:
            #: The fully qualified name of this node
            self._fqn = myname

        if node != None:
            # Pull out all the members of the class type
            klass = flatten(self.__class__)

            # Parse all the attributes
            attributes = [(name, type) for name, type in klass.items() if isinstance(type, Primitive)]

            for name, type in attributes:
                parsed = type._parse(self, name, node.get(name))

                # This only works for string type primitive. Code for other types if required.
                if isinstance(parsed, str):
                    # check for special spell '@'
                    if len(parsed) > 2 and parsed[0] == '@':
                        # '=' means it redirects to other attribute
                        if parsed[1] == '=':
                            parsed = type._parse(self, parsed[2:], node.get(parsed[2:]))
                        # expand for other usages...
                        else:
                            self._error("Unrecognised attribute '%s' with value %s" % (name, parsed))

                setattr(self, name, parsed)
                self._attributes[name] = parsed

            # Check for unrecognised attributes
            if strict:
                for name in node.attrib.keys():
                    if name not in self._attributes:
                        # This is a bit of a hack, but we can't specify schemaLocation in the model
                        # because its qualified name is '{http://www.w3.org/2001/XMLSchema}schemaLocation'
                        # and that isn't a valid python identifier name
                        # However it's reasonable to say ALL models can (and should!) have a schema.
                        if etree.QName(name).localname != 'schemaLocation':
                            self._error("Unrecognised attribute '%s' with value %s" % (name, node.get(name)))

            # Tracks all the completed nodes
            done = {}

            # Parse all the single value nodes
            nodes = [(name, type) for name, type in klass.items() if isinstance(type, Node)]

            for name, type in nodes:
                child = self._get_single(node, name)
                parsed = type.__class__(type._optional)._parse(self, name, child, strict)
                setattr(self, name, parsed)
                self._children[name] = parsed
                done[child] = parsed

            # Parse all the text value nodes
            values = [(name, type) for name, type in klass.items() if isinstance(type, Value)]

            for name, type in values:
                child = self._get_single(node, name)
                parsed = type._parse(name, child)
                setattr(self, name, parsed)
                self._attributes[name] = parsed
                done[child] = parsed

            # Parse all the multi value nodes
            lists = [(name, type) for name, type in klass.items() if isinstance(type, List)]

            for name, type in lists:
                if not isinstance( type._type, list ):
                    singular = type.singular( name )
                else:
                    singular = name

                child = node.findall(singular)

                parsed = type._parse(self, name, child, strict)
                setattr(self, name, parsed)
                self._children[name] = parsed

                if child:
                    for i, x in zip(parsed, child):
                        done[x] = i

            # Go back through the node and record the children in order
            self._ordered = []

            for child in node:
                if child in done:
                    x = done[child]

                    if x not in self._ordered:
                        self._ordered.append(x)

            # Check for unrecognised nodes
            if strict:
                for child in node:
                    if not isinstance(child.tag, str):
                        pass
                    elif child in done:
                        pass
                    else:
                        self._error("Unrecognised child '%s'" % child.tag)

        elif self._optional:
            # Fine
            return None
        else:
            raise self._error("Required node '%s' is missing" % myname)

        self._pass1()

        return self

    def _pass1(self):
        """Called after this node and all children have been parsed.

        May be overridden to perform extra work, such as setting enum
        values or adding extra derrived data.
        """
        pass

    def _pass2(self, context):
        """Called breadth first after the whole of the document has
        been evaluated.

        May be overridden to do such things as collect all child nodes
        of a type into the user supplied context.
        """
        pass

    def _pass3(self, context):
        """Called breadth first after the whole of the document has
        been evaluated.

        May be overridden to do such things as collect all child nodes
        of a type into the user supplied context.
        """
        pass

    def parse(self, filename, context = None, strict = False, xsdFilename = None):
        """Open the given filename and parse it according to the
        document model defined as starting at this node.

        @param filename:  the file to parse
        @param context:   the context to pass to child nodes during
                          _pass2()
        @param strict:    set to validate that all required nodes and
                          attributes are present
        """
        # lxml's parse doesnt close file handlers in versions other than 2.3,
        # refer to (http://lxml.de/2.3/changes-2.3.html).
        # This has at times caused programs to hang at exit, a work around is
        # to open the file, read the file, and pass the read contents to
        # the fromstring method.
        xml = etree.parse(filename)

        if xsdFilename:
            xsd = etree.XMLSchema( etree.parse( xsdFilename ) )
            if not xsd.validate(xml):
                raise ValueError("Input file is not valid:\n" + str(xsd.error_log.last_error))
        return self._do_parse(xml, context, strict)

    def fromstring(self, string, context = None, strict = False):
        """Parse XML from a string

        @see: parse
        """
        xml = etree.fromstring(string)
        tree = etree.ElementTree(element=xml, file=None)
        return self._do_parse(tree, context, strict)

    def _do_parse(self, xml, context, strict):
        parsed = self._parse(None, None, TreeWrapper(xml), strict)

        parsed.walk(lambda x: x._pass2(context), with_top = True)
        parsed.walk(lambda x: x._pass3(context), with_top = True)

        return parsed

    def walk(self, visitor, depth_first = False, recurse = True, with_top = False):
        if not depth_first and with_top:
            visitor(self)

        if recurse:
            for child in self._children.values():
                if child == None:
                    pass
                elif isinstance(child, list):
                    for item in child:
                        if hasattr( item, 'walk'):
                            item.walk(visitor, depth_first, True, True)
                else:
                    child.walk(visitor, depth_first, True, True)

        if depth_first and with_top:
            visitor(self)

    def get_by_type(self, type, recurse = False):
        """Get a list of children that are of the given class type.
        Setting 'recurse' gets all descendants of the type.
        """
        matches = []

        def matcher(child):
            if isinstance(child, type):
                matches.append(child)

        self.walk(matcher, recurse = recurse)

        return matches

def to_dict(node):
    """Convert a tree into a dictionary/list form for pretty
    printing.
    """
    result = {}

    for name, value in node._attributes.items():
        result[name] = getattr(node, name)

    for name, child in node._children.items():
        if child == None:
            result[name] = None

        elif isinstance(child, list):
            next = []
            result[name] = next
            for item in child:
                next.append(to_dict(item))

        else:
            result[name] = to_dict(child)

    return result


def make_tag(tag, nsmap):
    """Reverse-out the namespace substitution that lxml does. We prefer the
    'namespace-name:tag' nomenclature instead of '{namespace-path}tag'.
    """
    match = re.match('{([^}]+)}.+', tag)
    if match:
        for key, value in nsmap.items():
            tag, count = re.subn('{' + value + '}', key + ':', tag, 1)
            if count:
                break
        assert count, 'Invalid namespace {%s} in tag %s' % (match.group(1), tag)
    return tag

class XMLElement(object):
    """A single Element of XML. According to wikipedia, Elements are defined by
    a Tag, they may have a Value, some Attributes, and Child Elements.
    E.g.    <tag attribute1="Blah" attribute2="Blah">
                <childElement1>This is the Value<childElement1>
            </tag>

    @ivar Tag:          the XML tag of this element
    @ivar Value:        the XML value of this element
    @ivar Attributes:   a dictonary of name to value for all of the XML
                        attributes of this element
    @ivar Children:     a dictonary of name to child for all of the XML child
                        elememts of this element. Note that repeated all values
                        of this dictionary are L{List} type

    Several clever over-rides are done t make Attribute and Child Element
    access a bit easier.
    XML Attributes may be accessed by:
        - The dictionary itself
            E.g. element.Attributes['ns:tag']
        - Via 'getattr()'
            E.g. getattr(element, 'ns:tag', None
        - Normal python attribute access (provided the tag does not
            include a namespace and therefore have a ':')
            E.g. element.tag
    XMl Child Elements may be accessed by:
        - The dictionary itself
            E.g. element.Children['ns:child'][0]
        - Treating the element as a dictionary - in which case if there is only
            ONE child of that name, it will be of type L{XMLElement}, else it
            will be a L{List}
            E.g. element['ns:only_child']
                 element.get('ns:only_child', None)
                 element['ns:child'][2]
                 element.get('ns:child', [])

    This last is especialy useful for iterating over XML Child Elements:
        E.g. for child in element.get('child_tag', []):
                 pass
    """
    def __init__(self, element):
        self.Tag = make_tag(element.tag, element.nsmap)
        self.Value = element.text

        self.Attributes = {}
        self.Children = {}

        for key, value in element.attrib.items():
            self.Attributes[make_tag(key, element.nsmap)] = value

        for child in element:
            tag = make_tag(child.tag, child.nsmap)
            if tag not in self.Children:
                self.Children[tag] = []
            self.Children[tag].append(XMLElement(child))

    def has_attr(self, key):
        """Simple function that simply checks for presence of an Attribute.
        Intended purely to make the XMLElement just a bit easier to use.
        """
        if key in self.Attributes:
            return True
        return False

    def __getattr__(self, name):
        """Overload the use of getattr() to make XML Attributes in 'Attributes'
        dictionary appear like normal Python attributes.
        Only called if there ISN'T an attribute with this name.
        """
        try:
            return self.Attributes[name]
        except KeyError:
            raise AttributeError(name)

    def __setattr__(self, name, value):
        """Overload the use of setattr() to make XML Attributes in 'Attributes'
        dictionary appear like normal Python attributes.
        If the item isn't already in the XML Attributes dict, it is assumed to
        be a normal Python Attribute and will be updated/added as normal.
        """
        #if self.__dict__.has_key('Attributes') and self.Attributes.has_key(name):
        if 'Attributes' in self.__dict__ and name in self.Attributes:
            self.Attributes[name] = value
        else:
            super(XMLElement, self).__setattr__(name, value)

    def __delattr__(self, name):
        """Overload the use of delattr() to make XML Attributes in 'Attributes'
        dictionary appear like normal Python attributes.
        If the item isn't in the XML Attributes dict, it is assumed to be a
        normal Python Attribute and will be deleted as normal.
        """
        if 'Attributes' in self.__dict__ and name in self.Attributes:
            del self.Attributes[name]
        else:
            super(XMLElement, self).__delattr__(name)

    def has_child(self, key):
        """Simple function that simply checks for presence of a Child Element.
        Intended purely to make the XMLElement just a bit easier to use.
        """
        if key in self.Children:
            return True
        return False

    def get(self, key, default =None):
        """Dictionary-like 'get()' function for access to Child Elements.
        Intended purely to make the XMLElement just a bit easier to use.
        """
        try:
            return self.__getitem__(key)
        except KeyError as e:
            return default


    def __getitem__(self, key):
        """Make the XMLElement act like a dictionary for it's Child Elements.
        """
        # First check for indexed access [0 - n]. This and the __len__()
        # override below effectively allow iteration over a single XMLElement,
        # which is necessary as we return a single Element if there is only one
        # child, or a list otherwise.
        # Thus, this code allows us to safely do this:
        #   for child in element.get('child_tag', [])
        #       pass
        if isinstance(key, int):
            if key == 0:
                return self
            raise StopIteration
        if key in self.Children:
            if len(self.Children[key]) == 1:
                return self.Children[key][0]
            return self.Children[key]
        raise KeyError(key)

    def __setitem__(self, key, value):
        """Make the XMLElement act like a dictionary for it's Child Elements.
        """
        assert isinstance(value, list), 'All Child Elements must be set as a list'
        self.Children[key] = value

    def __delitem__(self, key):
        """Make the XMLElement act like a dictionary for it's Child Elements.
        """
        del self.Children[key]

    def __len__(self):
        """Override of __len__() which effectively allows iteration over a
        single XMLElement. This is necessary as we return a single Element
        if there is only one child, or a list otherwise.
        This and the special code in __getitem__() allows us to safely do:
            for child in element.get('child_tag', [])
                pass
        """
        return 1

class XMLObject(object):
    """An entire XML collection of XML Elements in one object. There is always
    one (and only one) root XMLElement object which is named after it's Tag.
    """
    def __init__(self):
        pass

    def parse(self, filename):
        """Fill in the XMl Object from a XML File."""
        parser = etree.XMLParser(remove_blank_text = True)
        element_tree = etree.parse(sys.argv[1], parser)

        return _do_parse(element_tree.getroot())

    def fromstring(self, string):
        """Fill in the XMl Object from a string pre-read from a XML File."""
        parser = etree.XMLParser(remove_blank_text = True)
        #print("type of string: " , type(string), "\t type of parser: " , type(parser), parser)
        root = etree.fromstring(string.encode('utf-8'), parser)

        return self._do_parse(root)

    def _do_parse(self, root):
        name = make_tag(root.tag, root.nsmap).rsplit(':', 1)[-1]

        self.xmlns = root.nsmap
        setattr(self, name, XMLElement(root))

        return self

if __name__ == '__main__':
    import doctest
    doctest.testmod()
