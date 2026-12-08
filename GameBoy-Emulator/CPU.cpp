#include "CPU.h"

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

uint8_t CPU::fetchByte()
{
	auto value = m_bus.read(m_registers.PC);
	m_registers.PC++;

	return value;
}
