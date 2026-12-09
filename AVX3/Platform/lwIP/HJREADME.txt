==============================================================================
Communications/Internet/lwIP
==============================================================================

This package is a vendor drop of lwIP from http://download.savannah.nongnu.org/releases/lwip/

This is a 'Vendor Branch'. So the 'trunk' is created by copying (branching) the
files EXACTLY as they come from the vendor from a 'vendor' branch alongside the
trunk. The trunk then contains the modifications to the original files as made
by CWFHamilton.

The 'vendor' branch receives new versions from as they come from the vendor.
These show up as local modifications in the 'vendor' branch, which are then "merged"
into the trunk to update it to the latest version whilst keeping the
HJ-specific changes.

NOTE that you may need to do a 'Forced' merge from the 'vendor' branch into the
Trunk to get it to work properly.

For more information on how vendor code is handled at Hamilton Jet, see the 
"Vendor Code" section in:

\\hamctl\Information Libraries\Activities Library\Asset Activities\Control Systems\AVX3\Development\Design\2015-01 Source Code Organisation\Deliverables\Source Code Organisation.pdf

==============================================================================
HamJet modifications
==============================================================================
This file desribes the modifications made to lwIP in trunk compared to the vendor branch:
   * Added HJREADME.txt
   * Added lwIP-ARMv7EM-HamRTime.hzp
   * Added ports directory, containing:
      - ARMv7EM-HamRTime - port (lwipopts.h, cc.h) for ARMv7EM on HamRTime
