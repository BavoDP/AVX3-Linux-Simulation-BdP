"""The corresponding code model to a 'TypesModel'. Parses the model into
    a friendlier model for pushing through a template."""

import sys
import math
from fractions import Fraction
import TypesModel
import StandardTypes
from TypeHelpers import try_get_type
from typing import Dict, List


class Comment():
    def __init__(self, comment):
        self.comment = comment

class Entry():
    def __init__(self, name, codename, value, comment, description, valid, inrange, abbreviation):
        self.name = name
        self.codename = codename
        self.value = value
        self.comment = comment
        self.description = description
        self.valid = valid
        self.inrange = inrange
        self.abbreviation = abbreviation

# Enumerated Types
class Enum():
    def __init__(self, name, codename, datatype, width, bigEndian, comment, isSigned, csType, default):
        self.name = name
        self.codename = codename
        self.entries = []
        self.datatype = datatype
        self.csType = csType
        self.isSigned = isSigned
        self.width = width
        self.comment = comment
        self.pyDefault = ""
        self.hasAbbreviations = False
        self.default = default
        self.bigEndian = bigEndian

# Numeric Types
class Type():
    def __init__(self, name, codename, datatype, value, units, unitsASCII, encoding,
                 comment, width, offset, safe, default, bigEndian):
        self.name = name
        self.codename = codename
        self.datatype = datatype
        self.csType = ""
        self.isSigned = 0
        self.value = value
        self.units = units
        self.unitsASCII = unitsASCII
        self.encoding = encoding
        self.comment = comment
        self.entries = []
        self.width = width
        self.minimum = 0
        self.maximum = 0
        self.nominalMinimum = 0
        self.nominalMaximum = 0
        self.span = 0
        self.offset = offset
        self.scale = 0
        self.multiplier = 0
        self.divisor = 0
        self.safe = safe
        self.default = default
        self.bigEndian = bigEndian
        self.abbreviation = ""

# Structured Types
class StructEntry():
    def __init__(self, name: str, value: str):
        self.name = name
        self.value = value

class Struct():
    def __init__(self, name: str, comment: str, codename: str, reflection: bool, aggregate: bool):
        self.name = name
        self.comment = comment
        self.codename = codename
        self.fields = []
        self.entrys = []
        self.reflection = reflection
        self.aggregate = aggregate

    @property
    def width(self):
        '''The width of a struct is simply the sum of the contained field's widths.'''
        return sum([field.width for field in self.fields])

    def get_type_to_fields_dict(self) -> Dict[str, List[str]]:
        '''Returns a dictionary mapping typename to list of all fields with that type.'''
        type_to_fields = {}
        for field in self.fields:
            type_to_fields.setdefault(field.type, [])
            type_to_fields[field.type].append(field)
        return type_to_fields

class Field():
    def __init__(self, name: str, codename: str, bigEndian: bool, typeinfo: dict):
        self.name = name
        self.codename = codename
        self.csType = typeinfo['csType']
        self.type = typeinfo['type']
        self.kind = typeinfo['kind']
        # Width and endianness are only used for native kinds.
        # Other kinds can sort themselves out.
        self.width = typeinfo['width']
        self.bigEndian = bigEndian

class CodeModel():
    def __init__(self, name, codename, version, patch, comment):
        self.name = name
        self.codename = codename
        self.version = version
        self.patch = patch
        self.comment = comment
        self.types = []
        self.enums = []
        self.structs = []

class Document():
    def __init__(self, codemodel):
        self.codemodel = codemodel

def parse(model, extraTypesDicts={}) -> Document:
    dictionary = model.dictionary
    doc = Document(CodeModel(dictionary.name, dictionary.codename, dictionary.version,
                             dictionary.patch, dictionary.comment))

    doc.codemodel.types = processTypes(model.dictionary.types)
    doc.codemodel.enums = processEnums(model.dictionary.enums)
    doc.codemodel.structs = processStructs(model.dictionary.structs, getTypesDict(doc), extraTypesDicts, doc.codemodel.name)
    return doc

def getStructTypeInfo(struct_def: Struct, codemodel_name: str):
    struct_name = struct_def.codename
    return { "type": f"HamJet::Types::{codemodel_name}::{struct_name}",
             "codename" : struct_name,
             # PENDING - Width is nonsensical for structs - it is always the sum of the members and never requires definition in xml
             # To be removed
             "width": struct_def.width,
             "csType": f"HamJet.Types.{codemodel_name}.{struct_name}",
             "pyType": f"{codemodel_name}.{struct_name}",
             "pyDefault": f"{codemodel_name}.{struct_name}",
             "kind": "struct",
             "signed": False }

