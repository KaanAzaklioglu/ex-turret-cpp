// Copyright (c) FIRST and other WPILib contributors.
// Open Source Software; you can modify and/or share it under the terms of
// the WPILib BSD license file in the root directory of this project.

#pragma once

#include <numbers>

// Ports, limits and the numbers you tune. The physical turret (gearing, inertia, motor) is simulated by the grader,
// not by this project; its data sheet is in README.md. Plain doubles: radians, seconds, volts. Every angle in this
// project is in radians, with 0 pointing straight ahead and a positive angle turning the turret counter-clockwise seen
// from above. The encoder is not wrapped: it keeps counting past one full turn.
namespace constants {

inline constexpr int kMotorPort = 0;
inline constexpr int kEncoderAChannel = 0;
inline constexpr int kEncoderBChannel = 1;
inline constexpr int kJoystickPort = 0;

// Lowest legal angle, in radians. The cable stop is a little lower; stay above this.
inline constexpr double kMinAngle = -3.9;
// Highest legal angle, in radians. The cable stop is a little higher; stay below this.
inline constexpr double kMaxAngle = 3.9;

// Published feedforward numbers (they match the data sheet in README.md).
inline constexpr double kKs = 0.0;     // volts (V)
inline constexpr double kKg = 0.0;     // volts (V): the axis is vertical, so gravity does not matter
inline constexpr double kKv = 1.191;   // volts per radian per second (V/(rad/s))
inline constexpr double kKa = 0.0231;  // volts per radian per second squared (V/(rad/s^2))

// Numbers you are expected to tune.
inline constexpr double kKp = 6.0;  // volts per radian of error: how hard feedback pushes
inline constexpr double kKi = 0.0;  // volts per radian-second of accumulated error
inline constexpr double kKd = 0.0;  // volts per rad/s of error rate: damps the motion
inline constexpr double kMaxVelocity = 3.0;      // rad/s: top speed of the motion profile
inline constexpr double kMaxAcceleration = 8.0;  // rad/s^2: how quickly the profile speeds up

// Goal used by the scaffolding Robot class when the trigger is held, in radians.
inline constexpr double kSetpoint = 2.50;

inline constexpr int kEncoderPulsesPerRevolution = 4096;

// distance per pulse = (angle per revolution) / (pulses per revolution) = (2 * Pi) / ppr
// The encoder sits on the turret shaft, so one revolution of the encoder is one turn of the turret.
inline constexpr double kEncoderRadPerPulse = 2.0 * std::numbers::pi / kEncoderPulsesPerRevolution;

}  // namespace constants
