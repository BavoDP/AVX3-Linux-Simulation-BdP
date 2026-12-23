import re
import sys
import pprint
import types

import sys
sys.path.append(sys.path[0] + '/../../Common')

import TemplateHelpers

def warn(msg):
    print("warning: %s" % msg)

def get_type(element):
    """This function is necessary as some MagicDraw Elements have 'type' as an
    attribute (and therefore a string holding the xmi:id of the type), while
    others have a <type> child element.
    Therefore this function may return a string, or a XMLElement, or None.
    """
    if element.has_child('type'):
        return element['type']
    else:
        return getattr(element, 'type', None)

def split_functions(text):
    functions = []

    fun = re.compile(r'(\w+[::\w]*\([::\w&, ]*\))')
    evt = re.compile(r'(\^\w+)')

    while text:
        match = fun.match(text)

        if match:
            function = match.group(1)
            functions.append(function)
            text = text[len(function):]
        else:
            match = evt.match(text)
            if match:
                function = match.group(1)
                functions.append(function)
                text = text[len(function):]
            else:
                text = text[1:]

    return [x.strip() for x in functions]

class Node(object):
    def __init__(self, element, index = None):
        self.id = getattr(element, 'xmi:id', None)
        self.type = getattr(element, 'xmi:type', None)

        self.name = getattr(element, 'name', self.id)

        if index != None:
            self.name = '%s%d' % (self.name, index)

        if self.name:
            self.codename = TemplateHelpers.make_codename(self.name)
        else:
            self.codename = '<unknown>'

        self.comment = None

        if element.has_child('ownedComment'):
            # Avoid empty comment 'body's (i.e. '')
            if getattr(element['ownedComment'], 'body', None):
                self.comment = Comment(element['ownedComment'])

        self.children = []

        try:
            self.parse(element)
        except Exception as ex:
            warn('While parsing %s: %s' % (self, ex))
            raise

    def parse(self, element):
        pass

    def fixup(self, ids, parent):
        self.parent = parent

        fqns = []

        walk = self

        while walk and walk.name:
            fqns.insert(0, walk.name)
            walk = walk.parent

        self.fqn = '::'.join(fqns[1:])

        for child in self.children:
            child.fixup(ids, self)

    def final(self):
        for child in self.children:
            child.final()

    def walk(self, visitor):
        visitor(self)

        for child in self.children:
            child.walk(visitor)

    def __repr__(self):
        return '<%s %s>' % (self.__class__.__name__, self.name)

class Type(Node):
    pass

class PrimitiveType(Node):
    NAMES = { 'Boolean': 'bool' }

    def parse(self, element):
        # If this is a <packagedElement> of xmi:type 'PrimitiveType' then the
        # name will already be filled in by the Node.__init__().
        # This bit is for catching <type> Elements with a 'href' attribute
        if element.has_attr('href'):
            href = element.href
            assert '#' in href, 'Unrecognised type href %s' % href
            path, name = href.rsplit('#', 1)
            assert path.endswith('PrimitiveTypes.xmi'), 'Unsupported type href path %s' % path
            self.name = name
            self.codename = self.NAMES.get(self.name, self.name)

class Signal(Node):
    pass

class Comment(Node):
    def parse(self, element):
        self.body = element.body

class Parameter(Node):
    def parse(self, element):
        type = get_type(element)

        if type:
            if isinstance(type, str):
                self.xtype = type
            else:
                # Must be of type 'XMLElement'. Ideally I should check for that,
                # but that would mean importing XMLBinder when nothing
                # else in this module needs it...
                self.xtype = PrimitiveType(type)
        else:
            self.xtype = None

        self.direction = getattr(element, 'direction', 'inout')

        if element.has_child('defaultValue'):
            self.default_value = element['defaultValue'].value
        else:
            self.default_value = None

    def fixup(self, ids, parent):
        super(Parameter, self).fixup(ids, parent)

        if self.xtype == None:
            warn('Parameter %s of %s has no type' % (self, self.parent))
        else:
            if not isinstance(self.xtype, Node):
                self.xtype = ids[self.xtype]


class Operation(Node):
    def parse(self, element):
        self.visibility = element.visibility
        self.call_events = []
        self.type = None
        self.parameters = []
        self.returnp = None
        self.is_abstract = (getattr(element, 'isAbstract', False) == 'true')
        self.stereotypes = []

        for child in element.get('ownedParameter', []):
            if getattr(child, 'xmi:type') == 'uml:Parameter':
                parameter = Parameter(child)

                if parameter.direction == 'return':
                    self.type = parameter
                    self.returnp = parameter
                else:
                    self.parameters.append(parameter)

        self.children = self.parameters[:]

        if self.returnp:
            self.children.append(self.returnp)

class Activity(Node):
    def parse(self, element):
        operations = split_functions(element.name)

        self.operations = []
        self.events = []

        for operation in operations:
            match = re.match(r'(\w+[::\w]*)\s*\((.*)\)', operation)

            if match:
                self.operations.append(operation)
            else:
                match = re.match(r'\^(\w+)', operation)

                if match:
                    self.events.append(match.group(1))
                else:
                    assert False, 'Unrecognised activity "%s"' % operation

class State(Node):
    def parse(self, element):
        self.pseudo = (getattr(element, 'xmi:type') == 'uml:Pseudostate')
        self.regions = []
        #: All outgoing transitions
        self.transitions = []
        #: All incoming transitions
        self.incoming = []
        self.stereotypes = []

        regions = element.get('region', [])

        if len(regions) > 1:
            for i, region in enumerate(regions):
                region = Region(region, i)
                region.name = '%s%d' % (self.name, i)
                self.regions.append(region)
        else:
            for region in regions:
                self.regions.append(Region(region))

        self.entry = Activity(element['entry']) if element.has_child('entry') else None
        self.exit = Activity(element['exit']) if element.has_child('exit') else None

        if self.entry:
            self.children.append(self.entry)

        if self.exit:
            self.children.append(self.exit)

        self.children.extend(self.regions)

    def fixup(self, ids, parent):
        super(State, self).fixup(ids, parent)
        self.parent = parent

    def __repr__(self):
        return '<%s %s with %s>' % (self.__class__.__name__, self.name, self.transitions)

class Pseudostate(State):
    pass

class Choice(Pseudostate):
    def fixup(self, ids, parent):
        super(Choice, self).fixup(ids, parent)

        self.xelse = None
        self.choices = []

    def final(self):
        super(Choice, self).final()

        for transition in self.transitions:
            if transition.guard == 'else':
                self.xelse = transition
            elif transition in self.choices:
                pass
            else:
                self.choices.append(transition)

        assert self.xelse, 'Choice %s must have an else' % self

class Junction(Pseudostate):
    def final(self):
        assert len(self.transitions) == 1, 'A %s can only transition to one state (not %u)' % (self.__class__.__name__, len(self.transitions))
        self.target = self.transitions[0]
        assert self.transitions[0].effect == None, 'Unsupported: Transition out of %s cannot have effect! More work is required!' % (self.__class__.__name__)

class Join(Junction):
    pass

class DeepHistory(Pseudostate):
    def final(self):
        assert len(self.transitions) < 2, 'A %s may have at most one outgoing transition (not %u)' % (self.__class__.__name__, len(self.transitions))

        if len(self.transitions) == 1:
            self.default = self.transitions[0].target
        else:
            assert self.parent.initial != None, \
                "Composite state '%s' has a history node but no default transition or initial state" % (self.parent.parent.name)
            self.default = self.parent.initial.transitions[0].target

class Machine(State):
    def parse(self, element):
        super(Machine, self).parse(element)

        self.signals = []

        for signal in element.get('nestedClassifier', []):
            if getattr(signal, 'xmi:type') == 'uml:Signal':
                self.signals.append(Signal(signal))

        self.children.extend(self.signals)

class Trigger(Node):
    def parse(self, element):
        self.event = None
        self.event = element.event

    def fixup(self, ids, parent):
        super(Trigger, self).fixup(ids, parent)

        if not isinstance(self.event, Node):
            self.event = ids[self.event]
            self.event.referers.append(self)

    def __repr__(self):
        return '<%s %s via %s>' % (self.__class__.__name__, self.name, self.event)

class Transition(Node):
    def parse(self, element):
        self.source = element.source
        self.target = element.target
        self.trigger = Trigger(element['trigger']) if element.has_child('trigger') else None

        if self.trigger:
            self.children.append(self.trigger)

        if element.has_attr('guard'):
            self.guard = element['ownedRule']['specification']['body'].Value
        else:
            self.guard = None

        self.effect = None

        if element.has_child('effect'):
            if getattr(element['effect'], 'xmi:type') == 'uml:Activity':
                self.effect = Activity(element['effect'])
                self.children.append(self.effect)

        self.kind = getattr(element, 'kind', 'external')

    def fixup(self, ids, parent):
        super(Transition, self).fixup(ids, parent)

        if isinstance(self.source, Node):
            pass
        else:
            self.source = ids[self.source]
            self.target = ids[self.target]

            self.source.transitions.append(self)
            self.target.incoming.append(self)

    def __repr__(self):
        if hasattr(self, "trigger"):
            return '<%s %s on %s>' % (self.__class__.__name__, self.name, self.trigger)
        else:
            return '<%s %s on %s>' % (self.__class__.__name__, self.name, None)

