#include <iostream>
#include <cmath>
#include <sstream>

using namespace std;

#include "CCoordinate.h"

const double PI = 4 * atan(1);

#define XMIN -1280  // valid coordinate range
#define XMAX 1280
#define YMIN -1024
#define YMAX 1024

ostream& operator <<(ostream& lop, CCoordinate const& rop)
{

	lop << "Kartesiche Koordinate(X/Y):	" << "(" << rop.getMX() << "/"
		<< rop.getMY() << ")" << endl;
	lop << "Polarkoordinate(Radius/Phi):	" << rop.getPolar() << endl;

	return lop;
}

// Constructor: uses (0, 0) if a value is out of range
CCoordinate::CCoordinate(double x, double y)
{
	if (x >= XMIN && x <= XMAX && y >= YMIN && y <= YMAX)
	{
		m_x = x;
		m_y = y;
	}
	else
	{
		m_x = 0;
		m_y = 0;
	}

}

// Sets x and y; a value out of range is rejected with an error message
void CCoordinate::set(double x, double y)
{
	if (x >= XMIN && x < XMAX)
	{
		m_x = x;
	}
	else
	{
		cout << "X Wert ungültig!!" << endl;
	}
	if (y >= YMIN && y < YMAX)
	{
		m_y = y;
	}
	else
	{
		cout << "Y Wert ungültig!!" << endl;
	}
}

// Returns the x value
double CCoordinate::getMX() const
{
	return m_x;
}

// Returns the y value
double CCoordinate::getMY() const
{
	return m_y;
}

// Sets the coordinate from polar values (angle in degrees)
void CCoordinate::setPolar(double radius, double phi)
{
	double x = 0., y = 0., angle = 0.;
	angle = phi * (PI / 180.0);  // degrees to radians
	x = radius * cos(angle);
	y = radius * sin(angle);
	set(x, y);
}

// Shifts the coordinate; set() checks the range
void CCoordinate::move(double x, double y)
{
	double move_x = 0., move_y = 0.;
	move_x = m_x + x;
	move_y = m_y + y;
	set(move_x, move_y);
}

// Returns the polar form (radius / angle in degrees) as a string
std::string CCoordinate::getPolar() const
{
	stringstream st;
	double radius = sqrt(m_x * m_x + m_y * m_y);
	double phi = atan2(m_y, m_x) * 180.0 / PI;
	st << "(" << radius << " / " << phi << ")";
	return st.str();
}

// Returns the distance to the origin
double CCoordinate::calculateAbs() const
{
	double abs = sqrt(pow(m_x, 2) + pow(m_y, 2));
	return abs;
}
// Returns the difference to another coordinate
CCoordinate CCoordinate::calculateDelta(const CCoordinate& other) const
{
	double xabs = m_x - other.m_x;
	double yabs = m_y - other.m_y;
	return CCoordinate(xabs, yabs);
}
// Returns the distance to another coordinate
double CCoordinate::calculateDistance(const CCoordinate& other) const
{
	double xabs = m_x - other.m_x;
	double yabs = m_y - other.m_y;
	double abs = sqrt(pow(xabs, 2) + pow(yabs, 2));
	return abs;
}
// Shifts the coordinate by a distance in a given direction (angle in degrees)
void CCoordinate::movePolar(double radius, double phi)
{
	double x = 0., y = 0., angle = 0.;
	angle = phi * (PI / 180.0);  // degrees to radians
	x = radius * cos(angle);
	y = radius * sin(angle);
	move(x, y);
}

double CCoordinate::calculatePhi() const
{
	double phi = atan2(m_y, m_x) * 180.0 / PI;
	return phi;
}
