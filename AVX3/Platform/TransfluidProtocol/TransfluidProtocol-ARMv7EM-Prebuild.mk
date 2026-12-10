#
# CrossStudio for ARM Makefile 'wrapper'.
# Wraps-up all pre-build makefiles 'cos CrossWorks Combining projects can only
# have a single call in them.
#
# WARNING: This file may ONLY have calls to other Makefiles - NOTHING ELSE!!!
# You have been warned...
#

# Provide a do-nothing o/p file that we can use in the RACW 'Combining' project...
all: timestamp.ts

include ./TransfluidProtocol-CodeGen.mk

timestamp.ts:
	touch ./Source/Generated/timestamp.ts
