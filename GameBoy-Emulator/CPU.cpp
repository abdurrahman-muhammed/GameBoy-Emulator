#include "CPU.h"
#include <stdexcept>

CPU::CPU(Bus& bus) : m_bus(bus)
{

}

uint16_t CPU::getAF() const
{
	return ((m_registers.A << 8) | m_registers.F);
}

void CPU::setAF(uint16_t value)
{
	m_registers.A = static_cast<uint8_t>(value >> 8);
	m_registers.F = static_cast<uint8_t>(value & 0xF0);
}

uint16_t CPU::getBC() const
{
	return ((m_registers.B << 8) | m_registers.C);
}

void CPU::setBC(uint16_t value)
{
	m_registers.B = static_cast<uint8_t>(value >> 8);
	m_registers.C = static_cast<uint8_t>(value);
}

uint16_t CPU::getDE() const
{
	return ((m_registers.D << 8) | m_registers.E);
}

void CPU::setDE(uint16_t value)
{
	m_registers.D = static_cast<uint8_t>(value >> 8);
	m_registers.E = static_cast<uint8_t>(value);
}

uint16_t CPU::getHL() const
{
	return ((m_registers.H << 8) | m_registers.L);
}

void CPU::setHL(uint16_t value)
{
	m_registers.H = static_cast<uint8_t>(value >> 8);
	m_registers.L = static_cast<uint8_t>(value);
}

bool CPU::getFlag(Flag flag) const
{
	return (m_registers.F & static_cast<uint8_t>(flag)) != 0;
}

void CPU::setFlag(Flag flag)
{
	m_registers.F |= static_cast<uint8_t>(flag);
}

void CPU::clearFlag(Flag flag)
{
	m_registers.F &= ~(static_cast<uint8_t>(flag));
}

void CPU::step()
{
	auto opcode = fetchByte();

	switch (opcode)
	{
	case 0x00:
		break;

	case 0x3E:
		m_registers.A = fetchByte();
		break;
	case 0x06:
		m_registers.B = fetchByte();
		break;

	case 0x04:
		increment(m_registers.B);
		break;
	case 0x0C:
		increment(m_registers.C);
		break;
	case 0x14:
		increment(m_registers.D);
		break;
	case 0x1C:
		increment(m_registers.E);
		break;
	case 0x24:
		increment(m_registers.H);
		break;
	case 0x2C:
		increment(m_registers.L);
		break;
	case 0x3C:
		increment(m_registers.A);
		break;

	case 0x80:
		add(m_registers.B);
		break;
	case 0x81:
		add(m_registers.C);
		break;
	case 0x82:
		add(m_registers.D);
		break;
	case 0x83:
		add(m_registers.E);
		break;
	case 0x84:
		add(m_registers.H);
		break;
	case 0x85:
		add(m_registers.L);
		break;
	case 0x87:
		add(m_registers.A);
		break;

	case 0x86:
		add(m_bus.read(getHL()));
		break;
	case 0xC6:
		add(fetchByte());
		break;

	case 0x34:
	{
		uint16_t address = getHL();
		uint8_t value = m_bus.read(address);

		increment(value);

		m_bus.write(address, value);
		break;
	}

	default:
		throw std::runtime_error("Unimplemented opcode");
	}
}

uint8_t CPU::fetchByte()
{
	auto value = m_bus.read(m_registers.PC);
	m_registers.PC++;

	return value;
}

void CPU::increment(uint8_t& reg)
{
	bool halfCarry = (reg & 0x0F) == 0x0F;

	reg++;

	if (reg == 0x00)
	{
		setFlag(Flag::Zero);
	}
	else
	{
		clearFlag(Flag::Zero);
	}

	clearFlag(Flag::Subtract);

	if (halfCarry)
	{
		setFlag(Flag::HalfCarry);
	}
	else
	{
		clearFlag(Flag::HalfCarry);
	}
}

void CPU::add(uint8_t value)
{
	uint16_t result = m_registers.A + value;

	if (result > 0xFF)
	{
		setFlag(Flag::Carry);
	}
	else
	{
		clearFlag(Flag::Carry);
	}

	auto lowerA = m_registers.A & 0x0F;
	auto lowerB = value & 0x0F;

	auto lowerResult = lowerA + lowerB;

	if (lowerResult > 0x0F)
	{
		setFlag(Flag::HalfCarry);
	}
	else
	{
		clearFlag(Flag::HalfCarry);
	}

	m_registers.A = static_cast<uint8_t>(result);

	if (m_registers.A == 0x00)
	{
		setFlag(Flag::Zero);
	}
	else
	{
		clearFlag(Flag::Zero);
	}

	clearFlag(Flag::Subtract);
}
