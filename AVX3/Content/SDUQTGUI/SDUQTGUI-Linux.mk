#
#  Runner file for building the SDUQTGUI
#
#  This should get called with O=xxx OBJDIR=xxxx CROSS_COMPILE=xxxx
#

QTMAKEFILE=qtMakefile.gen

all:
	$(CROSS_QMAKE)qmake SDUQTGUI-Linux.pro -o $(QTMAKEFILE)
	$(MAKE) O=$(O) OBJDIR=$(OBJDIR) CROSS_COMPILE=$(CROSS_COMPILE) -f $(QTMAKEFILE)


clean:
	rm -rf $(O) $(OBJDIR) -f $(QTMAKEFILE)