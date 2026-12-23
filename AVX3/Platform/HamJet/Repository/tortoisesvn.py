""" Tortoise SVN client integration.
"""
import os
from HamJet.Utils.log import Log

class CommitMessage(Log):
    """ A type of Log that Provides a mechanism to create a batch file that, when 
    run, will open the TortoiseSVN commit window with the commit
    message contents pre-filled with the content of the log.
    """
    def createCommit(self, workingCopy):
        shortcutFilename = workingCopy + ".bat" 
        with open(shortcutFilename, mode='w') as f:
            f.seek(0)
            f.write("TortoiseProc.exe /path:" + workingCopy + " /command:commit /logmsgfile:" + os.path.abspath(self.filename))
            f.truncate()