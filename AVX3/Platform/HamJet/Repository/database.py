""" A database of users of svn externals, and the externals each uses.
    This implementation uses SQLite.
"""

import sqlite3

class Database():
    def __init__(self, filename):
        self.connection = sqlite3.connect(filename)

    def wipe(self):
        cursor = self.connection.cursor()
        # Wipe the whole table and build it up again
        cursor.execute("DROP TABLE IF EXISTS externals")
        # Note that the user must be the PRIMARY KEY (or at least UNIQUE) for the
        # REPLACE INTO to work later.
        cursor.execute("CREATE TABLE externals (user TEXT PRIMARY KEY, externals TEXT)")
        cursor.close()

    def commit(self):
        # Commit all pending changes
        self.connection.commit()

    def close(self):
        # close the connection
        self.connection.close()

    def insert(self, user, externalList):
        # Insert a row into the table
        cursor = self.connection.cursor()
        cursor.execute("INSERT INTO externals (user, externals) VALUES (?, ?)", [user, ",".join(externalList)])
        cursor.close()

    def update(self, user, externalList):
        # Update a row matching user with a new external list.
        # Will insert if it it doesn't exist.
        # Use SQLite REPLACE (which will delete the existing row if it exists, then
        # insert the updated row)
        cursor = self.connection.cursor()
        cursor.execute("REPLACE INTO externals (user, externals) VALUES (?, ?)", [user, ",".join(externalList)])
        cursor.close()

    def get(self):
        entries = {}
        cursor = self.connection.cursor()
        cursor.execute('SELECT * FROM externals')
        for ext, users in cursor:
            userList = users.split(",")
            entries.setdefault(ext, []).extend(userList)
        cursor.close()
        return entries

