""" A helper to go and set the Version.xml files in a directory to the version given.
    Could be rewritten to use a real XML parser, but for now implements one that's just good enough to do the trick.
    Only supports Version.xml files of the following format:
    
    <?xml version="1.0" encoding="utf-8"?>
    <version xmlns:xsi="http://www.w3.org/2001/XMLSchema-instance" xmlns:xsd="http://www.w3.org/2001/XMLSchema">
    <description>Version information for AVX3Types Library</description>
    <group>
        <major>1</major>
        <minor>4</minor>
        <patch>0</patch>
    </group>
    <component stage="Beta" />

    Note that the major, minor, and patch are of format <token>value</token>, and the stage is of format <token attr="value" />.
    If this format changes, this class needs to be updated.

    As this goes off and rewrites files on its own, best practice would be to manually check the files before committing.
</version>
"""

import os
from HamJet.Utils.HJVersion import Version, PackageVersion

def set(directory, version):
    """ Go and set the Version.xml files in a directory to the version given.
        The directory given must be a "Content" directory to avoid accidentally incrementing Versions of external Components.
        Version must be of type HJVersion.Version OR HJVersion.PackageVersion.
    """
    assert(type(version) == Version or type(version) == PackageVersion)
    root, final = os.path.split(directory)
    assert(final == "Content")
    for dirName, subdirList, fileList in os.walk(directory):
        relevantFiles = [f for f in fileList if ".xml" in f and "Version" in f]
        for filename in relevantFiles:
            # Replace whatever exists. If an element or an attribute doesn't exist in this file, it will exist in another.
            with open(os.path.join(dirName, filename), 'r+') as f:
                data = f.read()
                if type(version) == Version:
                    data = _findAndReplaceElement(data, ["group", "major"], version.Major)
                    data = _findAndReplaceElement(data, ["group", "minor"], version.Minor)
                    data = _findAndReplaceElement(data, ["group", "patch"], version.Patch)
                else:
                    data = _findAndReplaceElement(data, ["package", "set"], version.Set)
                    data = _findAndReplaceElement(data, ["package", "patch"], version.Patch)
                data = _findAndReplaceAttribute(data, ["component",], "stage", version.Stage.name)
                f.seek(0)
                f.write(data)
                f.truncate()

def _getElement(data, token, start=0, end=None):
    """ Get the start and end index of an element. Only supports elements with <token>...</token> structure.
        The start index is the index of the first character after the opening <token>, and the end index is the index
        of the last character before the closing </token>.
    """
    startIndex = None
    endIndex = None
    tokenStart = "<" + token + ">"
    tokenEnd = "</" + token + ">"
    if tokenStart in data and tokenEnd in data:
        startIndex = start + data[start:end].find(tokenStart) + len(tokenStart)
        if startIndex == -1:
            startIndex = None
            endIndex = None
        else:
            endIndex = startIndex + data[startIndex:].find(tokenEnd)
    return startIndex, endIndex

def _getAttribute(data, token, attr, start=0, end=None):
    """ Get the start and end index of an element. Start and end can be given to specify a subset of data to search.
        Only supports elements with <token ... attr="..." ... /> structure. This is fine for bumping Version.xml files.
        The start index is the first character after the opening double quote, and the end index is the index of the last character
        before the closing double quote.
    """
    startIndex = None
    endIndex = None
    tokenStart = "<" + token
    tokenEnd = "/>"
    attrStart = attr + "=\""
    attrEnd = "\""
    # Find the token
    if tokenStart in data and tokenEnd in data:
        startIndex = start + data[start:end].find(tokenStart) + len(tokenStart)
        if startIndex == -1:
            startIndex = None
            endIndex = None
        else:
            endIndex = startIndex + data[startIndex:].find(tokenEnd)
    # Now narrow it down to just the attribute
    if startIndex is not None and endIndex is not None:
        startIndex = startIndex + data[startIndex:endIndex].find(attr) + len(attrStart)
        if startIndex == -1:
            startIndex = None
            endIndex = None
        else:
            endIndex = startIndex + data[startIndex:endIndex].find(attrEnd)
    return startIndex, endIndex

def _findAndReplaceElement(data, elementList, replace):
    start = None
    end = None
    first = True
    for element in elementList:
        if first or start is not None and end is not None:
            first = False
            start, end = _getElement(data, element)
   
    if start is not None and end is not None:
        return data[:start] + str(replace) + data[end:]
    else:
        return data
     
def _findAndReplaceAttribute(data, elementList, attribute, replace):
    """ Find and replace the value of an attribute. 
        Searches down the elementList, and replaces the value of attribute with replace.
        elementList does not need to start at the root.
        Only supports searching through elements of the same format as _getElement, unless
        the elementList is only of length 1, in which case it must be of the format as supported by
        _getAttribute.
        """
    start = 0
    end = None
    first = True
    for element in elementList[:-1]:
        if first or start is not None and end is not None:
            first = False
            start, end = _getElement(data, element)
   
    if first or start is not None and end is not None:
        start, end = _getAttribute(data, elementList[-1], attribute, start, end)
        if start is not None and start is not None:
            return data[:start] + str(replace) + data[end:]
    return data
                