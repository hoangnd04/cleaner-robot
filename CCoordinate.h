#ifndef CCOORDINATE_H_
#define CCOORDINATE_H_

#include <iostream>
#include <string>

class CCoordinate
{

	friend std::ostream& operator <<(std::ostream& lop, CCoordinate const& rop);

private:
	double m_x;
	double m_y;

public:
	CCoordinate(double x = 0.0, double y = 0.0);
	void set(double x, double y);
	double getMX() const;
	double getMY() const;
	void setPolar(double radius, double phi);
	void move(double x, double y);
	void movePolar(double radius, double phi);
	std::string getPolar() const;
	double calculateAbs() const;
	CCoordinate calculateDelta(const CCoordinate& other) const;
	double calculateDistance(const CCoordinate& other) const;
	double calculatePhi() const;
};

#endif
