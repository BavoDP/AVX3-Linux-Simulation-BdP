/// The ESIU interfaces to various external systems, via CAN (NMEA A or B), or Ethernet (Modbus TCP).
/// Managers of these external systems can report the type of their interface by using this enum.
///

#pragma once

namespace AVX3
{
    enum class ExternalSystemInterface
    {
        None,
        CAN_NMEA_A,
        // PENDING: CAN_NMEA_B, if needed
        Ethernet
    };
}