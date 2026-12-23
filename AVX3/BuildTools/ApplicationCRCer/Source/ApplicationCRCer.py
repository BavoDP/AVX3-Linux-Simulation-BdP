""" Calculates and inserts a CRC value into the correct place in the CodeBlock
    Header of an Application Intel HEX file. """

import array
import os
import struct
import sys
import getopt

if os.path.splitext(os.path.basename(sys.argv[0]))[0] == os.path.splitext(os.path.basename(sys.executable))[0]:
    # Running as PyInstaller'd EXECUTABLE...
    from Generated import VersionNumber
    __version__ = VersionNumber.ProductVersion
else:
    # Running as a SCRIPT via a python interpreter...
    # This is required for running as a script from a command prompt.
    sys.path.append(sys.path[0] + '/../../../Platform')
    from HamJet.Utils.HJVersion import ManuallyReadVersionXML
    __version__ = ManuallyReadVersionXML(os.path.dirname(__file__) + '/../Version-ApplicationCRCer.xml')


from HamJet.Utils import ihex

from HamJet.Utils import CRC32
from HamJet.Memory import Layouts
from HamJet.Memory.Structures import CodeBlockHeader
# PENDING:(WLF:) THIS CAN BE DISCARDED IF REQUIRED!!! It's just used for pretty printing
# of the Version Number read from the App we're CRC'ing...
from HamJet.Utils.HJVersion import Version


LAYOUTS = { 'F1' : Layouts.STM32F10xLayout,
            'F2' : Layouts.STM32F2xxLayout,
            'F3' : Layouts.STM32F3xxLayout,
            'F4': Layouts.STM32F4xxLayout }


def insert(into, data, start):
    into.mem[start:start+len(data)] = array.array('B', data)
    if into.highest < start+len(data):
        into.highest = start+len(data)


def determine_flash(root_name):
    if root_name.endswith('F1'):
        return 'F1'
    elif root_name.endswith('F2'):
        return 'F2'
    elif root_name.endswith('F3') or root_name.find('STM32F3') != -1:
        return 'F3'
    elif root_name.endswith('F4') or root_name.find('STM32F4') != -1:
        return 'F4'
    else:
        return None


def usage():
    print("""
%(appname)s:
    - Calculates and inserts a CRC value into the correct place in the CodeBlock
    Header of an Application Intel HEX file.
Version: %(version)s

Usage: %(appname)s [Options] input_file.hex

Options:
 -f Flash Layout. Must be one of:
        %(layouts)s
    If no layout is specified, an attempt will be made to to determine it from
    the input filename.

 -b Indicates input file is a Bootloader.

 -a Indicates input file is an Application (Default) - NOT a Bootloader.
    Do not use with -b.

 -o Output file name. If no extension is specified, '.hex' will be used.
    NOTE that having any '.' anywhere in the filename will cause it to be
    interpreted as having an extension!
    Default output file is the same as the input file - i.e. the input file
    will be over-written.

 -s Output to stdout (not to be used with -o).

 --version Display version information.

 -h or -? or --help Display this message.

Examples:
    %(appname)s.py -f F4 -o /some/outputfile /MyFiles/NoBootloadersHere/AVX3SomeFile.hex
    %(appname)s.py -f F3 -b ./AVX3/Boot/NTUSysBootloader-5.0-H6.hex
""" % { 'appname' : os.path.basename(sys.argv[0]),
        'version' : __version__,
        'layouts' : list(LAYOUTS.keys()) })


