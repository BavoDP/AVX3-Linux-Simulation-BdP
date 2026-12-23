from XMLBinder import *

class AllIn( Node ):
    name = String( 'Anon' )
    number = Integer()
    defaultingnumber = Integer( 0 )
    maybenumber = OptionalInteger()
    fraction = Float()
    defaultingfraction = Float( 0.0 )
    maybefraction = OptionalFloat()
    dotted = DottedInteger( 4.2 )
    maybedotted = OptionalDottedInteger()
    dottedalnum = DottedAlphanumeric( ('1', 'A') )
    flag = Boolean()
    colour = Enum( ['Red', 'Green', 'Blue', 'Violent'], 'Violent' )

class TestItem( Node ):
    #: A required number
    number = Integer()

class BasicDocBody( Node ):
    #: A required name
    name = String()
    #: All the things
    everything = AllIn()
    #: Just the 'must haves'
    musthaves = AllIn()
    #: An optional Value
    comment = Value('')
    #: Child List
    listitems = List( TestItem )

class BasicDoc( Node ):
    body = BasicDocBody()

def test_basic(self):
    """Test the basic parsing.

    >>> xml =   '<document name="test1">' \
                    '<everything name="Bob" number="7" defaultingnumber="42" maybenumber="69" \
                                 fraction="3.412" defaultingfraction="1.618" maybefraction="20.20" \
                                 dotted="12.345" maybedotted="67.890" dottedalnum="42.abc" \
                                 flag="True" colour="Green" />' \
                    '<musthaves number="2" fraction="2.5" flag="false" />' \
                    '<comment>This is a comment</comment>' \
                    '<listitem number="345"/> <listitem number="456"/>' \
                '</document>'
    >>> doc = BasicDoc().fromstring(xml)
    >>> isinstance(doc.body, BasicDocBody)
    True
    >>> body = doc.body
    >>> body.name
    'test1'
    >>> body.everything.dottedalnum
    ('42', 'abc')
    >>> body.musthaves.colour
    'Violent'
    >>> body.musthaves.defaultingfraction
    0.0
    >>> body.musthaves.maybefraction is None
    True
    >>> isinstance(body.listitems, list)
    True
    >>> listitem1, listitem2 = body.listitems
    >>> listitem1.number
    345
    >>> listitem2.number
    456
    """
    pass


class MyGroup( Node ):
    name = String()
    items = List( TestItem, [] )
    groups = List( 'MyGroup', [] )

class ListDocBody( Node ):
    groups = List( MyGroup )
    listitems = List( [TestItem] )
    itemses = List( [TestItem], singular='item' )
    things = List( [Value] )
    thangs = List( Value, [] )

class ListDoc( Node ):
    body = ListDocBody()

def test_lists(self):
    """ Test Lists (including Lists of Values).
    >>> xml = '<document>' \
                '<group name="Group1">' \
                    '<item number="100" />' \
                    '<item number="101" />' \
                    '<group name="SubGroup1A">' \
                        '<item number="110" />' \
                        '<item number="111" />' \
                    '</group>' \
                '</group>' \
                '<group name="Group2">' \
                    '<group name="SubGroup2A">' \
                        '<item number="210" />' \
                        '<item number="211" />' \
                    '</group>' \
                '</group>' \
                '<listitems> <listitem number="123"/> <listitem number="456"/> </listitems>' \
                '<listitems> <listitem number="789"/> <listitem number="987"/> </listitems>' \
                '<itemses> <item number="69"/> <item number="42"/> <item number="7"/> </itemses>' \
                '<things> <thing>Thing One</thing> <thing>Thing Two</thing> <thing>Thing San</thing> </things>' \
                '<thang>Thang One</thang>' \
                '<thang>Thang Two</thang>' \
                '<thang>Thang San</thang>' \
              '</document>'
    >>> doc = ListDoc().fromstring(xml)
    >>> len( doc.body.groups )
    2
    >>> doc.body.groups[0].name
    'Group1'
    >>> len( doc.body.groups[0].items )
    2
    >>> len( doc.body.groups[1].groups )
    1
    >>> doc.body.groups[1].groups[0].name
    'SubGroup2A'
    >>> len( doc.body.groups[1].groups[0].items )
    2
    >>> len( doc.body.things )
    3
    >>> doc.body.things[1]
    'Thing Two'
    >>> len( doc.body.thangs )
    3
    >>> doc.body.thangs[1]
    'Thang Two'
    >>> len( doc.body.listitems )
    4
    >>> len( doc.body.itemses )
    3
    >>> doc.body.itemses[1].number
    42
    """
    pass


def run():
    import doctest
    doctest.testmod()

if __name__ == "__main__":
    run()
