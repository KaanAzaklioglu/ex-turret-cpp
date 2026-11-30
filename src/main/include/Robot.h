// Copyright (c) FIRST and other WPILib contributors.
// Open Source Software; you can modify and/or share it under the terms of
// the WPILib BSD license file in the root directory of this project.

#pragma once

#include "Constants.h"
#include "subsystems/Turret.h"
#include "wpi/driverstation/Joystick.hpp"
#include "wpi/framework/TimedRobot.hpp"

// Scaffolding robot: hold the trigger to turn the turret to the setpoint, release it to go back to zero.
// The grader does not use this class; it drives your Turret class directly.
class Robot : public wpi::TimedRobot {
 public:
  Robot() = default;

  void TeleopPeriodic() override;

 private:
  wpi::Joystick joystick_{constants::kJoystickPort};
  Turret turret_;
};
