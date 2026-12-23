"""The corresponding code model to a 'ProtocolModel'. Parses the model into
    a friendlier model for pushing through a template."""

import sys
import math
import ProtocolModel
import StandardTypes
from TypeHelpers import get_type
from TemplateHelpers import make_codename, make_pyfriendly, parse_value

class Field():
    def __init__(self):
        self.cppDatatype = ""
        self.csDatatype = ""
        self.pyDatatype = "" # Identical to csDatatype where relevant, except for the special MessageFormat.
        # Where not relevant it will be left as ""
        self.pyDefault = "None"
        self.width = 0
        # Note that the 'bigEndian' attribute is only used for Fill fields. Real fields use the endianess of the underlying type.
        self.bigEndian = False
        self.count = 1
        self.capacity = None
        self.isParameterPair = False
        self.name = ""
        self.fieldno = None
        self.instancename = ""
        self.codename = ""
        self.kind = "native"
        self.typedef = ""
        self.fieldtype = "field"
        self.isSigned = False
        self.isSentNonArg = False
        self.isUnsentArg = False
        self.converter = ""
        self.printFormat = ""
        self.fixedValue = {"cpp":"", "cs":"", "py":""}
        self.defaultValue = {"cpp":"", "cs":"", "py":""}
        self.description = ""
        self.publish = "True"
        # 'comment' is only used in 'Extension' Everything else uses description
        self.comment = ""

class Packet():
    name = ""
    codename = ""
    packtype = ""           # ParameterGroup or FormattedMessage
    encodedsize = 0         # Number of bytes
    validEncodedSizes = [0] # Options for smaller numbers of bytes (to support Protocol Extensions)
    blobSizeString = ""
    sizeZeroBlob = None
    fields = []
    fieldsString = {"cpp":"", "cs":"", "py":""}

class ParameterGroup(Packet):
    #direct attributes
    number = 0
    priority = 7
    numbername = ""
    rxers = ""
    txers = ""
    #elements
    description = ""
    isFastPacket = False
    isMultiFrame = False
    hasParameterPairs = False
    isdummy = False
    packtype = "ParameterGroup"
    inGroup = False
    rate = ""
    publish = "True"

# Only supports NMEA0183Sentence
class Sentence(Packet):
    identifierName = ""
    identifier = ""
    fieldFormat = ""
    sentenceFields = []
    packtype = ""
    isdummy = False

class FormattedMessage(Packet):
    fmt = ""
    length = 0
    packtype = "FormattedMessage"

class Collection():
    pgns = []
    name = ""
    first = 0
    last = 0
    description = ""
    publish = "True"

class GroupFunction:
    def __init__(self, pgns):
        self.first = pgns[0]
        self.pgns = pgns
        for pgn in pgns:
            if pgn.fields[0].fixedValue == '':
                raise RuntimeError("PGN '{}' was determined to be part of a GroupFunction but field[0] '{}' has no fixedValue attribute set!"
                                    .format(pgn.name, pgn.fields[0].name))
        self.shortest = min( [ (pgn, pgn.encodedsize) for pgn in pgns ], key=lambda x: x[1])[0]

class CodeModel():
    name = ""
    version = 0.0
    patch = "0"
    description = ""
    collections = []
    pgns = []
    msgs = FormattedMessage
    sentences = Sentence
    enforceFullSingleFrames = False
    fill = 1

class Document():
    codemodel = CodeModel()


def parse(model, typesDictionaries={}):
    customTypes = typesDictionaries
    doc = Document()

    doc.codemodel.name = model.protocol.name
    doc.codemodel.codename = model.protocol.codename
    doc.codemodel.version = model.protocol.version
    doc.codemodel.patch = model.protocol.patch
    doc.codemodel.description = model.protocol.description
    doc.codemodel.enforceFullSingleFrames = model.protocol.enforceFullSingleFrames
    doc.codemodel.fill = model.protocol.fill

    #PENDING:(WLF:) At this stage, Protocols have EITHER msgs OR pgns + collections
    # Collections of MSGs are not allowed...
    doc.codemodel.sentences = processSentences(model.protocol.sentences, customTypes)
    doc.codemodel.msgs = processMSGs(model.protocol.msgs, customTypes)
    doc.codemodel.pgns, doc.codemodel.collections = processProtocol(model.protocol, customTypes)
    doc.groupfunctions = addGroupFunctions(doc.codemodel.pgns + [pgn for collection in doc.codemodel.collections for pgn in collection.pgns])
    return doc


