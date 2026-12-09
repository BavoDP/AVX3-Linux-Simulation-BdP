""" An interface to SVN.
"""

import subprocess
import tempfile
import os
import sys
from enum import Enum

class BranchType(str, Enum):
    BRANCH = "branches",
    DEVBRANCH = "devbranches",
    TRUNK = "trunk"

    def __str__(self):
        return str.__str__(self)

READ_NEWLINE = "\r\n"
WRITE_NEWLINE= "\n"

def branchRootURL(url, branchType):
    tokens = url.split("/")
    rootURLEndIndex = tokens.index(branchType)
    if branchType == BranchType.TRUNK:
        return "/".join(tokens[:rootURLEndIndex + 1])
    else:
        return "/".join(tokens[:rootURLEndIndex + 2])

def branchTypeFromURL(url):
    """ Return the first branch type marker found in a component group URL.
    """
    tokens = url.split("/")
    branchTypes = [BranchType.TRUNK, BranchType.BRANCH, BranchType.DEVBRANCH]
    matches = [(tokens.index(branchType), branchType) for branchType in branchTypes if branchType in tokens]
    if len(matches) == 0:
        return None
    return min(matches)[1]

def _isBranchRootURL(url):
    tokens = url.rstrip("/").split("/")
    if tokens[-1] == BranchType.TRUNK:
        return True
    return len(tokens) >= 2 and tokens[-2] in [BranchType.BRANCH, BranchType.DEVBRANCH]

def urlIsLocal(url):
    if "://" in url:
        return False
    else:
        return True

def runSVNCommand(command, args=None, exe="svn", silent=True, failSilent=False):
    """ Run an arbitrary SVN command with an arbitrary number of arguments.
        The executable to use may be specified, for example to use svnmucc.
        Returns the return code and the output from the run, if successful.
        On failure it will print the output if failSilent is False, and output will be empty.
    """
    commandLine = [exe, command]
    retcode = 0
    if args is not None:
        commandLine += args
    output = ""
    try:
        if not silent:
            print(exe + " " + command + ": " + str(args))
        output = subprocess.check_output(commandLine, stderr=subprocess.STDOUT)
    except subprocess.CalledProcessError as exc:
        if not failSilent:
            print("Status : FAIL", exc.returncode, exc.output.decode("UTF-8"))
        retcode = exc.returncode
    return retcode, output

def getSVNExternals(url):
    """ Get the externals from a url. Returns a list, split by the delimiter
        given by READ_NEWLINE.
    """
    retcode, output = runSVNCommand("propget", ["svn:externals", url] )
    if retcode != 0:
        print("Couldn't get externals from \"" + url + "\"" )
        sys.exit(retcode)
    else:
        externalList = output.decode("UTF-8").split(READ_NEWLINE)
    return [ext for ext in externalList if ext != '']

def setSVNExternals(url, externalList, message):
    """ Set the externals for a url. Takes a list of externals, and will join
        them with the delimiter specified by WRITE_NEWLINE
    """
    externalString = WRITE_NEWLINE.join(externalList)
    filename = ("tempexternals.txt")
    temp = tempfile.NamedTemporaryFile(mode='w', delete=False)
    temp.write(externalString)
    temp.close()
    if urlIsLocal(url):
        retcode, output = runSVNCommand("propset", ["svn:externals", "-F", temp.name, url], "svn")
    else:
        retcode, output = runSVNCommand("propsetf", ["-m", message, "svn:externals", temp.name, url], "svnmucc")

    os.remove(temp.name)
    if retcode != 0:
        print("Couldn't set externals for \"" + url + "\"" )
        sys.exit(retcode)
    else:
        return output

def getAllSVNExternals(url):
    """ Get the externals from a URL recursively. Returns a dictionary with the key being the URL of the user
        of the externals, and the value being the list of externals, split by the delimiter given by READ_NEWLINE.
    """
    externalDict = {}
    retcode, output = runSVNCommand("propget", ["--recursive", "svn:externals", url] )
    if retcode != 0:
        print("Couldn't get externals from \"" + url + "\"" )
        sys.exit(retcode)
    else:
        externalList = output.decode("UTF-8").split(READ_NEWLINE)
        externalList = [ext for ext in externalList if ext != ""]
        user = None
        for external in externalList:
            if " - " in external:
                # This is a new user
                user, leftover = external.split(" - ")
                externalDict.update({user: [leftover]})
            else:
                externalDict[user].append(external)
    return externalDict