def getTypesDict(doc : Document) -> "dict[str,dict]":
    """ Get a dictionary of summary type info from the code-model of the passed Document.
        Returns a dictionary keyed on type name, with a value being a dictionary containing keys
        "codename", "width", "type" "csType", "datatype", "kind", "pyType", "pyDefault", "signed"
    """
    types = {}
    codemodel_name = doc.codemodel.codename
    # Add structs
    for s in doc.codemodel.structs:
        types[s.name] = getStructTypeInfo(s, codemodel_name)
    # Add numeric types
    for t in doc.codemodel.types:
        type_name = t.codename
        types[t.name] = { "type": f"HamJet::Types::{codemodel_name}::{type_name}",
                          "codename" : type_name,
                          "width": t.width,
                          "datatype": t.datatype,
                          "csType": f"HamJet.Types.{codemodel_name}.{type_name}",
                          "pyType": f"{codemodel_name}.{type_name}",
                          "pyDefault": f"{codemodel_name}.{type_name}(0)",
                          "kind": "typedef",
                          "signed": t.isSigned,
                          "valuetype": t.csType }
    # Add enums
    for e in doc.codemodel.enums:
        # Note the default value of an enum is its first entry
        enum_name = e.codename
        types[e.name] = { "type": f"HamJet::Types::{codemodel_name}::{enum_name}",
                          "codename" : enum_name,
                          "width": e.width,
                          "datatype": e.datatype,
                          "csType": f"HamJet.Types.{codemodel_name}.{enum_name}",
                          "pyType": f"{codemodel_name}.{enum_name}",
                          "pyDefault": f"{codemodel_name}.{enum_name}({e.entries[0].value})",
                          "kind": "enum",
                          "signed": e.isSigned }
    return types

def processStructs(structs: list, types: dict, extraTypesDicts: dict, codemodel_name: str):
    newStructs = []
    for s in structs:
        newStruct = Struct(s.name, s.comment, s.codename, s.reflection, s.aggregate)

        for field in s.fields:
            if field.type in StandardTypes.Types.keys():
                typeinfo = StandardTypes.Types[field.type]

            elif ( myType := types.get(field.type) ) or \
                 ( myType := try_get_type(field.type, extraTypesDicts) ):
                # Use the fully qualified type name as this avoids errors in gcc if the field
                # name is the same as the type name
                typeinfo = myType

            # Allow usage of structs already defined. This means you must define a struct that
            # you want to use in another struct before the struct you use it in.
            elif structField := next(filter(lambda s: s.name == field.type, newStructs), None):
                typeinfo = getStructTypeInfo(structField, codemodel_name)
            else:
                raise RuntimeError("Can't determine C# type for " + field.type)

            newField = Field(field.name, field.codename, field.bigEndian, typeinfo)
            newStruct.fields.append(newField)

        for entry in s.entrys:
            newStruct.entrys.append(StructEntry(entry.name, entry.value))

        newStructs.append(newStruct)
    return newStructs

def processTypes(types):
    newTypes = []
    for type in types:
        units = type.units
        unitsASCII = type.unitsASCII
        if type.prefixSpaceToUnits and units != "":
            units = " " + units
            unitsASCII = " " + unitsASCII
        comment = '\n'.join([ line.lstrip().rstrip() for line in type.comment.splitlines() ])
        default = type.default if type.default != "" else None
        newType = Type(type.name, type.codename, type.datatype, type.value, units, unitsASCII,
                       type.encoding, comment, type.width, type.offset, type.safe, default,
                       type.bigEndian)
        previousValue = None
        for entry in type.entrys:
            value = entry.value if entry.value is not None else (0 if previousValue is None else previousValue + 1)
            newEntry = Entry(entry.name, entry.codename, value, makeEntryComment(entry),
                             "", entry.valid, entry.inrange, "")
            newType.entries.append(newEntry)
            previousValue = value

        # calculate extra fields
        if type.range != "":
            minimum, maximum = type.range.split(" to ")
            newType.minimum = int(minimum)
            newType.maximum = int(maximum)
            newType.span = int(newType.maximum - newType.minimum)
        else:
            newType.minimum = None
            newType.maximum = None
            newType.span = 0

        if type.nominalRange != "":
            nominalMinimum, nominalMaximum = type.nominalRange.split(" to ")
            newType.nominalMinimum = int(nominalMinimum)
            newType.nominalMaximum = int(nominalMaximum)
        else:
            newType.nominalMinimum = newType.minimum
            newType.nominalMaximum = newType.maximum

        newType.multiplier, newType.divisor, newType.scale = calculateScaling(type.resolution)

        newType.isSigned, newType.csType = calculateDataType(type.datatype, type.width)

        newTypes.append(newType)
    return newTypes

