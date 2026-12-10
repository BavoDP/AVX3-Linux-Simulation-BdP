# Build a directory structure of Definitions in the Output
#

TOPDIR = ../../../
PLATFORMDIR ?= $(TOPDIR)Platform

DISTRIBUTIONDIR = $(TOPDIR)/Output/Definitions/

PROTOCOLS = AVX3Protocol IPCProtocol XCProtocol NMEA2000Protocol ISO11783Protocol HJProtocol PLEProtocol
TYPES = AVX3Types IPCTypes XCTypes NMEA2000Types ISO11783Types HJTypes NMEA0183Types PLETypes

all: $(PROTOCOLS) $(TYPES)

$(PROTOCOLS) $(TYPES):
	@echo "Copying definitions for $@"
	@mkdir -p $(DISTRIBUTIONDIR)$@
	@cp -r $(PLATFORMDIR)/$@/Definitions/*xml $(DISTRIBUTIONDIR)/$@


clean:
	echo "Deleting $(DISTRIBUTIONDIR)"
	rm -rf $(DISTRIBUTIONDIR)

FORCE:
