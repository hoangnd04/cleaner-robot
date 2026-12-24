#include "CCleanerRobot.h"
#include <iostream>
#include <stdlib.h>
#include <string>

using namespace std;

// Tests rotating and moving
void testRobotBasic(void)
{
	World world;
	CCleanerRobot TestRoboter(0.4, 0.0);
	world.getKey();
	TestRoboter.setWorld(&world);
	TestRoboter.print();
	TestRoboter.rotate(-135.0);
	TestRoboter.move(1.0);
	TestRoboter.print();
	TestRoboter.rotate(45.0);
	TestRoboter.move(1.0);
	TestRoboter.print();
}
// Creates a 5 m x 5 m room with four walls
void createRoom(World* World)
{
	Room room;
	room.addWall(Wall(Point2D(-2.5, 2.5), Point2D(2.5, 2.5), 0.5));
	room.addWall(Wall(Point2D(2.5, 2.5), Point2D(2.5, -2.5), 0.5));
	room.addWall(Wall(Point2D(2.5, -2.5), Point2D(-2.5, -2.5), 0.5));
	room.addWall(Wall(Point2D(-2.5, -2.5), Point2D(-2.5, 2.5), 0.5));
	World->setRoom(room);
}

// Controls the robot with the keyboard: w, a, d, s (spot cleaning), e (exit)
void controlRobotWithKeys()
{
	World world;
	bool prgrmende = false;
	createRoom(&world);
	CCleanerRobot Robot1(0.5);
	Robot1.setWorld(&world);

	while (prgrmende != true)
	{
		string key = world.getKey();
		if (key == "e")
		{
			prgrmende = true;

		}
		else if (key == "w")
		{
			Robot1.move(1.0);
		}
		else if (key == "a")
		{
			Robot1.rotate(45.0);
		}
		else if (key == "d")
		{
			Robot1.rotate(-45.0);
		}
		else if (key == "s")
		{
			Robot1.calculateSpotCleaningPath(1.0);
			Robot1.driveSpotCleaningPath();
		}
	}
}
// Drives a triangle to test driveToPosition()
void testRobotTriangle()
{
	World world;
	createRoom(&world);
	world.getKey();
	CCleanerRobot Robot1(0.5);
	Robot1.setWorld(&world);
	CCoordinate C1(1.0, 0.0);
	CCoordinate C2(1.0, 1.0);
	CCoordinate C3(0.0, 0.0);
	Robot1.driveToPosition(C1);
	Robot1.driveToPosition(C2);
	Robot1.driveToPosition(C3);
	Robot1.print();
}
// Plans and drives a spot cleaning path
void testSpotCleaning()
{

	World world;
	//createRoom(&world);
	world.getKey();
	CCleanerRobot Robot1(0.5, 0.0);
	Robot1.setWorld(&world);
	Robot1.calculateSpotCleaningPath(2);

	Robot1.driveSpotCleaningPath();
}

int main(void)
{

	cout << "CleanerBot gestarted." << endl << endl;
	// Uncomment the function you want to run
	//testRobotBasic();
	//controlRobotWithKeys();
	//testRobotTriangle();
	testSpotCleaning();

	return 0;
}
