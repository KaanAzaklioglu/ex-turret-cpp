// Copyright (c) FIRST and other WPILib contributors.
// Open Source Software; you can modify and/or share it under the terms of
// the WPILib BSD license file in the root directory of this project.

#include "subsystems/Turret.h"

#include "wpi/units/voltage.hpp"

Turret::Turret() {
  // The encoder reports radians: every pulse is a small part of one turn.
  encoder_.SetDistancePerPulse(constants::kEncoderRadPerPulse);
}

void Turret::ReachGoal([[maybe_unused]] double goalRad) {
  // TODO(3) Turn the wrapped goal into the physical target: the angle that points the same way (it may differ by
  //         whole turns) and lies between constants::kMinAngle and constants::kMaxAngle. When two such angles exist,
  //         take the one nearest the current encoder angle, so the turret takes the shorter way.

  // TODO(4) Ask your profiled controller for its output at the encoder angle, add the feedforward for the profile's
  //         current velocity, and send the sum to the motor with motor_.SetVoltage(...).

  // Placeholder so the project compiles: commands 0 volts until you finish the last step.
  motor_.SetVoltage(wpi::units::volt_t{0.0});
}