# Translation functions:
# Must take field (as input), argsDict (to append to), customTypes(input)
# Must return a list of new fields
def createFieldFromBoolean(field, argsDict, customTypes):
    newField = Field()
    newField.fieldtype = "field"
    newField.name = field.name
    newField.codename = field.codename
    newField.fieldno = field.fieldno
    newField.description = field.description
    newField.instancename = getInstanceName(newField.codename)
    # Python Booleans need 'True' and 'False' (capitalized)
    newField.fixedValue = {"cpp": field.fixedValue, "cs": field.fixedValue, "py": field.fixedValue.capitalize()}
    newField.defaultValue = {"cpp": field.defaultValue, "cs": field.defaultValue, "py": field.defaultValue.capitalize()}
    newField.converter = field.converter
    newField.printFormat = field.printFormat

    computeTypes(newField, "bool", customTypes)

    if field.fixedValue == "":
        argsDict["cpp"] += newField.cppDatatype + " " + newField.instancename + ", "
        argsDict["cs"] += newField.csDatatype + " " + newField.instancename + ", "
        if field.defaultValue != "":
            argsDict["py"] += newField.instancename + "=" + newField.defaultValue['py'] + ", "
        else:
            argsDict["py"] += newField.instancename + "=" + newField.pyDefault + ", "
    return [newField]

def getInitialisers( value, kind, cppDatatype, csDatatype, pyDatatype ):
    result = {"cpp":"", "cs":"", "py":""}
    if value != "":
        try:
            # We don't actually use the output of parse_value() - but we MUST call
            # it to check that the string is a valid numeric literal.
            # Really we're looking for any exceptions rather than for the actual output...
            _ = parse_value(value)
            result["cpp"] = value
            result["cs"] = value
            result["py"] = value
        except ValueError:
            # Not an int
            specialValue = make_codename( value )
            pySpecialValue = make_pyfriendly( specialValue )
            if kind == "enum":
                result["cpp"] = f"{cppDatatype}::{specialValue}"
                result["cs"] = f"{csDatatype}.{specialValue}"
                result["py"] = f"{pyDatatype}.{pySpecialValue}"
            elif kind == "typedef":
                result["cpp"] = f"{cppDatatype}::Values::{specialValue}"
                result["cs"] = f"new {csDatatype}( {csDatatype}.Values.{specialValue} )"
                result["py"] = f"{pyDatatype}.Values.{pySpecialValue}"
            else:
                result["cpp"] = value
                result["cs"] = value
                if pyDatatype == "bool":
                    result["py"] = value.capitalize()
                else:
                    result["py"] = pySpecialValue
    return result

def createFieldFromField(field, argsDict, customTypes):
    newField = Field()
    newField.fieldtype = "field"
    newField.name = field.name
    newField.codename = field.codename
    newField.fieldno = field.fieldno
    newField.description = field.description
    newField.instancename = getInstanceName(newField.codename)
    newField.width = field.width
    newField.isParameterPair = field.isParameterPair
    newField.converter = field.converter
    newField.printFormat = field.printFormat
    newField.publish = field.publish

    computeTypes(newField, field.type, customTypes)

    newField.fixedValue = getInitialisers( field.fixedValue, newField.kind,
        newField.cppDatatype,
        newField.csDatatype,
        newField.pyDatatype)

    newField.defaultValue = getInitialisers( field.defaultValue, newField.kind,
        newField.cppDatatype,
        newField.csDatatype,
        newField.pyDatatype)

    if field.fixedValue == "":
        argsDict["cpp"] += newField.cppDatatype + " " + newField.instancename + ", "
        argsDict["cs"] += newField.csDatatype + " " + newField.instancename + ", "
        if field.defaultValue != "":
            argsDict["py"] += newField.instancename + "=" + newField.defaultValue['py'] + ", "
        else:
            argsDict["py"] += newField.instancename + "=" + newField.pyDefault + ", "
    return [newField]

