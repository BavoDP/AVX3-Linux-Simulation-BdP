"""The corresponding code model to a 'DiagnosticsModel'. Parses the model into
    a friendlier model for pushing through a template."""

import sys
import math
import DiagnosticsModel
import StandardTypes
from TypeHelpers import get_type

accessMap = {
    "readonly" : "ReadOnly",
    "readwrite" : "ReadWrite"
    }

kindMap = {
    "value" : "Value",
    "level" : "Level",
    "text"  : "Text",
    "source" : "Source",
    "groupedsource" : "GroupedSource",
    "manualsource" : "ManualSource",
    "xcpesource" : "XCPESource",
}

sourceTypeMap = {
    "value" : "",
    "level" : "",
    "text"  : "",
    "source" : "AVX3",
    "groupedsource" : "AVX3",
    "manualsource" : "AVX3",
    "xcpesource" : "XCPE",
}

class Item():
    cppDatatype = ""
    nativeCppDatatype = ""
    csDatatype = ""
    width = 0
    name = ""
    label = ""
    collectionName = ""
    codename = ""
    kind = ""
    sourceType = ""
    asRange = False
    csDiagnosticType = ""
    dataTypeKind = ""
    diagnosticCode = ""
    description = ""
    priority = -1
    doBackgroundRetrieval = False

    def __init__(self):
        self.location = ''
        self.parent_location = ''
        self.is_instance_based = False

class Collection():
    name = ""
    description = ""
    label = ""
    codename = ""
    hasAVX3Sources = False
    hasXCPESourceDiagnostics = False
    items = []
    collections = []

class CodeModel():
    name = ""
    description = ""
    collections = []
    allItems = []
    allCollections = []
    includes = []
    xmlIncludes = {}

class Document():
    codemodel = CodeModel()

def parse(model, typesDictionaries={}):
    customTypes = typesDictionaries
    doc = Document()

    doc.codemodel.name = model.diagnostics.name
    doc.codemodel.description = model.diagnostics.description

    doc.codemodel.includes = [getattr(include, 'path') for include in model.diagnostics.includes]

    doc.codemodel.xmlIncludes = {}

    doc.codemodel.collections = processCollections(model.diagnostics.collections, customTypes, doc.codemodel, model.diagnostics.templates)

    sourceTypes = [item.sourceType for item in doc.codemodel.allItems if item.location != 'nullptr']
    doc.codemodel.hasAVX3SourceDiagnostics = 'AVX3' in sourceTypes
    doc.codemodel.hasDanfossECSSourceDiagnostics = model.diagnostics.hasDanfossECSSourceDiagnostics
    doc.codemodel.hasCorvusESSSourceDiagnostics = model.diagnostics.hasCorvusESSSourceDiagnostics
    doc.codemodel.hasHJECSSourceDiagnostics = model.diagnostics.hasHJECSSourceDiagnostics

    doc.codemodel.hasXCPESourceDiagnostics = 'XCPE' in sourceTypes

    sourceKinds = [item.kind for item in doc.codemodel.allItems if item.location != 'nullptr']
    doc.codemodel.hasValueDiagnostics = 'Value' in sourceKinds
    doc.codemodel.hasLevelDiagnostics = 'Level' in sourceKinds
    doc.codemodel.hasTextDiagnostics = 'Text' in sourceKinds

    doc.codemodel.hasSourceDiagnostics = doc.codemodel.hasAVX3SourceDiagnostics or \
                                         doc.codemodel.hasDanfossECSSourceDiagnostics or \
                                         doc.codemodel.hasCorvusESSSourceDiagnostics or \
                                         doc.codemodel.hasHJECSSourceDiagnostics or \
                                         doc.codemodel.hasXCPESourceDiagnostics

    return doc

def processCollections(collections, customTypes, codemodel, templates):
    """ Process all the collections of items from the DiagnosticsModel into the
        DiagnosticsCodeModel format.
    """
    newCollections = []
    for c in collections:
        newCollection = Collection()
        newCollection.items = []
        newCollection.name = c.name
        newCollection.label = c.label
        newCollection.codename = c.codename
        newCollection.description = c.description
        for content in c.contents:
            addContent(content, newCollection, templates, customTypes, codemodel.xmlIncludes )
        for item in c.items:
            newItem = processItem( item, c.name, customTypes, codemodel.xmlIncludes )
            newItem.parent_location = item.parentLocation
            newItem.is_instance_based = item.isInstanceBased
            newCollection.items.append( newItem )
        # Loop again to get *all* items, included those from the template
        for item in newCollection.items:
            codemodel.allItems.append( item )
            if item.sourceType == 'AVX3':
                newCollection.hasAVX3SourceDiagnostics = True
            elif item.sourceType == 'XCPE':
                newCollection.hasXCPESourceDiagnostics = True
        newCollection.collections = processCollections(c.collections, customTypes, codemodel, templates)
        if len(newCollection.items)!=0 or len(newCollection.collections) != 0:
            newCollections.append(newCollection)
        if len(newCollection.items)!=0:
            codemodel.allCollections.append(newCollection)
    return newCollections

def addContent( content, codeModelCollection, templates, customTypes, xmlIncludes ):
    # Find the template
    matching_templates = [ t for t in templates if t.name == content.template ]
    if len(matching_templates)==0:
        raise AttributeError("Template "+content.template+" is not defined!")
    elif len(matching_templates)>1:
        raise AttributeError("Template "+content.template+" has multiple definitions!")
    template = matching_templates[0]
    for item in template.items:
        newItem = processItem( item, codeModelCollection.name, customTypes, xmlIncludes )
        newItem.code = content.codePrefix + item.code
        newItem.label = content.labelPrefix + item.label
        newItem.location = content.locationPrefix + item.location
        newItem.parent_location = content.parentLocation
        newItem.is_instance_based = content.isInstanceBased
        codeModelCollection.items.append( newItem )


