"""Generate source code for 'HAL' (Hardware Abstraction Layer) files from the
    HAL XML Model."""

import sys
import getopt

sys.path.append(sys.path[0] + '/../../Common')

import HALModel
from TemplateHelpers import Generator


# Make our own version of the 'Generator' class just so that we can over-ride
# the usage function with something customised and more useful...
class HALGenerator(Generator):
    def usage(self):
        import os

        print( """%(name)s - Generate source code for 'HAL' (Hardware Abstraction Layer) files from the HAL XML Model.

Usage:
 %(name)s  -t template-name [-Dname=value ...] [-o output-name] file [override]

 -t  sets the template used in generating the output
 -D  defines a value in the template
 -o  sets the /path/and/file to which we will write the output
 file  name of an XML file conforming to the HAL XML Model
 override  name of an XML file which will override attributes in the first XML file

 Note: override merges by "name" of peripheral and "id" of channel (according to the HAL model, post XML parsing)
       this means for example that you can change a GPIO pin from Anonymous to Public and add a name, but you can't set a name to use a different pin.
       override will set all fields of the overridden attribute to that of the override
       override will NOT merge individual fields of an attribute! This means you must re-specify ALL fields in the override file!
       override will add attributes if they aren't present in the original file

Example:
 %(name)s -t ../Templates/File.h.tmpl -o ../Generated/File.h ../SomeDirectory/HAL.xml ../SomeDirectory/HALOverrides.xml
""" % {'name': os.path.basename(sys.argv[0])})

def mergeChannels(ports, override):
    merged = ports
    for port in override:
        portNames = [port.name for port in ports]
        if port.name in portNames:
            if port.mask:
                del merged[portNames.index(port.name)]
            else:
                portIndex = portNames.index(port.name)
                for channel in port.channels:
                    channelIds = [channel.id for channel in ports[portIndex].channels]
                    if channel.mask and channel.id in channelIds:
                        del merged[portIndex].channels[channelIds.index(channel.id)]
                    else:
                        if channel.id in channelIds:
                            merged[portIndex].channels[channelIds.index(channel.id)] = channel
                        else:
                            merged[portIndex].channels.append(channel)
        elif not port.mask:
            merged.append(port)
    return merged

def mergePorts(ports, override):
    merged = ports
    for port in override:
        portNames = [port.name for port in merged]
        if port.name in portNames:
            if port.mask:
                del merged[portNames.index(port.name)]
            else:
                merged[portNames.index(port.name)] = port
        elif not port.mask:
            merged.append(port)
    return merged


def merge(doc, override):
    merged = doc
    merged.hal.description += ("\n/// Override: " + override.hal.description)
    merged.hal.AACs = mergeChannels(doc.hal.AACs, override.hal.AACs)
    merged.hal.ADCs = mergeChannels(doc.hal.ADCs, override.hal.ADCs)
    merged.hal.CANs = mergePorts(doc.hal.CANs, override.hal.CANs)
    merged.hal.Captures = mergeChannels(doc.hal.Captures, override.hal.Captures)
    merged.hal.ConstantCurrents = mergePorts(doc.hal.ConstantCurrents, override.hal.ConstantCurrents)
    merged.hal.DACs = mergeChannels(doc.hal.DACs, override.hal.DACs)
    merged.hal.GPIOs = mergeChannels(doc.hal.GPIOs, override.hal.GPIOs)
    merged.hal.I2Cs = mergeChannels(doc.hal.I2Cs, override.hal.I2Cs)
    merged.hal.NILs = mergePorts(doc.hal.NILs, override.hal.NILs)
    merged.hal.NVs = mergePorts(doc.hal.NVs, override.hal.NVs)
    merged.hal.Pipes = mergePorts(doc.hal.Pipes, override.hal.Pipes)
    merged.hal.Potentiometers = mergeChannels(doc.hal.Potentiometers, override.hal.Potentiometers)
    merged.hal.PWMs = mergeChannels(doc.hal.PWMs, override.hal.PWMs)
    merged.hal.PulseIns = mergeChannels(doc.hal.PulseIns, override.hal.PulseIns)
    merged.hal.PulseOuts = mergeChannels(doc.hal.PulseOuts, override.hal.PulseOuts)
    merged.hal.SPIs = mergePorts(doc.hal.SPIs, override.hal.SPIs)
    merged.hal.USARTS = mergePorts(doc.hal.USARTs, override.hal.USARTs)
    merged.hal.IMUs = mergePorts(doc.hal.IMUs, override.hal.IMUs)
    merged.hal.VRUs = mergePorts(doc.hal.VRUs, override.hal.VRUs)
    merged.hal.GPSs = mergePorts(doc.hal.GPSs, override.hal.GPSs)
    merged.hal.ExternalInterrupts = mergePorts(doc.hal.ExternalInterrupts, override.hal.ExternalInterrupts)
    merged.hal.Graphics = mergePorts(doc.hal.Graphics, override.hal.Graphics)
    merged.hal.Sockets = mergePorts(doc.hal.Sockets, override.hal.Sockets)
    merged.hal.Ethernets = mergePorts(doc.hal.Ethernets, override.hal.Ethernets)

    return merged

def main():
    generator = HALGenerator()
    args = generator.getopts()

    doc = HALModel.parse(args[0])
    if len(args) > 1:
        doc2 = HALModel.parse(args[1])
        doc = merge(doc, doc2)
    search = { 'doc': doc, 'model' : HALModel }
    generator.write(search)

if __name__ == '__main__':
    main()