def createFieldFromUntypedField(field, argsDict, customTypes):
    newField = Field()
    newField.fieldtype = "field"
    newField.isParameterPair = field.isParameterPair
    newField.name = field.name
    newField.codename = field.codename
    newField.fieldno = field.fieldno
    newField.description = field.description
    newField.instancename = getInstanceName(newField.codename)
    # Should be no special treatment required for any language...
    newField.fixedValue = {"cpp": field.fixedValue, "cs": field.fixedValue, "py": field.fixedValue}
    newField.defaultValue = {"cpp": field.defaultValue, "cs": field.defaultValue, "py": field.defaultValue}
    newField.converter = field.converter
    newField.printFormat = field.printFormat
    newField.publish = field.publish

    computeTypes(newField, str(field.width), customTypes)

    if field.fixedValue == "":
        argsDict["cpp"] += newField.cppDatatype + " " + newField.instancename + ", "
        argsDict["cs"] += newField.csDatatype + " " + newField.instancename + ", "
        if field.defaultValue != "":
            argsDict["py"] += newField.instancename + "=" + newField.defaultValue['py'] + ", "
        else:
            argsDict["py"] += newField.instancename + "=" + newField.pyDefault + ", "
    return [newField]

def createValueArrays( value, field, length ):
    values = value.split(",")
    if len(values) != 1 and len(values) != length:
        raise RuntimeError("""Length of fixedValue list is {} but expected {}. fieldValue must specify
                           either one value, or a comma separated list of the same length as the array."""
                           .format(len(values), length))

    if len( values ) == 1:
        if values[0] == "0":
            # Zero-initialisation - this is slightly different for each language...
            result = { "cpp":"{}", "cs":"", "py":f"[0] * {length}" }
        else:
            # else - pack the array with the value repeated...
            initialisers = getInitialisers( values[0], field.kind, field.cppDatatype, field.csDatatype, field.pyDatatype )
            result = { "cpp":"{ " + ", ".join( [initialisers["cpp"]] * length) + " }",
                       "cs":"{ " + ", ".join( [initialisers["cs"]] * length) + " }",
                       "py":f"[{initialisers['py']}] * {length}" }
    else:
        result = { "cpp":"{ ", "cs":"{ ", "py":"[ " }
        for value in values:
            initialisers = getInitialisers( value, field.kind, field.cppDatatype, field.csDatatype, field.pyDatatype )
            result["cpp"] += initialisers["cpp"] + ", "
            result["cs"]  += initialisers["cs"] + ", "
            result["py"]  += initialisers["py"] + ", "
        # Need to remove the last ", "
        result["cpp"] = result["cpp"][0:-2] + " }"
        result["cs"]  = result["cs"][0:-2] + " }"
        result["py"]  = result["py"][0:-2] + " ]"

    return result

def createFieldsFromArray(array, argsDict, customTypes):
    newField = Field()
    newField.fieldtype = "array"
    newField.name = array.name
    newField.codename = array.codename
    newField.fieldno = array.fieldno
    newField.instancename = getInstanceName(newField.codename)
    newField.width = array.width
    newField.converter = array.converter
    newField.printFormat = array.printFormat
    newField.publish = array.publish

    computeTypes(newField, array.type, customTypes)

    if array.fixedValue != "":
        newField.fixedValue = createValueArrays(array.fixedValue, newField, array.count)
    if array.defaultValue != "":
        newField.defaultValue = createValueArrays(array.defaultValue, newField, array.count)
    # Add the signifier that it is an array to the type - but do this AFTER we've used it without this for Fixed / Default Value generation
    # PENDING:(WLF:) This is bollocks IMHO. We add these things then have to remember to remove them in pretty much 90% of all cases where we use these.
    # We're probably way better off just adding it explicitly where we actually need to...
    newField.csDatatype += "[]"
    newField.cppDatatype += "*"
    newField.count = array.count

    lengthField = Field()
    lengthField.fieldtype = "field"
    lengthField.csDatatype = "uint"
    lengthField.cppDatatype = "uint32_t"
    lengthField.instancename = "num" + newField.codename
    lengthField.isUnsentArg = True

    if array.fixedValue == "":
        argsDict["cpp"] += "const " + newField.cppDatatype + " " + newField.instancename + ", "
        argsDict["cpp"] += lengthField.cppDatatype + " " + lengthField.instancename + ", "
        argsDict["cs"] += newField.csDatatype + " " + newField.instancename + ", "
        argsDict["cs"] += lengthField.csDatatype + " " + lengthField.instancename + ", "
        if array.defaultValue != "":
            argsDict["py"] += newField.instancename + "=" + newField.defaultValue['py'] + ", "
        else:
            # Note that python doesn't care about lengthField!
            argsDict["py"] += newField.instancename + "=[" + newField.pyDefault + f"] * {array.count}, "

    return [newField, lengthField]