def getCsDiagnosticType(kind, asRange, csDatatype, typeInfo, xmlIncludes):

    def makeXmlName( genericClass, type1, type2=""):
        return genericClass + "Of" + type1.replace('.','').replace('HamJetTypes','') + \
                                   type2.replace('.','').replace('HamJetTypes','')

    # Register the use of a C# class, specifying the base name and up to two type parameters
    # Automatically adds to the list of xmlIncludes and returns the full class name
    def useClass( baseName, type1 = '', type2 = ''):
        classType = ""
        if not type1 == '' and not type2 == '':
            classType += baseName + '<' + type1 + ', '+type2+'>'
            xmlName = makeXmlName(baseName, type1, type2)
        elif not type1 == '':
            classType += baseName +'<' + type1 +'>'
            xmlName = makeXmlName(baseName, type1)
        else:
            classType = baseName
            xmlName = baseName
        xmlIncludes.update({classType: xmlName})
        return classType

    if kind == 'level':
        useClass("NumericDataValue", csDatatype, csDatatype+".Values")
        if asRange:
            return useClass("LevelDiagnosticRange", csDatatype, csDatatype+".Values")
        else:
            return useClass("LevelDiagnostic", csDatatype, csDatatype+".Values")
    elif kind == 'text':
        if asRange:
            raise AttributeError("Text Diagnostic cannot be 'asRange'!")
        useClass("TextDataValue")
        return useClass("TextDiagnostic")
    elif 'source' in kind:
        if asRange:
            raise AttributeError("Source Diagnostic cannot be 'asRange'.. YET (feel free to implement it")
        if typeInfo['kind'] == 'enum' and csDatatype.endswith('FlagID'):
            useClass( "FlagsDataValue", csDatatype )
            return useClass( "FlagsSourceDiagnostic", csDatatype)
        elif typeInfo['kind'] == 'enum':
            useClass( "EnumDataValue", csDatatype)
            return useClass("EnumSourceDiagnostic", csDatatype)
        elif typeInfo['type'] == 'bool':
            return useClass("BooleanSourceDiagnostic")
        elif typeInfo['kind'] == 'native':
            return useClass("UnsignedIntegerSourceDiagnostic")
        else:
            useClass( "NumericDataValue", csDatatype, csDatatype+".Values")
            return useClass("NumericSourceDiagnostic", csDatatype, csDatatype+".Values")
    else:
        if asRange:
            raise AttributeError("Value Diagnostic cannot be 'asRange'.. YET (feel free to implement it")
        if typeInfo['kind'] == 'enum' and csDatatype.endswith('FlagID'):
            useClass( "FlagsDataValue", csDatatype)
            return useClass("FlagsDiagnostic", csDatatype)
        elif typeInfo['kind'] == 'enum':
            useClass( "EnumDataValue", csDatatype)
            return useClass("EnumDiagnostic", csDatatype)
        elif typeInfo['type'] == 'bool':
            return useClass("BooleanDiagnostic")
        elif typeInfo['csType'] == "HamJet.Types.HJTypes.IPv4Address":
            # PENDING - this is a bit of a kludge to allow retrieving IPv4Addresses packed as a uint32
            # Ideally would be replaced with a generic mechanism for retrieving structs as diagnostics
            useClass( "IPv4AddressDataValue" )
            return useClass("IPv4AddressDiagnostic")
        elif typeInfo['kind'] == 'native':
            return useClass("UnsignedIntegerDiagnostic")
        else:
            useClass( "NumericDataValue", csDatatype, csDatatype+".Values")
            return useClass("NumericDiagnostic", csDatatype, csDatatype+".Values")

def processItem(item, collectionName, customTypes, xmlIncludes):
    newItem = Item()
    newItem.name = item.name
    newItem.collectionName = collectionName
    newItem.label = item.label
    newItem.codename = item.codename
    newItem.priority = item.priority
    newItem.doBackgroundRetrieval = item.doBackgroundRetrieval
    if not item.access in accessMap.keys():
        raise AttributeError("Incorrect access type "+item.access)
    newItem.access = accessMap[item.access]
    newItem.code = item.code
    newItem.location = item.location
    newItem.description = item.description
    if not item.kind in kindMap.keys():
        raise AttributeError("Incorrect kind "+item.kind)
    newItem.kind = kindMap[item.kind]
    newItem.sourceType = sourceTypeMap[item.kind]
    newItem.asRange = item.asRange
    # Compute type info (if required)
    if len(customTypes) > 0:
        # Type(s) Definitions have been supplied...
        typeInfo = get_type(item.type, customTypes)
        if typeInfo != None:
            newItem.cppDatatype = typeInfo['type']
            newItem.csDatatype = typeInfo['csType']
            newItem.dataTypeKind = typeInfo['kind']
            newItem.width = typeInfo['width']
            newItem.csDiagnosticType = getCsDiagnosticType(item.kind, item.asRange, newItem.csDatatype, typeInfo, xmlIncludes)
        if len(item.nativeType) > 0:
            typeInfo = get_type(item.nativeType, customTypes)
            if typeInfo != None:
                newItem.nativeCppDatatype = typeInfo['type']
    return newItem