def processEnums(enums):
    newEnums = []
    for enum in enums:
        comment = '\n'.join([ line.lstrip().rstrip() for line in enum.comment.splitlines() ])
        isSigned, csType = calculateDataType(enum.datatype, enum.width)
        default = enum.default if enum.default != "" else None
        newEnum = Enum(enum.name, enum.codename, enum.datatype, enum.width, enum.bigEndian,
                       comment, isSigned, csType, default)
        previousValue = None
        for entry in enum.entrys:
            value = entry.value if entry.value is not None else (0 if previousValue is None else previousValue + 1)
            newEntry = Entry(entry.name, entry.codename, value, makeEntryComment(entry),
                             entry.description, entry.valid, entry.inrange, entry.abbreviation)
            if entry.abbreviation != "":
                newEnum.hasAbbreviations = True
            newEnum.entries.append(newEntry)
            previousValue = value

        if len(newEnum.entries)==0:
            newEnum.pyDefault = "0"
        else:
            newEnum.pyDefault = ""

        newEnums.append(newEnum)
    return newEnums

def makeEntryComment(entry):
    comment = ""
    if entry.comment is not None:
        comment = str(entry.comment)
    if entry.value is not None:
        if comment != "":
            comment = ": " + comment
        comment = hex(entry.value) + comment
    return comment

def calculateScaling(resolution):
    """Calculate scaling factors for numeric type resolution.

    Returns a tuple (multiplier, divisor, scale) used for fixed-point arithmetic.
    Resolution values are fully simplified using rational arithmetic.

    Args:
        resolution: A string representation of resolution, either:
                   - A decimal string (e.g., "0.1", "0.5", "2.5")
                   - A fraction string (e.g., "1/2", "1/3", "3/4")
                   - None or "" (defaults to "1")

    Returns:
        tuple: (multiplier, divisor, scale) where:
            - multiplier: Factor to multiply values by
            - divisor: Factor to divide values by
            - scale: Inverse of resolution (if integer)

    Examples:
        >>> # Decimal resolution tests (original behavior - no regressions)
        >>> calculateScaling("0.1")
        (10, 1, 10)
        >>> calculateScaling("0.5")
        (2, 1, 2)
        >>> calculateScaling("1")
        (1, 1, 1)
        >>> calculateScaling("1.0")
        (1, 1, 1)
        >>> calculateScaling("0.25")
        (4, 1, 4)
        >>> calculateScaling("0.01")
        (100, 1, 100)
        >>> calculateScaling("2.5")
        (2, 5, 1)

        >>> # Fraction string tests
        >>> calculateScaling("1/2")
        (2, 1, 2)
        >>> calculateScaling("1/3")
        (3, 1, 3)
        >>> calculateScaling("1/4")
        (4, 1, 4)
        >>> calculateScaling("2/3")
        (3, 2, 1)
        >>> calculateScaling("3/4")
        (4, 3, 1)
        >>> calculateScaling("1/10")
        (10, 1, 10)
        >>> calculateScaling("5/2")
        (2, 5, 1)

        >>> # Edge cases
        >>> calculateScaling(None)
        (1, 1, 1)
        >>> calculateScaling("")
        (1, 1, 1)

        >>> # Fraction with simplification
        >>> calculateScaling("2/4")
        (2, 1, 2)
        >>> calculateScaling("6/9")
        (3, 2, 1)

        >>> # Invalid input raises exception (code generation should fail)
        >>> calculateScaling("0")
        Traceback (most recent call last):
            ...
        ValueError: Resolution cannot be zero: 0
        >>> calculateScaling("0/1")
        Traceback (most recent call last):
            ...
        ValueError: Resolution cannot be zero: 0/1
        >>> calculateScaling("1/2/3")
        Traceback (most recent call last):
            ...
        ValueError: Invalid literal for Fraction: '1/2/3'
        >>> calculateScaling(0.1)
        Traceback (most recent call last):
            ...
        TypeError: Resolution must be a string, got float: 0.1
    """
    if not resolution:
        return 1, 1, 1

    # Ensure resolution is a string: any callers still using float can end up causing
    # strange outcomes due to floating-point precision issues.
    if not isinstance(resolution, str):
        raise TypeError(f"Resolution must be a string, got {type(resolution).__name__}: {resolution}")

    frac = Fraction(resolution)
    if frac == 0:
        raise ValueError(f"Resolution cannot be zero: {resolution}")

    multiplier = frac.denominator
    divisor = frac.numerator
    scale = int(1 / frac) if (1 / frac).denominator == 1 else 1

    return multiplier, divisor, scale

def calculateDataType(datatype, width):
    if datatype in StandardTypes.Types.keys():
        csDatatype = StandardTypes.Types[datatype]['csType']
        isSigned = StandardTypes.Types[datatype]['signed']
    else:
        isSigned = 1
        csDatatype = "Int"
        if datatype.startswith("u"):
            isSigned = 0
            csDatatype = "U" + csDatatype
        csWidth = int(math.ceil(float(width)/8) * 8)
        csDatatype += str(csWidth)

    return isSigned, csDatatype