def createFieldFromFill(field, argsDict, customTypes):
    newField = Field()
    newField.fieldtype = "fill"
    newField.name = ""
    newField.codename = ""
    newField.fieldno = field.fieldno
    newField.description = "fill"
    newField.instancename = ""
    newField.width = field.width
    newField.bigEndian = field.bigEndian
    newField.isSentNonArg = True
    newField.fixedValue = {"cpp":"", "cs":"", "py":""}
    newField.publish = field.publish
    return [newField]

def createFieldFromExtension(field, argsDict, customTypes):
    newField = Field()
    newField.fieldtype = "extension"
    newField.name = ""
    newField.codename = ""
    newField.description = "extension"
    newField.instancename = ""
    newField.fixedValue = {"cpp":"", "cs":"", "py":""}
    newField.publish = field.publish
    newField.comment = field.comment
    newField.isUnsentArg = True
    return [newField]

def createFieldFromBlob(field, argsDict, customTypes):
    newField = Field()
    newField.fieldtype = "blob"
    newField.name = field.name
    newField.codename = field.codename
    newField.fieldno = field.fieldno
    newField.description = field.description
    newField.instancename = getInstanceName(newField.codename)
    newField.count = field.count
    newField.capacity = field.capacity
    newField.fixedValue = {"cpp":"", "cs":"", "py":""}
    newField.publish = field.publish
    # PENDING - not supporting default value for Blobs
    # If you need it, implement it!
    computeTypes(newField, "blob", customTypes)
    argsDict["cpp"] += newField.cppDatatype + "* " + newField.instancename + ", "
    argsDict["cs"] += newField.csDatatype + " " + newField.instancename + ", "
    argsDict["py"] += newField.instancename + "=None, "
    return [newField]

def createFieldFromString(field, argsDict, customTypes):
    # exists so that string elements don't throw warnings without having
    # special handling in the loop. We don't actually create fields from strings.

    return []

translationFunctions = {
    "<class 'ProtocolModel.Boolean'>": createFieldFromBoolean,
    "<class 'ProtocolModel.Field'>": createFieldFromField,
    "<class 'ProtocolModel.UntypedField'>": createFieldFromUntypedField,
    "<class 'ProtocolModel.Array'>": createFieldsFromArray,
    "<class 'ProtocolModel.Fill'>": createFieldFromFill,
    "<class 'ProtocolModel.Blob'>": createFieldFromBlob,
    "<class 'ProtocolModel.Extension'>": createFieldFromExtension,
    "<class 'str'>": createFieldFromString,
}

# Helper functions:
def processPacket(packet):
    """ Call this to calculate the encoded size of a packet """
    width = 0
    validSizes = []
    for field in packet.fields:
        if not field.isUnsentArg or field.fieldtype == "extension":
            if field.fieldtype == "blob":
                packet.blobSizeString += " + " + field.codename + "->Count()"
                if field.count == 0:
                    if packet.sizeZeroBlob != None:
                        raise RuntimeError("More than one blob with count=0 in packet {}".format(packet.name));
                    else:
                        packet.sizeZeroBlob = field
                else:
                    width += 8 * field.count
            else:
                if field.fieldtype == "extension":
                    validSizes.append( int( math.ceil( float( width ) / 8 ) ) )
                else:
                    # note: field.count is 1 unless set otherwise...
                    width += field.width * field.count

    packet.width = width
    packet.encodedsize = int(math.ceil(float(width)/8))
    validSizes.append( packet.encodedsize )
    packet.validEncodedSizes = validSizes

def flattenFields(packet, customTypes, packtype):
    """ Flattens the fields of a packet using the translationFunctions dictionary """
    flatFields = []
    if packtype == "FormattedMessage":
            flatFields.extend(addFormattedMessageFields(packet))
    argsDict = {"cpp":"", "cs":"", "py":""}
    for element in packet._ordered:
        elementType = str(type(element))
        if elementType in translationFunctions.keys():
            newItem = translationFunctions[elementType](element, argsDict, customTypes)
            flatFields.extend(newItem)
        else:
            print("WARNING: No translation function in CodeModel for elements of type", elementType)
    # strip the final ", " from argsDict:
    argsDict["cpp"] = argsDict["cpp"][0:-2]
    argsDict["cs"] = argsDict["cs"][0:-2]
    argsDict["py"] = argsDict["py"][0:-2]
    return flatFields, argsDict

