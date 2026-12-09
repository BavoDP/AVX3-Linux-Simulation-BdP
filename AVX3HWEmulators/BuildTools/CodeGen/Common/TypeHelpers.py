import StandardTypes

def get_type(fieldType: str, customTypes: dict):
    """ Given a field type string and a dictionary of custom types
        attempt to return a types dictionary entry corresponding to the type.
        Will raise RuntimeError if the type is not found.
    """
    type = try_get_type(fieldType, customTypes)
    if type is None:
        # cannot determine the type
        dictName, fieldType = _split_dictName(fieldType)
        raise RuntimeError( f"Cannot determine type info for '{dictName}{'::' if dictName != '' else ''}{fieldType}'. Check that the DataDictionary is being passed to the Model." )
    return type

def try_get_type(fieldType: str, customTypes: dict):
    """ Given a field type string and a dictionary of custom types
        attempt to return a types dictionary entry corresponding to the type.
        Will return None if not found

        :param str fieldType: The name of the field type, or for untyped fields, a string containing the bit-width.
        :param dict customTypes: A dictionary of custom types, as loaded from the DataDictionary.
    """
    dictName, fieldType = _split_dictName(fieldType)
    thistype = None
    if fieldType in StandardTypes.Types.keys():
        thistype = StandardTypes.Types[fieldType]
    elif dictName in customTypes.keys() and fieldType in customTypes[dictName].keys():
        thistype = customTypes[dictName][fieldType]
    elif fieldType.isdecimal():
        # For untyped fields, callers such as the ProtocolCodeModel pass the width as a string as the `fieldType`
        width = int(fieldType)
        signed = False
        # attempt to deduce a compatible datatype from the width:
        requiredWidth = 8
        while requiredWidth < width:
            requiredWidth *= 2
        typeSettings = [s for t, s in StandardTypes.Types.items() if s['width'] == requiredWidth and s['signed'] == signed]
        if len(typeSettings) > 0:
            thistype = typeSettings[0]
        else:
            print("Cannot deduce type info for untyped field", fieldType, " with requiredWidth =", requiredWidth)
        thistype['width'] = width
    else:
        # cannot determine the type
        pass

    return thistype

def try_get_enum(type_name: str, type_docs: dict, by_codename = False):
    """ Given a field type string and a dictionary of custom type documents,
        attempt to return a types code model Enum object corresponding to the type.
        Will return None if not found, or if fieldType isn't an enum.
    """
    dictName, type_name = _split_dictName(type_name)
    if dictName in type_docs.keys():
        for e in type_docs[dictName].codemodel.enums:
            if (by_codename and e.codename == type_name) or\
               (not by_codename and e.name == type_name):
                return e
    return None

def _split_dictName(type_name: str) -> (str, str):
    dict_name = ""
    if '::' in type_name:
        dict_name, type_name = type_name.rsplit('::', 1)
    return (dict_name, type_name)

