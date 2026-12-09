"""Layout of embedded target memory (including headers and reserved sections)."""

# See also:
#   - Bootloader "STM32F..._Boot_flash_placement.xml";
#   - Application "STM32F..._flash_placement.xml";
# These *should* all line up. If they don't, FIX IT!

# just to get the size:
from HamJet.Memory.Structures import VersionExtendedData

import os
import tempfile
import tarfile

class Section(object):
    """ A section with an address and a size. The address may be None if the section
        is not present. The size may be None if it is unknown.
    """
    def __init__(self, address, size):
        self.address = address
        self.size = size
        if size is None or address is None:
            self.last = None
        else:
            self.last = self.address + self.size - 1

class BootSection(Section):
    """ The Section of the layout where the Boot code resides.
    """
    def __init__(self, address, size, header_address, header_size):
        self.header = Section(header_address, header_size)
        super().__init__(address, size)

class BuildSection(Section):
    """ The Section of the layout where the Build information resides.
    """
    def __init__(self, address, size, identity_address, identity_size, hardware_address, hardware_size ):
        self.identity = Section(identity_address, identity_size)
        self.hardware = Section(hardware_address, hardware_size)
        super().__init__(address, size)

class AppSection(Section):
    """ The Section of the layout where the Application code resides.
    """
    def __init__(self, address, size, header_address, header_size, code_address, code_size):
        self.header = Section(header_address, header_size)
        self.code = Section(code_address, code_size)
        super().__init__(address, size)

class DataFlashSection(Section):
    """ The Section of the layout where the DataFlash resides.
    """
    def __init__(self, address, size ):
        super().__init__(address, size)

class FlashLayout(object):
    """ A collection of memory Sections.
    """
    def __init__(self, byte_order):
        assert byte_order in ['<', '>'], 'Invalid byte order %s supplied for FlashLayout' % byte_order
        self.byte_order = byte_order

    def __str__(self):
        names = [n for n in dir(self) if not n.startswith('_') and n.endswith('address')]
        names.sort(key=lambda n: getattr(self, n))
        width = max(len(n) for n in names)
        return ('%s\n' % self.__class__.__name__) + \
               ''.join('    %-*s = 0x%08X\n' % (width, n, getattr(self, n)) for n in names)


