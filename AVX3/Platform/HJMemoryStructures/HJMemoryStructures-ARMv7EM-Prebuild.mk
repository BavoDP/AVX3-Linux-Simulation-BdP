#
# CrossStudio for ARM Makefile wrapper.
#

all: timestamp.ts

include ./GenerateCode.mk

timestamp.ts:
	touch ./Source/Generated/timestamp.ts
