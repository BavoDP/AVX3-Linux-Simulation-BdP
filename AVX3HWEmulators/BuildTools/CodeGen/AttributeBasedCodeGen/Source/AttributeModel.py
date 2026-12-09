"""The corresponding model to a 'Attributes' XML file. Parses the XML into
    a nice friendly model for pushing through a template."""

import sys

sys.path.append(sys.path[0] + '/../../Common')

from XMLBinder import Node, List, Value, String, Boolean


class Owner(Node):
    name = String()
    kind = String()

class Param(Node):
    name = String()
    type = String()

class Function(Node):
    name = String()
    access = String()
    static = Boolean(False)
    definition = Value()
    args = Value()
    type = Value()
    params = List(Param, [])
    owner = Owner()
    file_location = Value()

class Handler(Node):
    # MUST have a Tag
    tag = String()
    # Handlers don't always need an arg - 'Function' Handlers don't have one,
    # and PG Handlers can leave it out to receive ALL PGNs
    arg = String('')
    function = Function()

class Trigger(Node):
    # MUST have a Tag
    tag = String()
    # Triggers MUST have an arg - it dictates the template style to use
    arg = String()
    function = Function()

    def _pass1(self):
        # This is filled in later by Attributes._pass2()
        self.handlers = []


class Attributes(Node):
    """The top level Attributes"""
    triggers = List(Trigger, [])
    handlers = List(Handler, [])

    def _pass2(self, context):
        for handler in self.handlers:
            found = False
            for trigger in self.triggers:
                if handler.tag == trigger.tag:
                    trigger.handlers.append(handler)
                    found = True
                    break
            assert found, "No matching Trigger(%s) for Handler on %s::%s" % (handler.tag, handler.function.owner.name, handler.function.name)


class Document(Node):
    """The containing document. Use this to parse a file."""
    #: The top level Attributes tree
    attributes = Attributes()


def parse(filename, context =None):
    """Parse a Attributes XML document."""
    return Document().parse(filename, context, strict=False)


def main():
    """When run as a script, pretty-print the parsed document."""
    import pprint
    import XMLBinder as Binder

    doc = parse(sys.argv[1])
    pprint.pprint(Binder.to_dict(doc))

if __name__ == '__main__':
    main()
