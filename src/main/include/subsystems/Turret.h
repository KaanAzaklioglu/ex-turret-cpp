// Copyright (c) FIRST and other WPILib contributors.
// Open Source Software; you can modify and/or share it under the terms of
// the WPILib BSD license file in the root directory of this project.

#pragma once

#include "Constants.h"
#include "wpi/drivers/motor/PWMSparkMax.hpp"
#include "wpi/hardware/rotation/Encoder.hpp"

// Turret subsystem. Your job: fill in the four TODO markers (two here, two in Turret.cpp) so the turret turns to a
// goal angle and holds it. Angles are in radians: 0 is straight ahead and a positive angle turns counter-clockwise
// seen from above. The goal you are given is a wrapped angle between -pi and pi, but the encoder is not wrapped, and
// the turret can turn a bit more than one full turn each way. So many goals can be reached two ways, one turn apart.
// Run ./gradlew test for a quick check, ./gradlew grade for a score.
class Turret {
 public:
  Turret();

  // Run the control loop for one 20 ms step: turn toward the goal and hold it. The grader calls this every step with
  // the current goal, a wrapped angle in radians in (-pi, pi] (0 is straight ahead).
  void ReachGoal(double goalRad);

 private:
  // TODO(1) Build a wpi::math::SimpleMotorFeedforward<wpi::units::radians> from the feedforward constants in
  //         Constants.h (kKs, kKv, kKa) and keep it as a member here. Include its header from wpi/math/controller/.
  //         (kKg is zero: the turret spins about a vertical axis, so gravity does not pull it.)

  // TODO(2) Build a wpi::math::ProfiledPIDController<wpi::units::radians> from kKp, kKi and kKd, with
  //         wpi::math::TrapezoidProfile<wpi::units::radians>::Constraints made from kMaxVelocity and
  //         kMaxAcceleration, and keep it as a member here. Do not turn on continuous input: the cable limits the
  //         turret, so it must not take the shortcut through the cable stop.

  // Hardware lives in members: the destructor of each one frees its port when the Turret is destroyed (nothing for
  // you to write). Order matters only for readability.
  wpi::Encoder encoder_{constants::kEncoderAChannel, constants::kEncoderBChannel};
  wpi::PWMSparkMax motor_{constants::kMotorPort};
};
