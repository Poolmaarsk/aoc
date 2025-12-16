#include "MechanicalDecoySafe.hpp"
#include "common/Logger.hpp"

MechanicalDecoySafe::MechanicalDecoySafe(int dialSize, int initialDialPosition, int trackedPosition)
	: m_dialSize(dialSize),
	  m_trackedPosition(trackedPosition),
	  m_currentDialPosition(initialDialPosition),
	  m_landingCount(0)
{}

void MechanicalDecoySafe::turn(Rotation direction, int steps)
{
	switch (direction)
	{
	case Rotation::LEFT:
		m_currentDialPosition -= steps;
		if (m_currentDialPosition < 0)
		{
			m_currentDialPosition = (m_currentDialPosition + m_dialSize) % m_dialSize;
		}
		break;
	case Rotation::RIGHT:
		m_currentDialPosition = (m_currentDialPosition + steps) % m_dialSize;
		break;
	default:
		LOG_ERROR("Unknown rotation direction");
		break;
	}

	if (m_currentDialPosition == m_trackedPosition)
	{
		m_landingCount++;
	}
}

void MechanicalDecoySafe::turn(const RotationSequence& rotationSequence)
{
	for (const auto& [direction, distance] : rotationSequence)
	{
		turn(direction, distance);
	}
}

int MechanicalDecoySafe::landingCount()
{
	return m_landingCount;
}

void MechanicalDecoySafe::turn2(Rotation direction, int steps)
{
	// for (int i = 0; i < steps; ++i)
    // {
    //     if (direction == Rotation::LEFT)
    //     {
    //         m_currentDialPosition =
    //             (m_currentDialPosition + m_dialSize - 1) % m_dialSize;
    //     }
    //     else
    //     {
    //         m_currentDialPosition =
    //             (m_currentDialPosition + 1) % m_dialSize;
    //     }

    //     if (m_currentDialPosition == m_trackedPosition)
    //     {
    //         m_landingCount++;
    //     }
    // }

	// return;

	
    // The dial starts by pointing at 50.
    // The dial is rotated L68 to point at 82; during this rotation, it points at 0 once.
    // The dial is rotated L30 to point at 52.
    // The dial is rotated R48 to point at 0.
    // The dial is rotated L5 to point at 95.
    // The dial is rotated R60 to point at 55; during this rotation, it points at 0 once.
    // The dial is rotated L55 to point at 0.
    // The dial is rotated L1 to point at 99.
    // The dial is rotated L99 to point at 0.
    // The dial is rotated R14 to point at 14.
    // The dial is rotated L82 to point at 32; during this rotation, it points at 0 once.

	/*
	50
	L68 -> 50 - 68 = -18 + 100 = 82 +1
	L30 -> 82 - 30 = 52
	R48 -> 52 + 48 = 100 % 100 = 0 +1
	*/

	if (steps >= m_dialSize)
	{
		m_landingCount += steps / m_dialSize;
		steps = steps % m_dialSize;
	}

	switch (direction)
	{
	case Rotation::LEFT:
		m_currentDialPosition -= steps;
		if (m_currentDialPosition < 0)
		{
			m_currentDialPosition += m_dialSize;
			m_landingCount++;
		}
		break;
	case Rotation::RIGHT:
		m_currentDialPosition += steps;
		if (m_currentDialPosition >= m_dialSize)
		{
			m_currentDialPosition %= m_dialSize;
			m_landingCount++;
		}
		break;
	default:
		LOG_ERROR("Unknown rotation direction");
		break;
	}

	if (m_currentDialPosition == m_trackedPosition)
	{
		m_landingCount++;
	}
}

void MechanicalDecoySafe::turn2(const RotationSequence& rotationSequence)
{
	for (const auto& [direction, distance] : rotationSequence)
	{
		turn2(direction, distance);
	}
}
