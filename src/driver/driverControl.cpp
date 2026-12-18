#include "driverControl.hpp"
#include "main.h"
#include "robot.hpp"

void driverControl()
{
	while (true)
	{

		// read controller
		int leftY = controller.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
		int rightX = controller.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X);

		// DRIVE CONTROL

		// controller sensitivity
		rightX = rightX * 0.7;

		// arcade drive: leftY controls forward/backward, rightX controls turning
		int leftPower = leftY + rightX;
		int rightPower = leftY - rightX;

		// move the motors
		leftMotors.move(leftPower);
		rightMotors.move(rightPower);

		// LIFT CONTROL

		if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_R1))
		{
			liftMotors.move(127);
		}
		else if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_L1) && liftMotors.get_position() > 0.0)
		{
			liftMotors.move(-127);
		}
		else
		{
			liftMotors.brake();
		}

		double targetPos = std::clamp(liftMotors.get_position() * 0.5, 0.0, 5.0);
		endAffector.move_absolute(targetPos, 100);

		// delay to save resources
		pros::delay(20);
	}
}