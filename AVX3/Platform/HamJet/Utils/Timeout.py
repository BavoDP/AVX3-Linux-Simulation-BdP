""" """

import time

class Timeout:
    def __init__(self, period):
        self.period = period
        self.start()

    def start(self):
        self.end = time.time() + self.period

    def is_expired(self):
        return time.time() >= self.end

    expired = property(is_expired)

