"""The corresponding code model to an 'AtributeModel'. Parses the model into
    a friendlier model for pushing through a periodic trigger interface."""

import os
from XMLBinder import String, Value

class PeriodicTrigger():
    functionDefinition = ""
    tickVarType = ""
    tickVarName = ""
    tickIDOutName = None
    handlers = []
    resetCount = 0

class PeriodicHandler():
    name = ""
    interval = 0
    offset = 0

class CodeModel():
    periodicTriggers = []
    headers = []

class Document():
    codemodel = CodeModel()


def parse(model):
    doc = Document()
    doc.codemodel.periodicTriggers, doc.codemodel.headers = processTriggers(model.attributes.triggers)
    return doc

# Process a list of handlers and add offsets to avoid handlers
# running at the same time as much as possible
def sortAndAddOffsets(handlers):
    # We want to stagger handlers to avoid handlers running on the same
    # tick as much as possible.
    # A simple algorithm for this is simply to order the handlers
    # by their interval and enumerate them, and use this number (mod their interval)
    # as their offset.
    # This isn't quite optimal, but seems to work well enough for our uses
    handlers.sort(key=lambda h: h.interval)
    for i, handler in enumerate(handlers):
        handler.offset = (i % handler.interval)

def processTriggers(triggers):
    headers = set()
    periodicTriggers = []
    # Process triggers
    for trigger in triggers:
        if trigger.arg != "Periodic":
            continue
        function = trigger.function
        headers.add(function.file_location)
        periodicTrigger = PeriodicTrigger();
        periodicTrigger.functionDefinition = function.definition.rpartition('static ')[2]+function.args
        periodicTrigger.tickVarName = function.params[0].name
        periodicTrigger.tickVarType = function.params[0].type
        if len( function.params ) > 1:
            periodicTrigger.tickIDOutName = function.params[1].name
        periodicTrigger.handlers = []
        # Add handlers
        for handler in trigger.handlers:
            headers.add(handler.function.file_location)
            periodicHandler = PeriodicHandler()
            periodicHandler.name = handler.function.owner.name + "::" + handler.function.name
            periodicHandler.interval = int(handler.arg)
            periodicTrigger.handlers.append(periodicHandler)
        # Calculate and add offsets to the handlers
        sortAndAddOffsets(periodicTrigger.handlers)
        if len(periodicTrigger.handlers) > 0:
            # Reset count will be the longest handler interval
            periodicTrigger.resetCount = periodicTrigger.handlers[-1].interval
        else:
            # Doesn't matter
            periodicTrigger.resetCount = 0
        periodicTriggers.append(periodicTrigger)
    return (periodicTriggers, list(headers))