def computeTypes(newField, fieldType, customTypes):
    """ Computes the types for the newField based on the given type and the
        customTypes dictionary

        :param str fieldType: The name of the field type, or for untyped fields, a string containing the bit-width.
    """
    thistype = get_type(fieldType, customTypes)
    if not thistype == None:
        newField.cppDatatype = thistype['type']
        newField.csDatatype = thistype['csType']
        try:
            newField.pyDatatype = thistype['pyType']
        except:
            newField.pyDatatype = "int"
        newField.kind = thistype['kind']
        if newField.kind != "struct":
            newField.isSigned = thistype['signed']
            newField.pyDefault = thistype['pyDefault']
            if not hasattr(newField, "width") or newField.width == 0 or newField.width is None:
                newField.width = thistype['width']
            if newField.kind == "native" and newField.cppDatatype != "bool" and newField.width not in [8, 16, 32, 64]:
                # We only set 'max' and 'min' if the field width is DIFFERENT from
                # the base - This is so we don't print out a Max and Min for EVERYTHING.
                # There's no point having a massive chunk of "static const uint8_t MaxFoo = UINT8_MAX;"
                # things cluttering up the place...
                if newField.isSigned:
                    newField.max = (1 << (newField.width - 1)) -  1
                    newField.min = -1 * (newField.max +  1)
                else:
                    newField.max = (1 << newField.width) - 1
                    newField.min = 0
            else:
                # Width set by XML to same as base type
                pass
        else:
            newField.width = thistype['width']
        if newField.kind == "typedef":
            newField.typedef = thistype['valuetype']

def addFormattedMessageFields(packet):
    """ Formatted Messages have extra format and length fields. This adds them. """
    lengthField = Field()
    lengthField.isSentNonArg = True
    lengthField.name = "Length"
    lengthField.codename = "Length"
    lengthField.cppDatatype = "uint32_t"
    lengthField.csDatatype ="uint"
    lengthField.fieldtype = "field"
    lengthField.isSigned = False
    lengthField.kind = "native"
    lengthField.width = 32

    formatField = Field()
    formatField.isSentNonArg = True
    formatField.name = "Format"
    formatField.codename = "Format"
    formatField.cppDatatype = "BaseProtocol::MessageFormat"
    formatField.csDatatype ="BaseProtocol.MessageFormat"
    formatField.pyDatatype = "MessageFormat"
    formatField.fieldtype = "field"
    formatField.isSigned = False
    formatField.kind = "enum"
    formatField.width = 32
    # note that the lengthField MUST be the first field of a formatted message
    return [lengthField, formatField]

def getInstanceName(codename):
    """ Makes a code-friendly name for an instance of a variable that is different from
    the name of the variable. Eg "GUID"->"guid", "test"->"_test"
    """
    newName = codename.lower()
    if newName == codename:
        newName = "_" + codename
    return newName

# Processing functions:
def processSentences(sentences, customTypes):
    """ Process all the Sentences in a list, from the ProtocolModel format
        to the ProtocolCodeModel format.
    """
    newSentences = []
    identicalFields = ["description", "identifier", "fieldFormat"]
    nextNumber = 0
    for s in sentences:
        newSentence = Sentence()
        for f in identicalFields:
            setattr(newSentence, f, getattr(s, f))
        newSentence.name = s.name
        newSentence.codename = s.codename
        newSentence.number = nextNumber
        newSentence.identifierName = newSentence.codename
        newSentence.fields, newSentence.fieldsString = flattenFields(s, customTypes, newSentence.packtype)

        newSentence.sentenceFields = newSentence.fieldFormat.split(',')

        nextNumber = nextNumber + 1
        processPacket(newSentence)
        newSentences.append(newSentence)

    newSentence = Sentence()
    newSentence.number = nextNumber
    newSentence.codename = "Count"
    newSentence.identifierName = newSentence.codename
    newSentence.description = "Marks the number of sentences"
    newSentence.isdummy = True
    newSentences.append(newSentence)

    newSentence = Sentence()
    newSentence.number = nextNumber
    newSentence.codename = "Unknown"
    newSentence.identifierName = newSentence.codename
    newSentence.description = "Unknown Sentence"
    newSentence.isdummy = True
    newSentences.append(newSentence)

    return newSentences