def main():
    #############################################################
    # Initialise local variables to defaults...
    #############################################################
    flash_layout = None
    output_file = None
    is_boot = False
    printout = False

    #############################################################
    # Interpret & Check Command-Line options...
    #############################################################
    # ===== Options =====
    try:
        opts, args = getopt.getopt(sys.argv[1:], 'bash?f:o:', ['version', 'help'])

        for opt, arg in opts:
            if opt == '-f':
                flash_layout = arg
            elif opt == '-o':
                output_file = arg
                if os.path.splitext(output_file)[1] == '':
                    output_file += '.hex'
            elif opt == '-b':
                is_boot = True
            elif opt == '-a':
                is_boot = False
            elif opt == '-s':
                printout = True

            elif opt == '--version':
                print(__version__)
                sys.exit()
            elif opt == '-h' or opt == '-?' or opt == '--help':
                usage()
                sys.exit()
            else:
               assert False, 'Error: Invalid option %s' % opt
    except Exception as ex:
        print(ex)
        usage();
        sys.exit(-1)

    # ===== Arguments =====
    if len(args) < 1 or 1 < len(args):
        print("Error: Incorrect number of arguments!")
        usage()
        sys.exit(-2)

    filename = args[0]
    assert os.path.exists(filename) is True, "Error: Input file '%s' does not exist!" % filename

    #############################################################
    # Check the Flash Layout (and try to auto-detect if necessary
    #############################################################
    if flash_layout is None:
        # Try to determine from input HEX file-name
        flash_layout = determine_flash(os.path.splitext(filename)[0])
    assert flash_layout is not None, \
        'Error: No flash layout specified - use either -f argument or input filename'
    assert flash_layout in LAYOUTS.keys(), \
        'Error: Unknown flash layout %s (must be one of %r)' % (flash_layout, list(LAYOUTS.keys()))
    layout = LAYOUTS[flash_layout]()


    #############################################################
    # Create a base image and read in the specified hex files...
    #############################################################
    if is_boot:
        image = ihex.MemReader(offset=layout.boot.address)
    else:
        # Application is prefixed with stubbed-out Bootloader - ignore it
        image = ihex.MemReader(offset=layout.app.address)

    print('Reading Image: input <= %s' % filename)
    image.read(open(filename))


    #############################################################
    # Derive the CRC
    #############################################################
    if is_boot is True:
        hdr_addr = layout.boot.header.address
    else:
        hdr_addr = layout.app.header.address
    hdr_size = CodeBlockHeader.size()
    hdr_start = hdr_addr - image.offset
    hdr_end = hdr_start + hdr_size

    code_header = CodeBlockHeader(layout.byte_order, hdr_addr, image.mem[hdr_start:hdr_end].tobytes())

    ###  Valid Header? Forge ahead!
    if code_header is not None:
        appver = Version.FieldsToString(code_header.versionMajor, code_header.versionMinor,
                                         None, code_header.versionPatch,
                                         None)
        print('    :%s: start=0x%08X size=%d version=%s' % \
                ('Bootloader ' if is_boot else 'Application', image.offset, image.highest, appver))
        print('    :Header     : start=0x%08X format=%d.%d size=%d; crc=0x%08X length=%d' % \
                (hdr_addr, code_header.formatMajor, code_header.formatMinor, \
                     code_header.size(code_header.format), code_header.crcValue, code_header.crcLength))

        # Check CRC length in CodeBlock Header then calculate the CRC Value.
        code_block_end = int((image.highest + 3) / 4) * 4
        assert code_block_end >= code_header.crcLength, \
            'Error: Image length (%d) < Code Block CRC Length (%d)' % (code_block_end, code_header.crcLength)

        # EVERYTHING now uses CRC-32(STM)
        # Note also that CRC-32(STM) must be on DWORD boundary
        # Note also that we ASS-U-ME the CRC runs from byte [8] onwards
        # - this is an ASSUMPTION and may change later...
        crc_test = CRC32.crc32stm(image.mem[hdr_start + 8:hdr_start + code_header.crcLength].tobytes())
        # ALWAYS Fill-in the CRC Value (we expect it to be blank)
        print('        :Filling in CRC with calculated value 0x%08X...' % crc_test)
        code_header.set_field('crcValue', crc_test)
        insert(image, code_header.encode(), hdr_start)

    ### Invalid data :( Sad panda face
    else:
        print("Error: Couldn't find a valid Header - Cannot do anything\n")
        sys.exit(-1)

    #############################################################
    # Write out the result as a new hex file...
    #############################################################

    if output_file is None:
        output_file = filename
    try:
        print('Writing Image: output => %s' % output_file)
        writer = ihex.MemWriter(image)
        if printout is False:
            writer.write(open(output_file, 'w'))
        else:
            writer.write(sys.stdout)

    except Exception as e:
        print(e)


if __name__ == '__main__':
    main()
