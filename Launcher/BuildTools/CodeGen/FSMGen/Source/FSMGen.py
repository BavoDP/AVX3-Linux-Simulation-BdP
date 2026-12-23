"""Generate state machine code from a MagicDraw diagram."""

import sys
import getopt
import zipfile
import re
import os

sys.path.append(sys.path[0] + '/../../Common')

from XMLBinder import XMLObject
from mako.template import Template
from mako.runtime import Context

import FSMModel
import TemplateHelpers

DEBUG = True

def lint(model):
    """Check a model for common errors"""
    def walk(region):
        for state in region.states:
            if re.match('_[0-9a-f]+_[0-9a-f]+_', state.name):
                print('State "%s" has a default name' % state.name)
                print('Parents:',)
                x = state
                while getattr(x, 'parent', None):
                    x = x.parent
                    print('-> %s' % x.name)

            if state.regions:
                for child in state.regions:
                    walk(child)
            else:
                assert state.incoming, 'State "%s" has no incoming transitions' % state.name

    def check_machines(node):
        if isinstance(node, FSMModel.Class) and node.machines:
            for machine in node.machines:
                for region in machine.regions:
                    walk(region)

    model.walk(check_machines)

def make_ids(node, ids):
    ids[node.id] = node

    for child in node.children:
        make_ids(child, ids)

    return ids

def mark_static(node, ids):
    klass = ids[node.base_Class]
    klass.stereotypes.append('static')

def mark_top_state(node, ids):
    region = ids[node.base_State]
    region.stereotypes.append('top_state')

def mark_periodic(node, ids):
    operation = ids[node.base_Operation]
    operation.stereotypes.append('periodic')

def namesort(values):
    names = []
    names.extend(values)

    names.sort()
    return names

class FlatMachine:
    def __init__(self, klass):
        self.name = klass.name
        self.klass = klass
        self.machine = klass.machines[0]

        self.states = []
        self.regions = []

        self.operations = set()
        self.operation_names = set()
        self.events = set()
        self.event_names = set()
        self.guards = set()

        for region in self.machine.regions:
            self.walk(region)

        def add_operations(node):
            if isinstance(node, FSMModel.Activity):
                for operation in node.operations:
                    index = operation.find('(')

                    if index >= 0:
                        name = operation[:index]
                    else:
                        name = operation

                    if name not in self.operation_names and operation.find('::') == -1:
                        self.operations.add(operation)
                        self.operation_names.add(name)

        def add_events(node):
            if isinstance(node, FSMModel.Activity):
                for event in node.events:
                    index = event.find('^')

                    if index >= 0:
                        name = event[index:]
                    else:
                        name = event

                    if name not in self.event_names:
                        self.events.add(event)
                        self.event_names.add(name)

        klass.walk(add_operations)
        self.operations = namesort(self.operations)
        klass.walk(add_events)
        self.events = namesort(self.events)

        def add_guards(node):
            if isinstance(node, FSMModel.Transition) and node.guard and node.guard != 'else' and node.guard.find('::') == -1:
                self.guards.update(FSMModel.split_functions(node.guard))

        klass.walk(add_guards)

        self.guards = namesort(self.guards)

    def walk(self, region):
        for state in region.states:
            if state.regions:
                for child in state.regions:
                    self.regions.append(child)
                    self.walk(child)
            else:
                self.states.append(state)

def usage():
    print( """%(name)s - generate state machines from a MagicDraw diagram.

Usage:
 %(name)s [-o output-name] [-D name=value] [-m machine-name] -t template-name files...

 -o  sets the file name to write the output to
 -m  sets the name of the machine to output
 -t  sets the template used in generating the machine
 -D  defines a value in the template
 files... are either MagicDraw .mdxml or .mdzip diagrams
""" % {'name': sys.argv[0]})

def main():
    template = None
    out = None
    machine_name = None
    defines = {}

    opts, args = getopt.getopt(sys.argv[1:], 'm:o:t:D:')

    try:
        for opt, arg in opts:
            if opt == '-o':
                out = TemplateHelpers.fix_wslpath(arg)
            elif opt == '-t':
                template = os.path.abspath(arg)
            elif opt == '-D':
                name, value = arg.split('=')
                defines[name] = value
            elif opt == '-m':
                machine_name = arg
            else:
                assert False, 'Unrecognised option %s' % opt

        assert template, 'Template option is required'
        assert len(args) > 0, 'At least one input is required'
    except Exception as e:
        print(e)
        usage()
        sys.exit(-1)

    machines = []
    models = []

    for arg in args:
        if zipfile.is_zipfile(arg):
            file = zipfile.ZipFile(arg, 'r')
            names = file.namelist()
            assert len(names) == 1, 'MagicDraw ZIP files should only have one member'

            contents = file.read(names[0])
            file.close()

        else:
            file = open(arg, 'r')
            contents = file.read()
            file.close()

        doc = XMLObject().fromstring(contents)

        for model in doc.XMI.get('uml:Model', []):
            m = FSMModel.Model(model)
            ids = make_ids(m, {})
            m.fixup(ids, None)
            m.final()

            lint(m)

            models.append(m)

            def add_machines(node):
                if isinstance(node, FSMModel.Class) and node.machines:
                    machines.append(node)

            m.walk(add_machines)

        for static in doc.XMI.get('Data:static', []):
            mark_static(static, ids)

        for top_state in doc.XMI.get('Data:top_state', []):
            mark_top_state(top_state, ids)

        for periodic in doc.XMI.get('Data:periodic', []):
            mark_periodic(periodic, ids)

    flat_machines = [FlatMachine(x) for x in machines]

    search = {
        'xmlmodel' : FSMModel,
        'model': models[0],
        'models': models,
        'machines': machines,
        'flat_machines': flat_machines,
        'defines': defines,
        'helpers': TemplateHelpers,
        'cmdline': ', '.join(sys.argv),
        '_set_with_template': True
        }

    if machine_name:
        match = [x for x in flat_machines if x.name == machine_name]
        assert len(match) > 0, 'Machine {} not found. Available machines are {}'.format(machine_name, [x.name for x in flat_machines])
        assert len(match) == 1, 'More than one matching machine found'

        search['flat_machine'] = match[0]

    tmpl = Template(filename=template)

    got = tmpl.render(params=search)

    #print(got)

    if out:
        sink = open(out, 'w')
    else:
        sink = sys.stdout

    print(got, end="", file=sink)

    if DEBUG:
        print("out file is: ", out)

if __name__ == '__main__':
    main()