def processMSGs(msgs, customTypes):
    """ Process all the FormattedMessages in a list, from the ProtocolModel format
        to the ProtocolCodeModel format.
    """
    newMSGs = []
    identicalFields = ["description", "fmt"]
    for m in msgs:
        newMSG = FormattedMessage()
        for f in identicalFields:
            setattr(newMSG, f, getattr(m, f))
        newMSG.name = m.name
        newMSG.codename = m.codename
        newMSG.fields, newMSG.fieldsString = flattenFields(m, customTypes, newMSG.packtype)
        processPacket(newMSG)
        newMSGs.append(newMSG)

    return newMSGs


def processPGNs(pgns, customTypes, firstNumber =None):
    """ Process all the pgns in a list, from the ProtocolModel pgn list to the
        ProtocolCodeModel format.
    """
    newPGs = []
    identicalFields = ["description", "number", "priority", "isFastPacket", "isMultiFrame", "hasParameterPairs", "rate", "publish"]
    nextNumber = firstNumber
    for p in pgns:
        newPG = ParameterGroup()
        for f in identicalFields:
            setattr(newPG, f, getattr(p, f))
        newPG.fields, newPG.fieldsString = flattenFields(p, customTypes, newPG.packtype)
        newPG.name = p.name
        newPG.codename = p.codename
        newPG.numbername = "PGN" + newPG.codename
        newPG.rxers = ','.join([ make_codename(rxer) for rxer in p.rxers.split(',')])
        newPG.txers = ','.join([ make_codename(txer) for txer in p.txers.split(',')])
        if newPG.number is None:
            assert nextNumber is not None, "Must have a starting PG Number for auto-assignment"
            newPG.number = nextNumber
        else:
            nextNumber = p.number
        nextNumber = nextNumber + 1
        newPG.description += ": " + hex(newPG.number)
        processPacket(newPG)
        newPGs.append(newPG)

    return newPGs


def processCollections(collections, customTypes):
    """ Process all the collections of pgns from the ProtocolModel into the
        ProtocolCodeModel format.
    """
    newCollections = []
    identicalFields = ["name", "first", "last", "description", "publish"]
    for c in collections:
        newCollection = Collection()
        for f in identicalFields:
            setattr(newCollection, f, getattr(c, f))
        # Go through the PGs in the collection and assign values
        newPGs = processPGNs(c.pgns, customTypes, c.first)
        # Append the 'Last' if required
        if c.last is not None:
            # Before appending the 'Last', let's check the range.
            if newPGs[-1].number > c.last:
                raise Exception("{0} exceeds the last PGN in {1} collection".format(newPGs[-1].numbername, newCollection.name))

            newPG = ParameterGroup()
            newPG.number = c.last
            newPG.numbername = "PGN" + make_codename( c.codename ) + "Last"
            newPG.description = None
            newPG.isdummy = True
            newPG.fields = []
            newPGs.append(newPG)

        newCollection.pgns= newPGs
        newCollections.append(newCollection)

    return newCollections

def addGroupFunctions(pgns):
    seen = {}

    for pg in pgns:
        if not pg.isdummy:
            seen.setdefault(pg.number, []).append(pg)

    groups = []
    for pgnGroup in seen.values():
        if len(pgnGroup) > 1:
            group = GroupFunction(pgnGroup)

            for pg in pgnGroup:
                pg.inGroup = True
                pg.group = group
            groups.append(group)

    return groups

def processProtocol(protocol, customTypes):
    newPGs = processPGNs(protocol.pgns, customTypes)
    newCollections = processCollections(protocol.collections, customTypes)
    if protocol.use11bitPGN:
        for pg in newPGs:
            pg.number |= 0x80000000
    if len(newPGs) > 0 or len(newCollections) > 0:
        newPG = ParameterGroup()
        newPG.numbername = "PGNumberInvalid"
        newPG.number = 0xFFFFFF
        newPG.description = "An invalid PGN for internal use"
        newPG.description += ": " + hex(newPG.number)
        newPG.isdummy = True
        newPGs.append(newPG)

    return newPGs, newCollections
