#ifndef CCLEANERROBOT_H_
#define CCLEANERROBOT_H_

#include "CCoordinate.h"
#include "cleanerbot/World.h"
#include "CRingBuffer.h"

class CCleanerRobot
{
private:
	CRingBuffer m_path;
	double m_diameter;  // in meters
	CCoordinate m_position;  // position in meters
	double m_direction;  // angle to the x-axis in degrees
	World* m_world;
	double getHeading() const;
public:
	CCleanerRobot(float diameter = 0.4, double direction = 0.0);
	virtual ~CCleanerRobot();
	void rotate(double angle);  // angle in degrees
	void move(double distance);  // distance in meters
	double getMX() const;
	double getMY() const;
	double getMDirection() const;
	void print() const;
	void setWorld(World* world);
	void driveToPosition(CCoordinate const& target);
	void calculateSpotCleaningPath(double size);
	void driveSpotCleaningPath();

};

#endif /* CCLEANERROBOT_H_ */
