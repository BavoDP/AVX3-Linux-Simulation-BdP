#
#  Runner file for building the SDUQTWifiGUI
#
#  This should get called with O=xxx OBJDIR=xxxx CROSS_COMPILE=xxxx
#

QTMAKEFILE=qtMakefile.gen

all:
	$(CROSS_QMAKE)qmake SDUQTWifiGUI-Linux.pro -o $(QTMAKEFILE)
	$(MAKE) O=$(O) OBJDIR=$(OBJDIR) CROSS_COMPILE=$(CROSS_COMPILE) -f $(QTMAKEFILE)


clean:
	rm -rf $(O) $(OBJDIR) -f $(QTMAKEFILE)