class Region(Node):
    def parse(self, element):
        self.states = []
        self.transitions = []
        self.initial = None
        self.hasHistory = False

        for subvertex in element.get('subvertex', []):
            if getattr(subvertex, 'xmi:type') == 'uml:State':
                self.states.append(State(subvertex))

            elif getattr(subvertex, 'xmi:type') == 'uml:Pseudostate':
                kind = getattr(subvertex, 'kind', 'initial')

                if kind == 'choice':
                    pseudo = Choice(subvertex)
                elif kind == 'junction':
                    pseudo = Junction(subvertex)
                elif kind == 'join':
                    pseudo = Join(subvertex)
                elif kind == 'deepHistory':
                    # PENDING - really the history node should belong to the composite state NOT the region
                    # as a composite state with multiple regions may only have ONE history node
                    # This implementation only supports history nodes for composite states with a single region
                    assert not self.hasHistory , 'Composite state %s may only have ONE history node' % (self.parent.name)
                    self.hasHistory = True
                    pseudo = DeepHistory(subvertex)
                else:
                    pseudo = Pseudostate(subvertex)

                self.children.append(pseudo)

                if kind == 'initial':
                    self.initial = pseudo

        for transition in element.get('transition', []):
            self.transitions.append(Transition(transition))

        self.children.extend(self.states + self.transitions)

    def fixup(self, ids, parent):
        super(Region, self).fixup(ids, parent)

class Event(Node):
    pass

class SignalEvent(Event):
    def parse(self, element):
        self.referers = []
        self.signal = element.signal

    def fixup(self, ids, parent):
        super(SignalEvent, self).fixup(ids, parent)

        self.signal = ids[self.signal]

    def __repr__(self):
        return '<%s %s via %s>' % (self.__class__.__name__, self.name, self.signal)

class CallEvent(Event):
    def parse(self, element):
        self.referers = []
        self.operation = element.operation

    def fixup(self, ids, parent):
        super(CallEvent, self).fixup(ids, parent)

        try:
            self.operation = ids[self.operation]
            self.operation.call_events.append(self)
            self.signal = self.operation
        except Exception as ex:
            pass

    def __repr__(self):
        return '<%s %s via %s>' % (self.__class__.__name__, self.name, getattr(self, 'signal', '??'))

class Class(Node):
    def parse(self, element):
        self.stereotypes = []
        self.machines = []
        self.operations = []
        self.primitives = []

        self.by_visibility = {}
        self.by_name = {}

        for child in element.get('ownedBehavior', []):
            if getattr(child, 'xmi:type') == 'uml:StateMachine':
                self.machines.append(Machine(child))

        for child in element.get('ownedOperation', []):
            if getattr(child, 'xmi:type') == 'uml:Operation':
                operation = Operation(child)
                self.operations.append(operation)
                self.by_visibility.setdefault(operation.visibility, []).append(operation)
                self.by_name[operation.name] = operation

        for child in element.get('nestedClassifier', []):
            if getattr(child, 'xmi:type') == 'uml:PrimitiveType':
                self.primitives.append(PrimitiveType(child))

        self.children = self.machines + self.operations + self.primitives

class Package(Node):
    def parse(self, element):
        self.packages = []
        self.machines = []
        self.classes = []
        self.others = []

        # 'packagedElement' was 'ownedMember' in MagicDraw 12.1
        for child in element['packagedElement']:
            xmitype = getattr(child, 'xmi:type')

            if xmitype == 'uml:Package':
                self.packages.append(Package(child))

            elif xmitype == 'uml:StateMachine':
                self.machines.append(Machine(child))

            elif xmitype == 'uml:SignalEvent':
                self.others.append(SignalEvent(child))

            elif xmitype == 'uml:CallEvent':
                self.others.append(CallEvent(child))

            elif xmitype == 'uml:Signal':
                self.others.append(Signal(child))

            elif xmitype == 'uml:Class':
                self.classes.append(Class(child))

            elif xmitype == 'uml:PrimitiveType':
                self.others.append(PrimitiveType(child))

        self.children = self.packages + self.machines + self.classes + self.others

class Model(Package):
    pass


def main():
    # Here to allow simple testing of this module
    def make_ids(node, ids):
        ids[node.id] = node
        for child in node.children:
            make_ids(child, ids)
        return ids

    from XMLBinder import XMLObject
    print(XMLObject)

    file = open(sys.argv[1], 'r')
    contents = file.read()
    file.close()

    doc = XMLObject().fromstring(contents)

    for model in doc.XMI.Children['uml:Model']:
        print(model)
        m = Model(model)
        ids = make_ids(m, {})
        m.fixup(ids, None)
        m.final()
        print(m)

if __name__ == '__main__':
    main()

