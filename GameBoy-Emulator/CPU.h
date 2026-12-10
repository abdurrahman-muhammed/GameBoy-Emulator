#pragma once

#include <cstdint>
#include "Bus.h"

enum class Flag : uint8_t
{
	Zero = 0x80,
	Subtract = 0x40,
	HalfCarry = 0x20,
	Carry = 0x10
};

struct Register
{
	uint8_t A = 0;
	uint8_t F = 0;

	uint8_t B = 0;
	uint8_t C = 0;

	uint8_t D = 0;
	uint8_t E = 0;

	uint8_t H = 0;
	uint8_t L = 0;

	uint16_t PC = 0;
	uint16_t SP = 0;
};

class CPU
{
public:

	CPU(Bus& bus);

	uint16_t getAF() const;
	void setAF(uint16_t value);

	uint16_t getBC() const;
	void setBC(uint16_t value);

	uint16_t getDE() const;
	void setDE(uint16_t value);

	uint16_t getHL() const;
	void setHL(uint16_t value);

	bool getFlag(Flag flag) const;
	void setFlag(Flag flag);
	void clearFlag(Flag flag);

	void step();

private:

	uint8_t fetchByte();

	void increment(uint8_t& reg);
	void add(uint8_t value);

	Register m_registers;
	Bus& m_bus;
};

