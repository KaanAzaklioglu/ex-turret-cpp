// Copyright (c) FIRST and other WPILib contributors.
// Open Source Software; you can modify and/or share it under the terms of
// the WPILib BSD license file in the root directory of this project.

#include <cmath>
#include <memory>

#include <catch2/catch_test_macros.hpp>

#include "Constants.h"
#include "Robot.h"
#include "subsystems/Turret.h"
#include "wpi/simulation/PWMMotorControllerSim.hpp"

// Visible smoke tests. They are a quick check before you ask for a score: the robot builds, the output is a
// real number, the hardware is released when the Turret is destroyed, and the motor is being driven.

TEST_CASE("robot constructs and is destroyed", "[smoke]") {
  auto robot = std::make_unique<Robot>();
  REQUIRE(robot != nullptr);
  robot.reset();
  SUCCEED();
}

TEST_CASE("output is finite for goal zero", "[smoke]") {
  Turret turret;
  turret.ReachGoal(0.0);
  const double throttle = wpi::sim::PWMMotorControllerSim(constants::kMotorPort).GetThrottle();
  INFO("The motor output must be a finite number.");
  REQUIRE(std::isfinite(throttle));
}

TEST_CASE("construct, destroy, construct again", "[smoke]") {
  // If the Turret keeps the motor or the encoder outside the class (a raw handle that is never freed), the
  // second construction fails because the port is still in use.
  auto first = std::make_unique<Turret>();
  first.reset();
  INFO("Building a second Turret failed: keep the motor and the encoder as members so they are freed with it.");
  std::unique_ptr<Turret> second;
  REQUIRE_NOTHROW(second = std::make_unique<Turret>());
}

TEST_CASE("motor is driven toward the goal", "[smoke]") {
  Turret turret;
  turret.ReachGoal(1.0);
  const double throttle = wpi::sim::PWMMotorControllerSim(constants::kMotorPort).GetThrottle();
  INFO("TODO 4: the motor is not being driven yet. Add the controller output and the feedforward and send the "
       "sum with motor_.SetVoltage(...).");
  REQUIRE(throttle > 0.0);
}
