#include "main.h"
#include "autonomous/autonomousControl.hpp"
#include "driver/driverControl.hpp"

/**
 * A callback function for LLEMU's center button.
 *
 * When this callback is fired, it will toggle line 2 of the LCD text between
 * "I was pressed!" and nothing.
 */
// git switch 'branch namne': switch to development branch
// git commit -a -m "name": commits all changes with message
// git checkout: moves back to main
// git push origin main: pushes everything to origin

pros::Controller controller(pros::E_CONTROLLER_MASTER);

pros::MotorGroup leftMotors({-11, -12}, pros::v5::MotorGears::green);
pros::MotorGroup rightMotors({19, 20}, pros::v5::MotorGears::green);

pros::MotorGroup liftMotors({0, 0}, pros::v5::MotorGears::red, pros::v5::MotorUnits::rotations); // ADD CONNECTION NUMBERS HERE
pros::Motor endAffector(0, pros::v5::MotorGears::red, pros::v5::MotorUnits::rotations);			 // ADD CONNECTION NUMBER HERE
pros::Motor scorer(0, pros::v5::MotorGears::green, pros::v5::MotorUnits::rotations);			 // ADD CONNECTION NUMBER HERE

/**
 * Runs initialization code. This occurs as soon as the program is started.
 *
 * All other competition modes are blocked by initialize; it is recommended
 * to keep execution time for this mode under a few seconds.
 */
void initialize()
{
	pros::lcd::initialize();
	pros::lcd::set_text(1, "42075D");

	liftMotors.set_brake_mode_all(pros::MotorBrake::hold);
	endAffector.set_brake_mode(pros::MotorBrake::hold);

	liftMotors.tare_position_all();
	endAffector.tare_position();
}

/**
 * Runs while the robot is in the disabled state of Field Management System or
 * the VEX Competition Switch, following either autonomous or opcontrol. When
 * the robot is enabled, this task will exit.
 */
void disabled() {}

/**
 * Runs after initialize(), and before autonomous when connected to the Field
 * Management System or the VEX Competition Switch. This is intended for
 * competition-specific initialization routines, such as an autonomous selector
 * on the LCD.
 *
 * This task will exit when the robot is enabled and autonomous or opcontrol
 * starts.
 */
void competition_initialize() {}

/**
 * Runs the user autonomous code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the autonomous
 * mode. Alternatively, this function may be called in initialize or opcontrol
 * for non-competition testing purposes.
 *
 * If the robot is disabled or communications is lost, the autonomous task
 * will be stopped. Re-enabling the robot will restart the task, not re-start it
 * from where it left off.
 */
void autonomous()
{
	autonomousControl();
}

/**
 * Runs the operator control code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the operator
 * control mode.
 *
 * If no competition control is connected, this function will run immediately
 * following initialize().
 *
 * If the robot is disabled or communications is lost, the
 * operator control task will be stopped. Re-enabling the robot will restart the
 * task, not resume it from where it left off.
 */
void opcontrol()
{
	driverControl();
}