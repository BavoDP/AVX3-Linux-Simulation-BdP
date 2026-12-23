#!/usr/bin/env python3
"""argsFromFile Unit test
"""
import os
import sys
import tempfile
import unittest

# Add the Platform directory to the front of sys.path so that we can import the
# unit under test the same way the applications do, regardless of the current
# working directory.
sys.path.insert(0, os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..')))

from HamJet.Utils.argsFromFile import *


class Test_Split(unittest.TestCase):
    """ Splitting must strip quotation marks, which are delimiters rather than
        part of a value, while keeping a Windows backslash as a literal path
        separator.
    """

    def test_Unquoted(self):
        self.assertEqual(Split('-u F4 -G 12345678', isWindows=True),
                         ['-u', 'F4', '-G', '12345678'])
        self.assertEqual(Split('-u F4 -G 12345678', isWindows=False),
                         ['-u', 'F4', '-G', '12345678'])

    def test_QuotesAreRemoved(self):
        self.assertEqual(Split('-o "out.hex"', isWindows=True),
                         ['-o', 'out.hex'])
        self.assertEqual(Split("-o 'out.hex'", isWindows=True),
                         ['-o', 'out.hex'])

    def test_QuotedSpacesAreKeptInOneArgument(self):
        self.assertEqual(Split('-A "ESCU Control Node" -u F4', isWindows=True),
                         ['-A', 'ESCU Control Node', '-u', 'F4'])

    def test_WindowsPathIsNotEscapeProcessed(self):
        self.assertEqual(Split(r'-p D:\Build\Software.db', isWindows=True),
                         [r'-p', r'D:\Build\Software.db'])

    def test_WindowsQuotedPathWithSpaces(self):
        self.assertEqual(Split(r'-o "C:\My Builds\ESCU out.hex"', isWindows=True),
                         ['-o', r'C:\My Builds\ESCU out.hex'])

    def test_WindowsUNCPath(self):
        self.assertEqual(Split(r'-o "\\hamctl\Builds\out.hex"', isWindows=True),
                         ['-o', r'\\hamctl\Builds\out.hex'])

    def test_PosixKeepsEscapeProcessing(self):
        self.assertEqual(Split(r'-o /tmp/a\ b.hex', isWindows=False),
                         ['-o', '/tmp/a b.hex'])

    def test_HashIsNotAComment(self):
        self.assertEqual(Split('-R A#1', isWindows=True), ['-R', 'A#1'])


class Test_Process(unittest.TestCase):

    def setUp(self):
        self.tempDir = tempfile.TemporaryDirectory()
        self.addCleanup(self.tempDir.cleanup)

    def writeArgsFile(self, contents):
        fileName = os.path.join(self.tempDir.name, 'args.txt')
        with open(fileName, 'w') as argsFile:
            argsFile.write(contents)
        return fileName

    def test_NoToken(self):
        self.assertEqual(Process(['-u', 'F4'], '-f'), ['-u', 'F4'])

    def test_ArgumentsAreInsertedInPlace(self):
        fileName = self.writeArgsFile('-u F4 -G 12345678\n')
        self.assertEqual(Process(['-e', '-f', fileName, '-T', 'ESCU'], '-f'),
                         ['-e', '-u', 'F4', '-G', '12345678', '-T', 'ESCU'])

    def test_QuotedOutputFileKeepsUsableExtension(self):
        """ An argument file quoting -o must yield a real filename. Retaining
            the quotation marks gives an extension of '.hex"', which is both an
            unrecognised extension and an illegal Windows filename.
        """
        fileName = self.writeArgsFile('-o "ESCU-012345678-2-Build.hex" -u F4\n')
        argList = Process(['-f', fileName], '-f')
        self.assertEqual(argList, ['-o', 'ESCU-012345678-2-Build.hex', '-u', 'F4'])
        self.assertEqual(os.path.splitext(argList[1])[1], '.hex')

    @unittest.skipUnless(sys.platform.startswith('win'), 'Windows path semantics')
    def test_WindowsPathInArgumentFileIsNotMangled(self):
        """ A backslash is a path separator on Windows, so it must not be
            consumed as an escape character. See r47381.
        """
        fileName = self.writeArgsFile(r'-p D:\Build\Software.db -o "D:\Build\ESCU out.hex"' + '\n')
        argList = Process(['-f', fileName], '-f')
        self.assertEqual(argList, ['-p', r'D:\Build\Software.db',
                                   '-o', r'D:\Build\ESCU out.hex'])

    def test_MissingFile(self):
        missing = os.path.join(self.tempDir.name, 'nosuchfile.txt')
        with self.assertRaises(AssertionError):
            Process(['-f', missing], '-f')


if __name__ == '__main__':
    unittest.main()
