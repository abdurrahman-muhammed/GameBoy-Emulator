#pragma once

#include <cstdint>
#include <cstddef>

class Bus
{
public:

	uint8_t read(uint16_t address) const;
	void write(uint16_t address, uint8_t value);

private:
	uint8_t m_byteArray[65536]{};
};

