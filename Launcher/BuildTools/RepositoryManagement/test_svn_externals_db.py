#!/usr/bin/env python3
"""SVN Externals Unit test
"""
import unittest
from svn_externals_db import *
from io import StringIO

class Test_ParseExternals(unittest.TestCase):
    def test_Basic(self):

        s = """\
http://hamctl/svn/Software/TLDR/Pedestal/branches/1.2.3.4/BuildTools - ^/Drivers/HJ/trunk/Content/HJ@7125 HJ

http://hamctl/svn/Software/TLDR/Platform - -r 7125 ^/BamRTime/trunk/Content/BamRTime@7125 BamRTime
-r 7125 ^/Drivers/HJHAL/trunk/Content/HJHAL@7125 HJHAL
"""
        input = StringIO(s)
        output = StringIO()

        generateDatabase(input, output)

        expectedOutput = """\
^/Drivers/HJ/trunk/Content/HJ@7125:^/TLDR/Pedestal/branches/1.2.3.4/BuildTools
^/BamRTime/trunk/Content/BamRTime@7125:^/TLDR/Platform
^/Drivers/HJHAL/trunk/Content/HJHAL@7125:^/TLDR/Platform
"""
        actualOutput = output.getvalue()
        self.assertEqual(actualOutput, expectedOutput)

    def test_EmptyExternal(self):

        s = """\
http://hamctl/svn/Software/ProjectA/Externals - ^ExternalLocationA@1234 DirectoryA
http://hamctl/svn/Software/Project/Empty - """ + """
http://hamctl/svn/Software/ProjectB/Externals - ^ExternalLocationB@2345 DirectoryB
"""

        input = StringIO(s)
        output = StringIO()

        generateDatabase(input, output)

        expectedOutput = """\
^ExternalLocationA@1234:^/ProjectA/Externals
^ExternalLocationB@2345:^/ProjectB/Externals
"""
        actualOutput = output.getvalue()
        self.assertEqual(actualOutput, expectedOutput)

    def test_ExtraWhitespace(self):

        s = """\
http://hamctl/svn/Software/TLDR/Pedestal/branches/1.2.3.4/BuildTools - ^/Drivers/HJ/trunk/Content/HJ@7125       HJ

http://hamctl/svn/Software/TLDR/Platform - -r 7125 ^/BamRTime/trunk/Content/BamRTime@7125 BamRTime
-r 7125 ^/Drivers/HJHAL/trunk/Content/HJHAL@7125 HJHAL
"""
        input = StringIO(s)
        output = StringIO()

        generateDatabase(input, output)

        expectedOutput = """\
^/Drivers/HJ/trunk/Content/HJ@7125:^/TLDR/Pedestal/branches/1.2.3.4/BuildTools
^/BamRTime/trunk/Content/BamRTime@7125:^/TLDR/Platform
^/Drivers/HJHAL/trunk/Content/HJHAL@7125:^/TLDR/Platform
"""
        actualOutput = output.getvalue()
        self.assertEqual(actualOutput, expectedOutput)


    def test_SimplifyURLs(self):

        s = """\
http://hamctl/svn/Software/TLDR/Pedestal/branches/1.2.3.4/BuildTools - http://hamctl/svn/Software/Drivers/HJHAL/branches/1.0/Platform HJHAL
http://hamctl/svn/Software-Outputs/do_not_simplify Complicated
"""
        input = StringIO(s)
        output = StringIO()

        generateDatabase(input, output)

        expectedOutput = """\
^/Drivers/HJHAL/branches/1.0/Platform:^/TLDR/Pedestal/branches/1.2.3.4/BuildTools
http://hamctl/svn/Software-Outputs/do_not_simplify:^/TLDR/Pedestal/branches/1.2.3.4/BuildTools
"""
        actualOutput = output.getvalue()
        self.assertEqual(actualOutput, expectedOutput)


    def test_UpdateSqliteDb(self):

        s = """\
http://hamctl/svn/Software/ProjectA/Externals - ^ExternalLocationA@1234 DirectoryA
http://hamctl/svn/Software/ProjectB/Externals - ^ExternalLocationB@2345 DirectoryB
"""
        input = StringIO(s)
        output = StringIO()

        parser = ParseExternals()
        parser.ParseSvnPropgetExternals(input)

        parser.UpdateSqliteDb(":memory:")

        # extract the listings
        parser.lstMappings = None
        parser.LoadSqliteDb()

        ExternalRepoPath, RepoUrl = parser.lstMappings[0]
        self.assertEqual("^ExternalLocationA@1234", ExternalRepoPath)
        self.assertEqual("^/ProjectA/Externals", RepoUrl)

        ExternalRepoPath, RepoUrl = parser.lstMappings[1]
        self.assertEqual("^ExternalLocationB@2345", ExternalRepoPath)
        self.assertEqual("^/ProjectB/Externals", RepoUrl)



    def test_SvnPostCommitHook(self):

        # Capture of output for:
        # Remove:
        # For "ext-dir/nested-delete"
        #   Remove:
        #       ^/source/dir2 to-rm
        #
        # For "ext-dir/nested-new"
        #   Add:
        #       ^/source/dir1 ext-dir1
        #       ^/source/dir2 ext-dir2

        s = """\
Index: ext-dir/nested-delete
===================================================================
--- ext-dir/nested-delete       2017-07-04 23:27:50 UTC (rev 33)
+++ ext-dir/nested-delete       2017-07-04 23:29:22 UTC (txn 33-23)

Property changes on: ext-dir/nested-delete
___________________________________________________________________
Modified: svn:externals
## -1 +1 ##
-^/source/dir2 to-rm
+
Index: ext-dir/nested-new
===================================================================
--- ext-dir/nested-new  2017-07-04 23:27:50 UTC (rev 33)
+++ ext-dir/nested-new  2017-07-04 23:29:22 UTC (txn 33-23)

Property changes on: ext-dir/nested-new
___________________________________________________________________
Modified: svn:externals
## -1 +1,2 ##
-
+^/source/dir1 ext-dir1
+^/source/dir2 ext-dir2
"""
        output = StringIO()
        parser = ParseExternals()

        # override svnlook call
        def fauxSvnLook(svnLookPath, svnTxn, svnRepo):
            return s
        parser._svnLookExternals = fauxSvnLook

        # setup fake existing mappings
        parser.lstMappings = [
            # (ExternalRepoPath, Local Repo URL)
            ("^/source/dir1", "^/ext-dir/nested-delete"),   # do not delete
            ("^/source/dir2", "^/ext-dir/nested-delete"),   # delete
        ]

        parser.SvnPostCommitHook("faux", "33-23", "F:/blah/blah", "http://hamctl/svn/sandbox/test1")

        # verify mappings now contain the existing item and the new item
        # and not the deleted item
        ExternalRepoPath, RepoUrl = parser.lstMappings[0]
        self.assertEqual("^/source/dir1", ExternalRepoPath)
        self.assertEqual("^/ext-dir/nested-delete", RepoUrl)

        ExternalRepoPath, RepoUrl = parser.lstMappings[1]
        self.assertEqual("^/source/dir1", ExternalRepoPath)
        self.assertEqual("^/ext-dir/nested-new", RepoUrl)

        ExternalRepoPath, RepoUrl = parser.lstMappings[2]
        self.assertEqual("^/source/dir2", ExternalRepoPath)
        self.assertEqual("^/ext-dir/nested-new", RepoUrl)

if __name__ == '__main__':
    unittest.main()
