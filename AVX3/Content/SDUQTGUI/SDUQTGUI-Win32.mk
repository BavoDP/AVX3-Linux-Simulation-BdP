#
#  Runner file for building the SDUQTGUI
#
#  THis should get called with O=xxx OBJDIR=xxxx CROSS_COMPILE=xxxx
#

BUILDCONFIG ?= Debug

CONTENT = .
OUTPUTPROJECT = $(CONTENT)/SDUQTGUI-Win32.vcxproj
INPUTPROJECT= $(CONTENT)/SDUQTGUI-Linux.pro

# Note these are relative to CONTENT, not this dir
O = ../../Output/$(BUILDCONFIG)
OBJDIR = ../../Output/$(BUILDCONFIG)

export O
export OBJDIR

VS = "C:\Program Files (x86)\Microsoft Visual Studio 12.0\Common7\IDE\devenv.exe" /build $(BUILDCONFIG)

all:
	qmake -o $(OUTPUTPROJECT) -r -tp vc $(INPUTPROJECT)
	cmd.exe /c $(VS) $(OUTPUTPROJECT)


clean:
	rm -rf $(O) $(OBJDIR)
	rm -rf $(OUTPUTPROJECT)
	rm -rf $(OUTPUTPROJECT).filters
	rm -rf $(CONTENT)/debug
	rm -rf $(CONTENT)/release
