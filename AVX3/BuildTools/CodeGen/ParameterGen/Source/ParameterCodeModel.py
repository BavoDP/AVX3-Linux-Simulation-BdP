"""The corresponding code model to a 'ParameterModel'. Parses the model into
    a friendlier model for pushing through a template."""

import sys
import math
import ParameterModel
import StandardTypes
from TypeHelpers import get_type
from TemplateHelpers import make_codename, parse_value


class PG():
    name = ""
    codename = ""
    scope = ""
    instance = ""
    checks = []
    function = ""
    protocolPG = None

class ParameterSet():
    nodeType = ""
    includes = []
    pgs = []

class CodeModel():
    parameterSets = []

class Document():
    codemodel = CodeModel()


def processParameterSets(parameterSets, customTypes, protocolPGs):
    """ Process all the parameterSets (in a list), from the ParameterModel list to the
        ParameterCodeModel format. This is primarily a flattening of the dataset so that
       templates have easy access to parmeter types, pg field names, etc.
    """
    newSets = []
    for set in parameterSets:
        newSet = ParameterSet()
        newSet.nodeType = set.nodeType
        newSet.includes = [include.path for include in set.includes]
        for pg in set.pgs:
            foundPGs = [p for p in protocolPGs if p.name == pg.name]
            if foundPGs:
                # there should only be a single matching PG
                [protocolPG] = foundPGs
                newPG = PG()
                newPG.name = protocolPG.name
                newPG.codename = protocolPG.codename
                newPG.scope = pg.scope
                newPG.instance = ''.join(ch for ch in pg.instance if ch.isalnum()) if pg.instance != 'None' else ''
                # check= is a comma separated list (will usually just be 1 item)
                # convert this to a python list, stripping whitespace around the commas.
                newPG.checks = list(map(str.strip, pg.check.split(','))) if pg.check not in [None, ''] else []
                # Convert None to "" so that the template doesn't need to handle both cases
                newPG.function = make_codename( pg.function ) if pg.function not in [None, ''] else ''
                # we reused the protocol code model for out PG field definitions
                newPG.protocolPG = protocolPG
                newSet.pgs.append(newPG)
            else:
                print(f"Error: Can't find PG definition for '{pg.name}'")

        newSets.append( newSet)

    return newSets


def parse(model, nodeType, typesDictionaries={}, protocolPGs=[]):
    customTypes = typesDictionaries
    doc = Document()

    if nodeType:
        # The nodeType command line option is present - filter the parameterSets
        parameterSets = [parameterSet for parameterSet in model.package.parameterSets if parameterSet.nodeType == nodeType]
    else:
        parameterSets = model.package.parameterSets

    doc.codemodel.parameterSets = processParameterSets(parameterSets, customTypes, protocolPGs)

    return doc