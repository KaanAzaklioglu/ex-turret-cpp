// Copyright (c) FIRST and other WPILib contributors.
// Open Source Software; you can modify and/or share it under the terms of
// the WPILib BSD license file in the root directory of this project.

#include "Robot.h"

void Robot::TeleopPeriodic() {
  if (joystick_.GetTrigger()) {
    turret_.ReachGoal(constants::kSetpoint);
  } else {
    turret_.ReachGoal(0.0);
  }
}

#ifndef RUNNING_WPILIB_TESTS
int main() {
  return wpi::StartRobot<Robot>();
}
#endif
