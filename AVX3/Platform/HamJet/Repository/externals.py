""" A collection of external string processing functions.
    The nomenclature used is:
    svn:externals file contains a list of externals, an external is a single line
    The format of the external is: [-r operative] path[@peg] local
    The substring  [-r operative] path[@peg] is called the Source
    The substring path[@peg] is called the URL
    The URL may be relative to the current repo, in which case it will
    start with '^'. It may also be absolute.
    The absolute URL is the repo URL + the external URL, if the external URL is relative.
    If the external URL is absolute, the absolute URL is just the external URL.
    The 'details' of an external is everything except the path.

    A repeg instruction is a set of two externals, in the format before:after.
"""

def _findSourceTokenIndex(tokens):
    #if there's no -r the first token will be the source token
    sourceTokenIndex = 0
    # -r must be the first token, if any.
    # checking for in rather than == means that \-r will be picked up
    # as well as -rNNN
    if "-r" in tokens[0]:
        if tokens[0][-1] !="r":
            # the first token includes the revision!
            sourceTokenIndex = 0
        else:
            # the next token after the -r will be the operative revision
            sourceTokenIndex = 1

        # the token after that will be the source
        sourceTokenIndex += 1
    return sourceTokenIndex

class External():
    """
        >>> External.fromRepegInstruction("^/Tools/Hammer/trunk@45:^/Tools/Hammer/trunk@50")
        (^/Tools/Hammer/trunk@45, ^/Tools/Hammer/trunk@50)

        >>> External.fromRepegInstruction("^/Tools/Hammer/trunk:^/Tools/Hammer/branches/1.0")
        (^/Tools/Hammer/trunk, ^/Tools/Hammer/branches/1.0)

        >>> External.fromRepegInstruction("-r 440 ^/Tools/Hammer/trunk:^/Tools/Hammer/trunk@440")
        (-r 440 ^/Tools/Hammer/trunk, ^/Tools/Hammer/trunk@440)

        >>> ext = External("-r 440 ^/Tools/Hammer/trunk@440 Hammer")
        >>> ext.revision()
        '440'
        >>> ext.source()
        '-r 440 ^/Tools/Hammer/trunk@440'
        >>> ext.url()
        '^/Tools/Hammer/trunk@440'
        >>> ext.path()
        '^/Tools/Hammer/trunk'
        >>> ext.peg()
        '440'
        >>> ext.local()
        'Hammer'
        >>> ext.absolute("http://example/svn/test").path()
        'http://example/svn/test/Tools/Hammer/trunk'
        >>> ext.absolute("http://example/svn/test").source()
        '-r 440 http://example/svn/test/Tools/Hammer/trunk@440'

        >>> ext = External("^/Tools/Hammer/trunk@440 Hammer")
        >>> ext.revision()
        '440'
        >>> ext.source()
        '^/Tools/Hammer/trunk@440'
        >>> ext.url()
        '^/Tools/Hammer/trunk@440'
        >>> ext.path()
        '^/Tools/Hammer/trunk'
        >>> ext.peg()
        '440'
        >>> ext.local()
        'Hammer'

    """
    def __init__(self, external ):
        self._raw = external

    def __repr__(self):
        return self._raw

    def __eq__(self, other):
        return self._raw == other._raw

    def matches(self, other):
        """ Note that other may include wildcards.
        """
        if other.revision() != "*" and self.revision() != other.revision():
            return False
        elif other.path() != "*" and self.path() != other.path():
            return False
        elif other.peg() != "*" and self.peg() != other.peg():
            return False
        elif other.local() not in ["*", ""] and self.local() != other.local():
            return False
        else:
            # Self matches other
            return True

    @classmethod
    def fromRepegInstruction(cls, pair):
        # Note we have to be cautious here to handle absolute URLs from our
        # repo and from other repos. If the pair cannot be parsed it will return None, None
        # There are 4 valid cases:
        # "^ext:^/ext@n" - 2 tokens
        # "http://ext:^/ext@n" - 3 tokens
        # "^/ext:http://ext@n" - 3 tokens
        # "http://ext:http://ext@n" - 4 tokens

        before = None
        after = None
        tokens = pair.split(":")
        if len(tokens) < 2:
            # Couldn't parse
            pass
        elif len(tokens) == 2:
            before = tokens[0]
            after = tokens[1]
        elif len(tokens) == 3:
            # The protocol is either tokens[0] or tokens[1]
            # Therefore tokens [1] or tokens[2] will start with "//"
            if tokens[1].startswith("//"):
                before = ":".join(tokens[0:2])
                after = tokens[2]
            elif tokens[2].startswith("//"):
                before = tokens[0]
                after = ":".join(tokens[1:])
            else:
                # Couldn't parse
                pass
        elif len(tokens) == 4:
            before = ":".join(tokens[0:2])
            after = ":".join(tokens[2:])
        else:
            # Couldn't parse
            pass
        if (before is None or after is None):
            return None, None
        else:
            return cls(before.strip()), cls(after.strip())

    def absolute(self, repoURL):
        """ Get a new External initialised with the relative URL converted to an
            absolute one. If the external is already absolute, it will only
            normalise the slashes to match repoURL.
        """
        if '^' in self._raw:
            raw = self._raw.replace('^', repoURL)
        else:
            raw = self._raw
        # Normalise the slashes to match whatever the repoURL is using
        if "/" in repoURL:
            raw = raw.replace("\\", "/")
        elif "\\" in repoURL:
            raw = raw.replace("/", "\\")
        else:
            # Repo URL doesn't have any slashes?
            pass
        return External(raw)

    def switch(self, newBranch):
        """ Get a new External initialised with the branch/devbranch/trunk changed to match
            the new one given
        """
        raw = self._raw
        tokens = raw.split(' ')
        sourceTokenIndex = _findSourceTokenIndex( tokens )
        sourceTokens = tokens[sourceTokenIndex].split('/')
        if "trunk" in sourceTokens:
            tokens[sourceTokenIndex] = '/'.join([newBranch if token == "trunk" else token for token in sourceTokens])
        elif "devbranches" in sourceTokens:
            devbranchIndex = sourceTokens.index("devbranches")
            if len(sourceTokens) <= devbranchIndex + 1:
                print(f"Cannot switch {self} to {newBranch}")
                return None
            tokens[sourceTokenIndex] = '/'.join(sourceTokens[:devbranchIndex] + newBranch.split('/') + sourceTokens[devbranchIndex + 2:])
        else:
            print(f"Cannot switch {self} to {newBranch}")
            return None
        return External(' '.join(tokens))

    def repeg(self, newPeg):
        """ Get a new External initialised with the peg changed to match the new one given
        """
        raw = self._raw
        tokens = raw.split(' ')
        sourceTokenIndex = _findSourceTokenIndex( tokens )

        if '@' in tokens[sourceTokenIndex]:
            tokens[sourceTokenIndex] = tokens[sourceTokenIndex].split("@")[0]
        tokens[sourceTokenIndex] += "@" + str(newPeg)
        return External(' '.join(tokens))

    def revision(self):
        """ Get the operative revision of this external. This is the one specified
            with a -r
            NOTE: "when no operative revision is provided, it defaults to being
            the same revision as the peg revision"
            http://svnbook.red-bean.com/en/1.6/svn.advanced.pegrevs.html
        """
        tokens = self._raw.split(' ')
        revision = self.peg()
        if "-r" in tokens[0]:
            if tokens[0][-1] !="r":
                # the first token includes the revision!
                # take the substring after the -r (the last if there are multiple for some reason)
                revision = tokens[0].split("-r")[1]
            else:
                # the next token after the -r will be the operative revision
                revision = tokens[1]

        return revision

    def hasRevision(self):
        """ Get whether this external has an explicit operative revision.
            This is the one specified with a -r
            NOTE: "when no operative revision is provided, it defaults to being
            the same revision as the peg revision"
            http://svnbook.red-bean.com/en/1.6/svn.advanced.pegrevs.html
        """
        tokens = self._raw.split(' ')
        # -r must be the first token, if any.
        # checking for in rather than == means that \-r will be picked up
        # as well as -rNNN
        return "-r" in tokens[0]

    def source(self):
        """ Get the source of this external. This is everything except for the
            local path specifier. It includes the revision, the path and the peg.
        """
        tokens = self._raw.split(' ')
        #if there's no -r the first non-source token will be the second token
        endTokenIndex = 1
        # -r must be the first token, if any.
        # checking for in rather than == means that \-r will be picked up
        # as well as -rNNN
        if "-r" in tokens[0]:
            if tokens[0][-1] !="r":
                # the first token includes the revision!
                endTokenIndex = 0
            else:
                # the next token after the -r will be the operative revision
                endTokenIndex = 1

            # the token after that will be the source
            # the token after that will be the first non-source token
            endTokenIndex += 2
        return ' '.join(tokens[:endTokenIndex])

    def url(self):
        """ Get the url of this external. This is the path and the peg (if present).
        """
        tokens = self._raw.split(' ')
        # if there's no -r the url will be the first token
        sourceTokenIndex = 0
        # -r must be the first token, if any.
        # checking for in rather than == means that \-r will be picked up
        # as well as -rNNN
        if "-r" in tokens[0]:
            if tokens[0][-1] !="r":
                # the first token includes the revision!
                sourceTokenIndex = 0
            else:
                # the next token after the -r will be the operative revision
                sourceTokenIndex = 1
            # the token after that will be the url
            sourceTokenIndex += 1
        return tokens[sourceTokenIndex]

    def path(self):
        """ Get the path of this external. This is the location of this external
            in the repository. Depending on how this external was initialised,
            this may either be relative or absolute.
        """
        url = self.url()
        if "@" in url:
            return url.split("@")[0]
        else:
            return url

    def peg(self):
        """ Get the peg of this external. If not specified, it will be HEAD.
            NOTE: "For your convenience, the default peg revision is BASE for
            working copy items and HEAD for repository URLs."
            http://svnbook.red-bean.com/en/1.6/svn.advanced.pegrevs.html
        """
        url = self.url()
        if "@" in url:
            return url.split("@")[1]
        else:
            return "HEAD"

    def hasPeg(self):
        """ Get whether this external has an explicitly specified peg.
        """
        url = self.url()
        return "@" in url

    def local(self):
        """ Get the local path specifier of this external. This is the path
            relative to the folder with the svn:externals property, where the item
            at the source of the external will be checked out.
        """
        tokens = self._raw.split(' ')
        #if there's no -r the local path will be the second token
        localTokenIndex = 1
        # -r must be the first token, if any.
        # checking for in rather than == means that \-r will be picked up
        # as well as -rNNN
        if "-r" in tokens[0]:
            if tokens[0][-1] !="r":
                # the first token includes the revision!
                localTokenIndex = 0
            else:
                # the next token after the -r will be the operative revision
                localTokenIndex = 1
            # the token after that will be the source
            # the token after that will be the local path
            localTokenIndex += 2
        # the path may be multiple tokens (spaces are allowed in the path)
        return ' '.join(tokens[localTokenIndex:])

    def details(self):
        """ Get the details of this external. This is everything except the path,
            whether explicitly specified or not.
            If a detail is implicit, it will be enclosed in brackets.
            Extra spaces are added so details will always line up, implicit or
            explicit.
        """
        if self.hasRevision():
            details = " -r " + self.revision() + " "
        else:
            details = "(-r " + self.revision() + ")"
        if self.hasPeg():
            details += "  @" + self.peg() + " "
        else:
            details += " (@" + self.peg() + ")"

        details += " " + self.local()
        return details

if __name__ == "__main__":
    # run doctests
    import doctest
    doctest.testmod()
