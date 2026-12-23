""" A very basic log. Writes to a file after every operation.
    """

import os

class Log():
    def __init__(self, name, directory="."):
        self.filename = os.path.join(directory, name)
        with open(self.filename, mode='w') as f:
             f.seek(0)
             f.truncate()

    def write(self, data):
        with open(self.filename, mode='a') as f:
            f.write(data)