class STM32FlashLayout(FlashLayout):
    """ The Layout for STM32 micros.
    """
    # Currently ALL STM32's have the same Boot Header Offset - lucky for us...
    _boot_header_offset = 0x20

    def __init__(self, start_address, byte_order):
        self.flash_address = start_address
        # Here are the common assumptions about STM32 Flash layouts, all in one place
        self.boot = BootSection(start_address, self._boot_total_size, start_address + self._boot_header_offset, self._boot_header_size )

        # The build section immediately follows the boot section
        build_start = self.boot.last+1
        # The build identity takes up all the space before the environment hardware table
        build_identity_size = self._build_environment_hardware_table_offset
        # The build environment hardware table takes up the rest of the build section
        build_environment_size = self._build_total_size - self._build_environment_hardware_table_offset
        self.build = BuildSection(build_start, self._build_total_size, build_start, build_identity_size, build_start + self._build_environment_hardware_table_offset, build_environment_size)

        # the app section immediately follows the build section
        app_start = self.build.last+1
        # the app header goes from the end of the build section to the start of the app code
        app_header_size = self._app_code_offset
        self.app = AppSection(app_start, self._app_total_size, app_start, app_header_size, app_start + self._app_code_offset, self._app_code_size)

        self.dataflash = DataFlashSection(self._dataflash_address, self._dataflash_total_size)
        super(STM32FlashLayout, self).__init__(byte_order)

    def package_record_address(self, end_of_code):
        return ((end_of_code + VersionExtendedData.size() + self._flash_page_size - 1) // self._flash_page_size) * self._flash_page_size

    def version_extended_address(self, end_of_code):
        return (end_of_code)

class imx6BuildOnlyLayout(FlashLayout):
    """ An imx layout with only Build Data.
    """
    def __init__(self, start_address, byte_order):
        self.flash_address = start_address
        self.build = BuildSection(start_address, self._build_total_size, start_address, self._build_identity_size, self._build_environment_hardware_table_offset, self._build_environment_size)
        super(imx6BuildOnlyLayout, self).__init__(byte_order)

class imx6AppOnlyLayout(FlashLayout):
    """ An imx layout with only App data.
    """
    def __init__(self, start_address, byte_order):
        self.flash_address = start_address
        # the package record is first, allow 4K
        # to get the address code will call the package_record_address function
        package_record_size = (1024 * 4)
        # the version extended data is next, allow 4K
        # to get the address code will call the version_extended_address function
        self._version_address = start_address + package_record_size
        version_size = (1024 * 4)
        # the app header starts here, the last 4K before the app
        app_header_size = (1024 * 4)
        app_header_start = self._version_address + version_size
        code_start = (start_address + package_record_size + version_size + app_header_size)

        self.app = AppSection(start_address, self._app_total_size, app_header_start, app_header_size, code_start, self._app_code_size)
        super(imx6AppOnlyLayout, self).__init__(byte_order)

    def package_record_address(self, end_of_code):
        return (self.flash_address)

    def version_extended_address(self, end_of_code):
        return (self._version_address)


class STM32F10xLayout(STM32FlashLayout):
    # Pages 0-3 (Low/Med Density) or Pages 0-1 (High Density) =
    #  Boot-Block section = 4 KiBytes
    _boot_total_size = 0x1000
    _boot_header_size= None
    # Pages 4-5 (Low/Med Density) or Page 2 (High Density) =
    #   Build-Block section = 2 KiBytes
    _build_total_size = 0x800
    _build_environment_hardware_table_offset = 0x400
    # Page 6 (Low/Med Density) or Page 3 (High Density) =
    _app_total_size = None
    _app_code_offset = 0x200
    _app_code_size = None
    # Assume High Density (2K page size)
    _flash_page_size = 2048
    # Non-Volatile Data-Flash
    _dataflash_address = 0xC0000000;
    _dataflash_total_size = 0x20000000;

    def __init__(self, flash_address=0x08000000):
        # STM32's are LITTLE-endian
        super(STM32F10xLayout, self).__init__(flash_address, '<')

class STM32F2xxLayout(STM32FlashLayout):
    # Sector 0 = Boot-Block section = 16 KiBytes
    _boot_total_size = 0x4000
    _boot_header_size = None
    # Sector 1 = Build-Block section = 16 KiBytes
    _build_total_size = 0x4000
    _build_identity_size = 0x400
    _build_environment_hardware_table_offset = 0x400
    # Sector 2 = App-Block section = <rest of Flash>
    _app_total_size = None
    _app_code_offset = 0x200
    _app_code_size = None
    # Pretend it's all 128K pages
    _flash_page_size = (128 * 1024)
    # Non-Volatile Data-Flash
    _dataflash_address = 0xC0000000;
    _dataflash_total_size = 0x20000000;

    def __init__(self, flash_address=0x08000000):
        # STM32's are LITTLE-endian
        super(STM32F2xxLayout, self).__init__(flash_address, '<')


class STM32F3xxLayout(STM32FlashLayout):
    # Pages 0-2 = Boot-Block section = 6 KiBytes
    _boot_total_size = 0x1800
    _boot_header_size = None
    # Page 3 = Build-Block section = 2 KiBytes
    _build_total_size = 0x800
    _build_environment_hardware_table_offset = 0x400
    # Page 3 = App-Block section = <rest of Flash>
    _app_total_size = None
    _app_code_offset = 0x200
    _app_code_size = None
    # ALL have 2K page size
    _flash_page_size = 2048
    # Non-Volatile FRAM
    # PENDING:(WLF:) FIX THIS!!! Will need to be corrected for FRAM...
    _dataflash_address = 0xC0000000;
    _dataflash_total_size = 0x20000;     # 128 KByte

    def __init__(self, flash_address=0x08000000):
        # STM32's are LITTLE-endian
        super(STM32F3xxLayout, self).__init__(flash_address, '<')

class STM32F4xxLayout(STM32FlashLayout):
    # Sector 0 = Boot-Block section = 16 KiBytes
    _boot_total_size = 0x4000
    _boot_header_size = None
    # Sector 1 = Build-Block section = 16 KiBytes
    _build_total_size = 0x4000
    _build_environment_hardware_table_offset = 0x400
    # Sector 2 = App-Block section = <rest of Flash>
    _app_total_size = None
    _app_code_offset = 0x200
    _app_code_size = None
    # Pretend it's all 128K pages
    _flash_page_size = (128 * 1024)
    # Non-Volatile FRAM
    # PENDING:(WLF:) FIX THIS!!! Will need to be corrected for FRAM...
    _dataflash_address = 0xC0000000;
    _dataflash_total_size = 0x20000;     # 128 KByte

    def __init__(self, flash_address=0x08000000):
        # STM32's are LITTLE-endian
        super(STM32F4xxLayout, self).__init__(flash_address, '<')


class imx6BuildLayout(imx6BuildOnlyLayout):
    # Sector 1 = Build-Block section
    # contains identity data
    _build_total_size = 0x400
    _build_identity_size = 0x400
    # no hardware table
    _build_environment_hardware_table_offset = None
    _build_environment_size = 0

    def __init__(self):
        # note that the build only layout for imx6 is just a binary dump
        # so flash address starts at 0
        flash_address = 0
        # imx6's are LITTLE-endian
        super(imx6BuildLayout, self).__init__(flash_address, '<')

class imx6AppLayout(imx6AppOnlyLayout):
    # Sector 2 = App-Block section = <rest of Flash>
    _app_code_offset = 0x200

    _pattern = b"PACKAGE INFO RECORD\n"
    _pattern += b'\x00'*(1024 - len(_pattern))

    def __init__(self, data):
        # note that the flash address (ie the start address) for the app will be
        # where the pattern "PACKAGE INFO RECORD\n" followed by b'/00' to pad to 1K starts
        # if we can't find this then barf
        flash_address = bytearray(data).find(self._pattern)
        if flash_address == -1:
            # no pattern!
            assert False, "Invalid imx6 file: Package info record start position not found"
        else:
            # skip the pattern
            flash_address += len(self._pattern)
        self._app_total_size = len(data) - flash_address
        self._app_code_size = self._app_total_size - self._app_code_offset
        # imx6's are LITTLE-endian
        super(imx6AppLayout, self).__init__(flash_address, '<')


class Win32ExeLayout(FlashLayout):
    _PackageSection = ".package"
    _AppHeaderSection = ".app_header"
    _AppExtendedVersionSection = ".app_version_extended_data"

    def __init__(self, input_file):
        from HamJet.Utils import PortableExecutableInfo

        # --- Figure out the offset of the sections ---
        self._image_size = PortableExecutableInfo.get_image_size(input_file)
        self._code_offset, self._code_size = PortableExecutableInfo.get_section_offset(input_file, ".text")
        self._package_offset, self._package_size = PortableExecutableInfo.get_section_offset(input_file, self._PackageSection[:8])
        self._app_header_offset, self._app_header_size = PortableExecutableInfo.get_section_offset(input_file, self._AppHeaderSection[:8])
        self._app_version_extended_offset, self._app_version_extended_size = PortableExecutableInfo.get_section_offset(input_file, self._AppExtendedVersionSection[:8])
        self.app = AppSection(0,                            # address (of Application Section)
                              self._image_size,             # size (of Application Section)
                              self._app_header_offset,      # header_address
                              self._app_header_size,        # header_size
                              self._code_offset,            # code_address
                              self._code_size)              # code_size
        # Exe's are LITTLE-endian
        super(Win32ExeLayout, self).__init__('<')

    def package_record_address(self, end_of_code):
        return (self._package_offset)

    def version_extended_address(self, end_of_code):
        return (self._app_version_extended_offset)

# Helper function to extract the system tgz into the destination directory
def extract_system_tgz(source, destination, quiet):
    if not quiet:
        print( "Extracting images ...")

    # Peel back the layers of the onion until we get the avx3system.tgz that contains the .hex files.
    with open( source, 'rb' ) as system_tgz:
        # Read the file and see where the "app code" starts.
        # This is the header we need to skip to create an actual valid .tgz file.
        # It should always be at 13 * 1024, but we have the layout available here so we'll use it.
        imx6Layout = imx6AppLayout(system_tgz.read())
        header_size = imx6Layout.app.code.address
        system_tgz.seek(header_size)
        # Create an actual valid tgz file in a short-lived temporary directory. This is not the same as the
        # destination directory, this one will be automatically cleaned up before this function exits.
        with tempfile.TemporaryDirectory() as tempDir:
            valid_tgz = os.path.join(tempDir, "valid.tgz")
            # Open a new file and dump the remaining system.tgz bytes (without the header):
            with open(valid_tgz, 'wb') as temp:
                temp.write(system_tgz.read())
            # Then re-open it as a tar file:
            with tarfile.open(valid_tgz, 'r') as valid:
                try:
                    # Extract the internal avx3system.tgz that contains the .hex (and .bin files) for SDU-based reprogramming:
                    avx3system = valid.extractfile("update/avx3system.tgz")
                    with tarfile.open(fileobj=avx3system, mode='r') as inside_tar:
                        # and finally, extract the contents of this internal tar file to the destination directory:
                        inside_tar.extractall(destination)
                except KeyError:
                    # The internal avx3system.tgz is not found. Add nothing to the destination directory.
                    pass

if __name__ == "__main__":
    layout = STM32F4xxLayout(0x0000)
    print(layout.build.hardware.address)
