""" Provides definition of a CAN frame, the base class for all CAN frame classes.

@file   CANFrame.py
@date   05/04/2016

"""

class CANFrame:
    DataCapacity = 8;

    def __init__(self, identifier=0, data=[], DLC=0, timeStamp=0 ):
        # PENDING: sanity checks
        self.Identifier = identifier;
        self.Data = data
        self.DLC = DLC;
        self.TimeStamp = timeStamp;


if __name__ == "__main__":
    cf = CANFrame()
    print(cf.Data)
    cf = CANFrame(200, [5, 6, 7, 8], 4, 2020)
    print(cf.Data)
