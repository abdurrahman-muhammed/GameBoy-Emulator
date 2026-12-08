#include "Bus.h"

uint8_t Bus::read(uint16_t address) const
{
    return m_byteArray[address];
}

void Bus::write(uint16_t address, uint8_t value)
{
    m_byteArray[address] = value;
}
