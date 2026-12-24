#include "CCleanerRobot.h"
#include <iostream>
#include <cmath>
#include <string>
#include "CCoordinate.h"

const double M_PIE = 4 * atan(1);

using namespace std;

// Constructor: sets the diameter (falls back to 0.5 m if invalid) and the start direction
CCleanerRobot::CCleanerRobot(float diameter, double direction)
	:
	m_path(50)
{
	if (diameter > 0)
	{
		m_diameter = diameter;

	}
	else
	{
		m_diameter = 0.5;
		cout << "Der eingegebene Durchmesser war ungültig!" << endl
			<< "Der Durchmesser Wurde auf " << m_diameter << " gesetzt."
			<< endl;
	}

	m_direction = direction;
	m_position = CCoordinate(0.0, 0.0);
	m_world = NULL;
}

CCleanerRobot::~CCleanerRobot()
{
	if (m_world != NULL) m_world->show(getMX(), getMY(), getHeading(), 0);
}

// Rotates the robot by the given angle in degrees (positive = counterclockwise)
void CCleanerRobot::rotate(double angle)
{

	m_direction += angle;
	if (m_world != NULL) m_world->show(getMX(), getMY(), getHeading(), m_diameter);
}

// Moves the robot along its current direction; range limits are checked by CCoordinate
void CCleanerRobot::move(double distance)
{
	m_position.movePolar(distance, m_direction);
	if (m_world != NULL) m_world->show(getMX(), getMY(), getHeading(), m_diameter);
}

// Returns the x position in meters
double CCleanerRobot::getMX() const
{
	return m_position.getMX();
}

// Returns the y position in meters
double CCleanerRobot::getMY() const
{
	return m_position.getMY();
}

// Returns the direction in degrees
double CCleanerRobot::getMDirection() const
{
	return m_direction;
}

// Prints position and direction
void CCleanerRobot::print() const
{
	cout << "Position:" << "(" << m_position.getMX() << "/"
		<< m_position.getMY() << ")" << "     " << "Richtung:"
		<< m_direction << "°" << endl;
}
// Connects the robot to a world and displays it there
void CCleanerRobot::setWorld(World* world)
{
	m_world = world;
	if (m_world != NULL) m_world->show(getMX(), getMY(), getHeading(), m_diameter);
}
// Converts the direction from degrees to radians
double CCleanerRobot::getHeading() const
{
	double rad = m_direction * (M_PIE / 180.0);
	return rad;
}

// Turns towards the target and drives there in a straight line
void CCleanerRobot::driveToPosition(const CCoordinate& target)
{
	CCoordinate delta = target.calculateDelta(m_position);  // vector from robot to target
	double targetPhi = delta.calculatePhi();  // direction of the target
	double deltaPhi = targetPhi - m_direction;  // rotation needed from the current direction
	rotate(deltaPhi);
	double distance = m_position.calculateDistance(target);  // straight-line distance to the target
	move(distance);
}

// Plans a zigzag path over a square (edge length 2 * size) around the robot
void CCleanerRobot::calculateSpotCleaningPath(double size)
{
	if (size <= m_diameter)
	{
		cout << "Fehler!" << endl << "Die eingegebene Größe ist ungültig!" << endl;
		return;
	}
	m_path.clear();
	int lanes = (int)(2 * size / m_diameter + 0.001);
	double top = getMY() + size;
	double bottom = getMY() - size;
	for (int i = 0; i <= lanes; i++)
	{
		double x = getMX() - size + i * m_diameter;
		// even lanes go down, odd lanes go up
		bool down = (i % 2 == 0);
		bool ok = m_path.put(CCoordinate(x, down ? top : bottom));
		ok = ok && m_path.put(CCoordinate(x, down ? bottom : top));
		if (!ok)
		{
			cout << "Fehler! Der Ringpuffer ist zu klein." << endl;
			m_path.clear();
			return;
		}
	}
}

// Drives along the planned path and returns to the start position
void CCleanerRobot::driveSpotCleaningPath()
{
	if (m_path.getFillLevel() == 0) {
		cout << "Fehler!" << endl << "Der Ring Puffer ist leer!" << endl;
		return;
	}
	double x = m_position.getMX();
	double y = m_position.getMY();
	CCoordinate start(x, y);
	CCoordinate dummy(x, y);

	while (m_path.get(dummy)) {
		driveToPosition(dummy);
	}
	driveToPosition(start);
}
