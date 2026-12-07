#include "main.h"
#include "pros/misc.h"
#include "robotConfigs.h" // Ensure this matches your config file name exactly


//-----------------------------------
// AUTONOMOUS ROUTINES / HELPER FUNCTIONS
//-----------------------------------


void normal_auton() {
    chassis.setPose(0, 0, 90);
    // Moves forward 
    chassis.moveToPoint(42.877, -0.201, 2000);
    // Start the intake beforehand
    intake.move_relative(127,90);
    // Turns and move toward the pin and keeps moving til its close to goal
    chassis.moveToPose(42.877, -27.578, 180,2000);
    // Stop the intake after the pin has been taken
    intake.move(0);
    // Turns to the right and move forward to align with another pin
    chassis.moveToPoint(19.124, -27.578, 2000);
    intake.move(127);
    // Turn left to face the pin and intake it
    chassis.moveToPoint(19.124, -39.053, 2000);
    intake.move(0);
    // Move back and place pin into goal
    chassis.moveToPoint(19.124, -25.565, 2000);
}

void safe_auton() {
    // This is a safe autonomous routine that does not move the robot
}



//-----------------------------------
// STARTUP / INITIALIZATION
//-----------------------------------
void initialize() {
    // 1. Start up the brain screen
    pros::lcd::initialize();
    pros::lcd::print(0, "Robot Initializing...");

    // 2. Set brake modes for the drivetrain
    left_motor_group.set_brake_mode(pros::E_MOTOR_BRAKE_BRAKE);
    right_motor_group.set_brake_mode(pros::E_MOTOR_BRAKE_BRAKE);
    intake.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
    cascade.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
    claw.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
    claw_wrist.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);

    // 3. Calibrate the Chassis (This automatically handles the IMU calibration)
    // Make sure the robot is completely still on the field when turning it on!
    chassis.calibrate(); 

    // 4. Create a background task to constantly print your live GPS coordinates
    pros::Task screen_task([&]() {
        while (true) {
            pros::lcd::print(1, "X: %.2f", chassis.getPose().x); 
            pros::lcd::print(2, "Y: %.2f", chassis.getPose().y); 
            pros::lcd::print(3, "Heading: %.2f", chassis.getPose().theta); 
            pros::delay(20);
        }
    });
}

//-----------------------------------
// AUTONOMOUS ROUTINE
//-----------------------------------
void autonomous() {

    //normal_auton(); // Call the normal autonomous routine
    normal_auton(); 
    
}

//-----------------------------------
// DRIVER MANUAL CONTROL
//-----------------------------------

int intake_power = 0;
int cascade_power = 0;
int wrist_power = 0;
int claw_power = 0;

void normal_manual() {
    // Read stick axes for Arcade Drive
        int power = master.get_analog(ANALOG_LEFT_Y);
        int steering = master.get_analog(ANALOG_RIGHT_X);
        int target_left_power = power + (steering/2);
        int target_right_power = power - (steering/2);
        int current_left_power = 0;
        int current_right_power =0;
    

        // Deadband calculations - eliminates joystick driftS
        if (abs(target_left_power) < 5) {
            target_left_power = 0;
        } 
        if (abs(target_right_power) < 5) {
            target_right_power = 0;
        }

        
        // Intake Controls
        if (master.get_digital(DIGITAL_R1)) intake_power = 127;
        else if (master.get_digital(DIGITAL_R2)) intake_power = -127;
        else intake_power = 0;

        // Cascade controls
        // cascade lifts up
        if (master.get_digital(DIGITAL_L1)) cascade_power = 127;

        // lower down
        else if (master.get_digital(DIGITAL_L2)) cascade_power = -127;
        else cascade_power = 0;

        // Claw (open or close) Controls

        // Open claw
        if (master.get_digital(DIGITAL_UP)) claw_power = 127;
        // Close claw
        else if (master.get_digital(DIGITAL_DOWN)) claw_power = -127;
        else claw_power = 0;

        // Claw wrist controls
        //Lower claw
        if (master.get_digital(DIGITAL_LEFT)) wrist_power = 127;
        //Raise claw
        else if (master.get_digital(DIGITAL_RIGHT)) wrist_power = -127;
        else wrist_power = 0;
        
        // Send power directly to your motor groups
        left_motor_group.move(target_left_power);
        right_motor_group.move(target_right_power);

        intake.move(intake_power);
        cascade.move(cascade_power);
        claw_wrist.move(wrist_power);
        claw.move(claw_power);
}


void opcontrol() {
    // Create a controller object so you can drive
  int current_left_power = 0;
    int current_right_power =0;
    
   while (true) {
       
        normal_manual();
        pros::delay(20); // Save CPU resources
    }
}


// These empty functions must exist so PROS doesn't throw errors
void disabled() {}
void competition_initialize() {}

