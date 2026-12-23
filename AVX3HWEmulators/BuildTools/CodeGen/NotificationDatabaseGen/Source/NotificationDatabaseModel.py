"""The corresponding model to a NotificationDatabase XML file.
    Parses the XML into a nice friendly model for pushing through a template."""

import sys

sys.path.append(sys.path[0] + "/../../Common")

from XMLBinder import Node, List, String, Boolean

from TemplateHelpers import make_codename

# Helper functions to get the maximum possible length of a string (excluding null terminator).
# Templates can then static assert based on their knowledge of how the strings will be used.
# This isn't a particularly elegant solution but it's cheap and better than nothing,
# evidently given the recurring tickets about string truncation issues.

# For strings that use the abbreviations, the rules are (if the rules change this will need to be updated...):
# [S] = Control Station Abbreviation: 8
# [J] = Propulsion Line Location Abbreviation: 8
# [M] = Control Mode Abbreviation: 9
# [A] = Control Action Abbreviation: 11
# [E] = Electrical System Scope Abbreviation: 8
# [I] = Instance: 2 (0 - 31)
# We treat optional fields (delimited using {}) as the worst case, but we don't need to include the delimiters themselves.
def maximumLengthWithAbbreviations(string):
    return len(string
               .replace("{", "")
               .replace("}", "")
               .replace("[S]", "Aft Brdg")
               .replace("[J]", "Port Out")
               .replace("[M]", "Manoeuvre")
               .replace("[A]", "Manoeuvring")
               .replace("[E]", "Port Out")
               .replace("[I]", "30"))

# For strings that use the full names, the rules are:
# [S] = Control Station: 13 (the comment on the type says 17 but for now the actual maximum is 13...)
# [J] = Propulsion Line Location: 16
# [M] = Control Mode: 16
# [A] = Control Action: 11
# [E] = Electrical System Scope: 16
# [I] = Instance: 2 (0 - 31)
# We treat optional fields (delimited using {}) as the worst case, but we don't need to include the delimiters themselves.
def maximumLength(string):
    return len(string
               .replace("{", "")
               .replace("}", "")
               .replace("[S]", "Upper Str Pos")
               .replace("[J]", "Centre Starboard")
               .replace("[M]", "Three Axis Setup")
               .replace("[A]", "Manoeuvring")
               .replace("[E]", "Centre Starboard")
               .replace("[I]", "30"))

class NamedItem(Node):
    name = String()

    def _pass1(self):
        self.codename = make_codename(self.name)

class Data(Node):
    level = String()
    priority = String()
    sound = String("")
    resetIsSupported = Boolean(False)

    def _pass1(self):
        # default sounds (for most cases)
        if self.sound == "":
            if self.level == "Alarm":
                self.sound = "Continuous"
            elif self.level == "Warning":
                self.sound = "TwoLongBeeps"
            elif self.level == "Confirmation":
                self.sound = "TwoShortBeeps"
            elif self.level == "Guidance":
                self.sound = "Silence"
            else:
                pass

class Local(Node):
    summary = String("")

    def _pass1(self):
        self.maximumSummaryLength = maximumLengthWithAbbreviations(self.summary)

class Display(Node):
    summary = String("")
    layout = String()
    title = String("")
    secondTitle = String("")
    icon = String("None")
    iconText = String("")
    secondIcon = String("None")
    secondIconText = String("")

    def _pass1(self):
        self.maximumSummaryLength = maximumLengthWithAbbreviations(self.summary)
        self.maximumTitleLength = maximumLength(self.title)
        self.maximumSecondTitleLength = maximumLength(self.secondTitle)
        self.maximumIconTextLength = maximumLength(self.iconText)
        self.maximumSecondIconTextLength = maximumLength(self.secondIconText)

class Notification(NamedItem):
    subcodeFilter = Boolean()
    comment = String("")
    data = Data()
    local = Local()
    display = Display()

class Section(NamedItem):
    notifications = List(Notification, [])

class Database(Node):
    sections = List(Section, [])

class Document(Node):
    """The containing document. Use this to parse a file."""
    #: The top level tree
    database = Database()

    def __init__(self):
        super().__init__()

        self._all_notifications = None

    @property
    def all_notifications(self) -> 'dict[str, Notification]':
        '''Returns a flattened dictionary of all Notifications in the Database, keyed by name.'''
        if self._all_notifications is None:
            self._all_notifications = { n.name: n for section in self.database.sections for n in section.notifications }
        return self._all_notifications

def parse(filename, context=None, types_doc=None):
    """Parse a 'NotificationDatabase' XML document."""
    doc = Document().parse(filename, context, strict=False)

    if types_doc is not None:
        notification_id = next((e for e in types_doc.codemodel.enums if e.name == "Notification ID"), None)
        if notification_id is not None:
            # We expect to have an entry for every NotificationID, and expect them to be in the correct order
            # The first entry in the NotificationID enum is "None" and the last is "NotificationIDCount",
            # so we skip those. We also skip "DEPRECATEDRelease1NotificationIDCount"... for reasons...
            dummy_entries = ["None", "NotificationIDCount", "DEPRECATEDRelease1NotificationIDCount"]
            notification_id_entries = [entry.codename for entry in notification_id.entries if entry.codename not in dummy_entries]
            problems = []
            database_entries = [n for section in doc.database.sections for n in section.notifications]
            for i, notification_id_entry in enumerate(notification_id_entries):
                if i >= len(database_entries):
                    problems.append(f"NotificationID '{notification_id_entry}' is not defined in the NotificationDatabase!")
                else:
                    database_entry_name = make_codename(database_entries[i].name)
                    if database_entry_name != notification_id_entry:
                        problems.append(f"Expected entry {i} in the NotificationDatabase to be '{notification_id_entry}' but found '{database_entry_name}' instead!")
            if len(database_entries) > len(notification_id_entries):
                problems.append(f"Found {len(database_entries)} entries in the NotificationDatabase but expected {len(notification_id_entries)} based on the NotificationID enum!")
            if len(problems) > 0:
                raise ValueError("Errors found in NotificationDatabase:\n" + "\n".join(problems))
        else:
            print("WARNING: No NotificationID enum found in types document, skipping validation of Notification names.")

    return doc


def main():
    """When run as a script, pretty-print the parsed document."""
    import pprint
    import XMLBinder as Binder

    doc = parse(sys.argv[1])
    pprint.pprint(Binder.to_dict(doc))

if __name__ == '__main__':
    main()
