"""The corresponding code model to an 'AttributeModel'. Parses the model into
    a friendlier model for pushing through a PG trigger interface."""

import os
import re
from XMLBinder import String, Value


class Handler:
    """An individual handler"""

    def __init__(self, function_call, function_call_pg_triggers):
        self.function_call = function_call
        self.function_call_pg_triggers = function_call_pg_triggers


class PGHandler:
    """All of the Handlers for a given PG"""

    def __init__(self, pgn, pg_type):
        self.pgn = pgn
        self.pg_name = pgn[pgn.find('PGNumber') + 13:]
        self.pg_type = pg_type
        # List of handlers
        self.handlers = []


class ProtocolHandler:
    """All of the PGNHandlers for a given protocol"""

    def __init__(self, protocol):
        self.protocol = protocol
        # namespace = ""
        # List of PGNHandlers
        self.pg_handlers = []


class PGTrigger:

    def __init__(self, function_definition, handles_function_definition):
        self.function_definition = function_definition
        self.handles_function_definition = handles_function_definition
        # List of ProtocolHandlers
        self.protocol_handlers = []
        self.default_handlers = []
        self.global_handlers = []
        self.all_pgns = set()


class PGTriggerSet:
    def __init__(self, trigger_type):
        # List of all PGNs handled, excluding global and default
        self.trigger_type = trigger_type
        self.all_protocols = set()
        self.headers = set()
        self.triggers = []


class CodeModel:
    def __init__(self):
        self.pg_triggers = None
        self.pg_request_triggers = None
        self.pg_complex_request_triggers = None
        self.pg_command_triggers = None


class Document:
    def __init__(self):
        self.code_model = CodeModel()


def parse(model):
    doc = Document()
    code_model = CodeModel()
    code_model.pg_triggers = process_triggers(model.attributes.triggers, "PG")
    code_model.pg_request_triggers = process_triggers(model.attributes.triggers, "PGRequest")
    code_model.pg_complex_request_triggers = process_triggers(model.attributes.triggers, "PGComplexRequest")
    code_model.pg_command_triggers = process_triggers(model.attributes.triggers, "PGCommand")
    doc.code_model = code_model
    return doc


def check_header_valid(trigger):
    if not trigger.function.file_location.endswith('.h'):
        assert False, 'Trigger function %s is not in Header file (%s)' % (
            trigger.function.name, trigger.function.file_location)
    for handler in trigger.handlers:
        if not handler.function.file_location.endswith('.h'):
            assert False, 'Handler function %s is not in Header file (%s)' % (
                handler.function.name, handler.function.file_location)


def create_handler(handler):
    function_args = [param.name for param in handler.function.params]
    function_args_string = ', '.join(function_args)
    function_call = "{}::{}({})".format(handler.function.owner.name, handler.function.name,
                                        function_args_string)
    # PENDING: The conventions for Trigger/Handler code-gen are a bit confusing. For PeriodicTriggers
    # the handler is always assumed to take no arguments. For function triggers, the call is made
    # using argument names from the handler's signature (which have to exist in the trigger's signature too
    # otherwise there are compilation errors). For PGRequestTriggers / PGComplexXXTriggers the argument
    # names are taken from the trigger's signature, and if they don't match in-scope variables in the template
    # there will be compilation errors. The slightly odd exception is that for PGTriggers "parameterGroup"
    # is ALWAYS passed as the first argument no matter what the handler asked for EXCEPT for default / global handlers.
    # This seems like hidden magic to me, and I think it would be better to just pass the parameters that the handler
    # asks for.
    function_args_pg_triggers = ['parameterGroup'] + [param.name for param in handler.function.params[1:]]
    function_args_string_pg_triggers = ', '.join(function_args_pg_triggers)
    function_call_pg_triggers = "{}::{}({})".format(handler.function.owner.name, handler.function.name,
                                                    function_args_string_pg_triggers)
    new_handler = Handler(function_call, function_call_pg_triggers)
    return new_handler


def create_protocol_handler(protocol, pgn_handlers):
    protocol_handler = ProtocolHandler(protocol)
    for pgn, handlers in pgn_handlers.items():
        pg_type = pgn[:(pgn.find('PGNumber'))] + pgn[(pgn.find('PGNumber') + 13):]
        pg_handler = PGHandler(pgn, pg_type)
        for handler in handlers:
            new_handler = create_handler(handler)
            pg_handler.handlers.append(new_handler)
        protocol_handler.pg_handlers.append(pg_handler)
    return protocol_handler


def create_pg_trigger(trigger, trigger_set):
    function = trigger.function
    trigger_set.headers.add(function.file_location)
    function_stem = function.definition.rpartition('static ')[2]
    function_definition = function_stem + function.args
    handles_function_definition = function_stem.replace('void', 'bool') + "Handles" + function.args
    pg_trigger = PGTrigger(function_definition, handles_function_definition)

    # Temporary map of protocol -> pg -> handler list
    protocol_handlers = {}
    all_protocols = set()
    for handler in trigger.handlers:
        m = re.search(r'(\w+Protocol)::PGNumber', handler.arg)
        if m is not None:
            protocol = m.group(1).replace('Protocol', '')
            protocol_handlers.setdefault(protocol, {}).setdefault(handler.arg, []).append(handler)
            all_protocols.add(protocol)
            pg_trigger.all_pgns.add(handler.arg)
        elif handler.arg == 'default':
            pg_trigger.default_handlers.append(create_handler(handler))
        elif handler.arg == '':
            pg_trigger.global_handlers.append(create_handler(handler))
        trigger_set.headers.add(handler.function.file_location)
    trigger_set.all_protocols.update(all_protocols)

    for protocol in sorted(all_protocols):
        protocol_handler = create_protocol_handler(protocol, protocol_handlers[protocol])
        pg_trigger.protocol_handlers.append(protocol_handler)
    return pg_trigger


def process_triggers(triggers, trigger_type):
    trigger_set = PGTriggerSet(trigger_type)
    # Process triggers
    triggers.sort(key=lambda t: t.function.owner.name)
    for trigger in triggers:
        if trigger.arg != trigger_type:
            continue
        if trigger_type != "PG":
            assert 'pdu' in [x.name for x in trigger.function.params], \
                'HJ "PGCommand" Trigger function MUST have "pdu" as a parameter'
        check_header_valid(trigger)
        pg_trigger = create_pg_trigger(trigger, trigger_set)
        trigger_set.triggers.append(pg_trigger)

    return trigger_set
