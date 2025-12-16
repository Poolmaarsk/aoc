#ifndef MECHANICALDECOYSAFE_HPP
#define MECHANICALDECOYSAFE_HPP

#include <vector>


enum class Rotation
{
	LEFT,
	RIGHT
};

using RotationSequence = std::vector<std::pair<Rotation, int>>;

class MechanicalDecoySafe {
public:
	MechanicalDecoySafe() = default;
	MechanicalDecoySafe(int dialSize, int initialDialPosition, int trackedPosition);
	void turn(Rotation direction, int steps);
	void turn(const RotationSequence& rotationSequence);
	int landingCount();

	// password method 0x434C49434B
	void turn2(Rotation direction, int steps);
	void turn2(const RotationSequence& rotationSequence);

private:
	int m_dialSize;
	int m_currentDialPosition;
	int m_trackedPosition;
	int m_landingCount;
};

#endif // MECHANICALDECOYSAFE_HPP
