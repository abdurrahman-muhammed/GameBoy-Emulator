#pragma once

#include <cstdint>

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

	uint16_t getAF() const
	{
		return ((m_registers.B << 8) | m_registers.C);
	}

	void setAF(uint16_t value)
	{
		m_registers.A = static_cast<uint8_t>(value >> 8);
		m_registers.F = static_cast<uint8_t>(value & 0xF0);
	}

	uint16_t getBC() const
	{
		return ((m_registers.B << 8) | m_registers.C);
	}

	void setBC(uint16_t value)
	{
		m_registers.B = static_cast<uint8_t>(value >> 8);
		m_registers.C = static_cast<uint8_t>(value);
	}

	uint16_t getDE() const
	{
		return ((m_registers.D << 8) | m_registers.E);
	}

	void setDE(uint16_t value)
	{
		m_registers.D = static_cast<uint8_t>(value >> 8);
		m_registers.E = static_cast<uint8_t>(value);
	}

	uint16_t getHL() const
	{
		return ((m_registers.H << 8) | m_registers.L);
	}

	void setHL(uint16_t value)
	{
		m_registers.H = static_cast<uint8_t>(value >> 8);
		m_registers.L = static_cast<uint8_t>(value);
	}

	bool getZeroFlag() const
	{
		if (m_registers.F & 0x80)
		{
			return true;
		}

		return false;
	}

	void setZeroFlag()
	{
		m_registers.F |= 0x80;
	}

	void clearZeroFlag()
	{
		m_registers.F &= ~0x80;
	}

	bool getFlag(Flag flag) const
	{
		return m_registers.F & static_cast<uint8_t>(flag) ? true : false;
	}

	void setFlag(Flag flag)
	{

	}

	void clearFlag(Flag flag)
	{

	}


private:
	Register m_registers;
};

