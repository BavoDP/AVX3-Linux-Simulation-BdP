"""The corresponding model to a 'ErrorAndNotifications' XML file.
    Parses the XML into a nice friendly model for pushing through a template."""

import sys

sys.path.append(sys.path[0] + "/../../Common")

from XMLBinder import Node, List, Value, String, OptionalInteger, Integer, Enum, DottedInteger, Boolean
from StandardTypes import Types
from TemplateHelpers import make_codename

class Include(Node):
    """ Describes a path to a file that must be #include'd in order to access functions and types in the embedded code. """
    origin = String("AVX3")
    path = String()

class Using(Node):
    """ Describes a 'using' declaration that must added to use the functions and types in the namespace in the generated code. """
    origin = String("AVX3")
    namespace = String()

class NamedItem(Node):
    name = String()

    def _pass1(self):
        self.codename = make_codename(self.name)

class Fault(Node):
    """ Describes a specific entry of a fault flag """
    origin = String("AVX3")
    faultT = String()
    id = String()

class Condition(Node):
    """ Describes a condition that triggers a fault. Conditions are member functions of components. """
    origin = String("AVX3")
    name = String()

class Function(Node):
    """ Describes a function call that triggers a fault. Functions are static, with a `cycler` argument available to them. """
    origin = String("AVX3")
    name = String()

class Mask(Node):
    """ Describes a masking condition of an error

        These mask the Error, even if the other faults/conditions are true.
        The methods currently implemented:
        Fault:
            Masks based on whether the given Fault Flag is set on the same component.
            This is designed to handle cases where very specific Faults need to mask others,
            not just ones that haven't already been checked.

        OtherCheckedFault:
            Masks based on whether any of the fault flags in the given type are set,
            however excluding:
            1) Fault flags that are checked in this Error
            2) Fault flags which aren't checked by any other Error within the defined cycler
            The cycler is defined by the path, which if not specified is the same cycler as the group.
            Otherwise, the path is used to determine which cycler's checked faults are excluded.
            This allows masking based on fault flags that are provided by subcomponents, or even
            super-components, for the given cycler. This requires that the ContainsAny function is
            implemented for a component to be able to check these flags on sub and super-component levels.
        This is designed to handle cases where some state is a defined consequence
        of certain sets of flags having any flag set.
        For example, a supplier may "Trip" a component if any "Fault" flag is set,
        while "Warning" flags are defined to not "Trip.
        Ignoring this state entirely leaves a blind spot in the case where no
        other Fault is set, or checking the relevant fault has not been implemented.
        The recommended approach is to raise an Error based on the state but mask it
        with this method, using the known sets of flags.

        SubcomponentFault:
            Masks based on whether the given Fault Flag is set on a subcomponent.
            The subcomponent is defined by `path`, which is treated as an accessor function of the component.
            This method doesn't enforce that this flag is being separately checked for that subcomponent,
            but that is the expectation for the usage of this method.
            This is designed to handle cases where the same (or similar) faults are exposed at multiple levels,
            with the fault at a higher level being a synthesis based on the subcomponents.
            Ignoring the less granular faults leaves a blind spot in the case where it is raised without
            a subcomponent being responsible.
            The recommended approach is to raise an Error at all levels, but mask higher levels based on their
            subcomponents, which means only the most granular level of error will be shown.

        Function:
            Masks based on return value of the Funcion. Functions are static, with a `cycler` argument available to them.
            The function is defined by the `path`.
            For example Redundancy Lost for battery Controller will be masked when we get battery Functionality lost
    """
    origin = String("AVX3")
    method = Enum(["Fault", "OtherCheckedFault", "SubcomponentFault", "Function"])
    path = String("")
    faultT = String("")
    id = String("")

    def _pass1(self):
        if self.method == "Fault":
            if self.path:
                raise ValueError(f"{self.id}: {self.method} must not have `path` specified.")
            if not self.faultT:
                raise ValueError(f"{self.id}: {self.method} must have `faultT` specified.")
            if not self.id:
                raise ValueError(f"{self.id}: {self.method} must have `id` specified.")
        if self.method == "OtherCheckedFault":
            # OtherCheckedFault may or may not have path specified, and the codemodel will default appropriately.
            if not self.faultT:
                raise ValueError(f"{self.id}: {self.method} must have `faultT` specified.")
            if self.id:
                raise ValueError(f"{self.id}: {self.method} must not have `id` specified.")
        elif self.method == "SubcomponentFault":
            if not self.path:
                raise ValueError(f"{self.id}: {self.method} must have `path` specified.")
            if not self.faultT:
                raise ValueError(f"{self.id}: {self.method} must have `faultT` specified.")
            if not self.id:
                raise ValueError(f"{self.id}: {self.method} must have `id` specified.")
        elif self.method == "Function":
            if not self.path:
                raise ValueError(f"{self.id}: {self.method} must have `path` specified.")
            if self.faultT:
                raise ValueError(f"{self.id}: {self.method} must not have `faultT` specified.")
            if self.id:
                raise ValueError(f"{self.id}: {self.method} must not have `id` specified.")



class Error(Node):
    """ Describes a specific entry of an error flag """
    id = String()
    faults = List(Fault, [])
    conditions = List(Condition, [])
    functions = List(Function, [])
    masks = List(Mask, [])
    component = String("")

class ErrorGroup(NamedItem):
    """ A group of errors that have the same cycler type for checking if they are present"""
    cycler = String('')
    defaultComponent = String('None')
    errors = List(Error)
    deprecated = Boolean(False)

class ErrorMap(NamedItem):
    """ An error map contains a list of error groups """
    groups = List(ErrorGroup)
    cacheT = String()
    errorPageT = String()
    includes = List(Include, [])
    usings = List(Using, [])

class Notification(Node):
    """  """
    id = String()
    errors = List(Error)
    isAckRequired = Boolean(True)
    subCodeDecoder = String("")

    def _pass1(self):
        if not self.id.startswith("Alarm") and self.isAckRequired:
            raise ValueError(f"{self.id}: Only alarms may have `isAckRequired = true`!")

class NotificationMap(NamedItem):
    """ A mapping of errors to notifications """
    notifications = List(Notification)
    defaultSubCodeDecoder = String("")

class ErrorAndNotificationMap(Node):
    """ An ErrorMap and a NotificationMap that relate to the same Error type """
    errorMap = ErrorMap()
    errorT = String()
    notificationT = String()
    notificationMap = NotificationMap()

class Document(Node):
    """The containing document. Use this to parse a file."""
    #: The top level tree
    errorAndNotificationMap = ErrorAndNotificationMap()
    types = Types

def parse(filename, context =None):
    """Parse a 'ErrorAndNotifications' XML document."""
    doc = Document().parse(filename, context, strict=False)

    return doc

def main():
    """When run as a script, pretty-print the parsed document."""
    import pprint
    import XMLBinder as Binder

    doc = parse(sys.argv[1])
    pprint.pprint(Binder.to_dict(doc))

if __name__ == '__main__':
    main()