def getChangedExternalsFromRevision(url, revision):
    """ Get the externals from a url recursively. Returns the same dictionary as
        getAllSVNExternals, however only from users that changed in this
        revision.
    """
    externalDict = {}
    retcode, output = runSVNCommand("diff", ["-c", revision, "--properties-only", url] )
    if retcode != 0:
        print("Couldn't get changes from \"" + url + "\" revision " + str(revision) )
        sys.exit(retcode)
    else:
        # Another approach here would be to return a representation of the diff
        # and apply it to the database. It's simpler to just check whether any
        # externals changed, and do extra queries to get the current state of externals
        # parse output
        user = ""
        # Split by both Windows and Linux style newlines as sometimes (with multiple directories) it switches partway through...
        for line in output.decode("UTF-8").replace("\r\n", "\n").split("\n"):
            if line.startswith("Index: "):
                user = url + "/" + line.replace("Index: ", "")
            elif "Modified: svn:externals" in line or \
                 "Added: svn:externals" in line:
                # This user has had a change in externals!
                if user != "":
                    thisUserDict = getAllSVNExternals(user + "@" + revision)
                    externalDict.update(thisUserDict)
            elif "Deleted: svn:externals" in line:
                # This user just lost all its externals!
                externalDict.update({user:[]})
            else:
                # we don't care about this line, just keep looping
                pass
    return externalDict


def checkExists(url, revision=None):
    """ Check whether the external located at url exists.
        The url may include a revision peg e.g.:
        "http://example/svn/test/Tools/Planer/branches/1.1@42"
        To check an operative revision (i.e. using -r), it must be specified manually.
    """
    executable = "svn"
    if urlIsLocal(url):
        executable = "svnlook"
    if revision is None:
        retcode, output = runSVNCommand("info", [url], exe=executable, failSilent=True)
    else:
        retcode, output = runSVNCommand("info", ["-r", revision, url], exe=executable, failSilent=True)
    if retcode != 0:
        return False
    else:
        return True

def getList(url, revision=None):
    """ Get a list of all the directories and files in the repo at url.
        The url may include a revision peg e.g.:
        "http://example/svn/test/Tools/Planer/branches/1.1@42"
        To check an operative revision (i.e. using -r), it must be specified manually.
    """
    executable = "svn"
    if urlIsLocal(url):
        executable = "svnlook"
    if revision is None:
        retcode, output = runSVNCommand("list", ["-R", url], exe=executable, failSilent=True)
    else:
        retcode, output = runSVNCommand("list", ["-R", "-r", revision, url], exe=executable, failSilent=True)
    if retcode != 0:
        return None
    return output.decode("UTF-8").split(READ_NEWLINE)

def getLastChangedRevision(url, revision="HEAD"):
    """ Get the revision number of the latest revision.
    """
    executable = "svn"
    if urlIsLocal(url):
        executable = "svnlook"
    if revision != 'HEAD':
        # Yes - the other method is prettier and works for both HEAD AND specific Revisions, BUT NOT if
        # the specific target has already been deleted.
        # So THIS way is more reliable for specific Revisions...
        retcode, output = runSVNCommand("info", [url + '@' + revision,], exe=executable)
    else:
        retcode, output = runSVNCommand("info", ["-r", revision, url], exe=executable)
    if retcode != 0:
        # That's a NOPE!
        return 0
    # Split by both Windows and Linux style newlines as sometimes (with multiple directories) it switches partway through...
    for line in output.decode("UTF-8").replace("\r\n", "\n").split("\n"):
        if line.startswith("Last Changed Rev: "):
            return int(line.replace("Last Changed Rev: ", ""))
    return 0

def branch(url, branchName, localPath, branchType=BranchType.BRANCH, revision="HEAD", sourceURL=None):
    """ Create a branch under the given URL from sourceURL, or trunk by default.
        sourceURL must be a trunk, branch, or devbranch root URL.
    """
    if urlIsLocal(url):
        print("Can only branch from remote URL")
        return False
    if sourceURL is None:
        sourceURL = url + f"/{branchType.TRUNK}/"
    else:
        sourceURL = sourceURL.rstrip("/") + "/"
    if not _isBranchRootURL(sourceURL):
        print("Can only branch from a trunk, branch, or devbranch root URL")
        return False
    retcode, output = runSVNCommand("checkout", ["--depth", "empty", url + f"/{branchType}/", localPath])
    if retcode != 0:
        return False
    else:
        retcode, output = runSVNCommand("copy", ["--ignore-externals", "-r", revision, sourceURL, localPath + "/" + branchName + "/"])
    if retcode != 0:
        return False
    else:
        return True

def move(url, src, dest, message):
    """ Move a branch within a repo
    """
    if urlIsLocal(url):
        print("Can only move in remote URL")
        return False
    srcURL = src.replace('^', url)
    destURL = dest.replace('^', url)
    # Use '--parents' so we automagically create and add nonexistent parent subdirectories
    retcode, output = runSVNCommand("move", ["--parents", "-m", message, srcURL, destURL])
    if retcode != 0:
        print("Couldn't move \"" + srcURL + "\"" )
        sys.exit(retcode)
    else:
        return output

def sparseCheckout(url, name, localPath):
    """ Checks out a single folder (and all subfolders) under the given URL in the given local path
    """
    if urlIsLocal(url):
        print("Can only check out from remote URL")
        return False
    retcode, output = runSVNCommand("checkout", ["--depth", "empty", url, localPath])
    if retcode != 0:
        return False
    else:
        retcode, output = runSVNCommand("update", ["--set-depth", "infinity", os.path.join(localPath, name)])
    if retcode != 0:
        return False
    else:
        return True

if __name__ == "__main__":
    # run doctests
    import doctest
    doctest.testmod()
