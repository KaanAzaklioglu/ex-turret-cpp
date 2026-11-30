Read only after you tried for 10 minutes.

# Hint 2: the approach

The four TODO steps, with the WPILib classes to look up (they live in the `wpi::math` namespace):

1. Feedforward: build a `wpi::math::SimpleMotorFeedforward<wpi::units::radians>` from kKs, kKv and kKa. It answers "how many volts does this speed need if the model were perfect?" There is no gravity term for a vertical axis. The constructor takes typed values, not plain doubles. `wpi::units::volt_t{kKs}` makes a voltage from a double; for kV and kA look at the `kv_unit` and `ka_unit` names inside the class, for example `wpi::units::unit_t<wpi::math::SimpleMotorFeedforward<wpi::units::radians>::kv_unit>{kKv}`.
2. Feedback: build a `wpi::math::ProfiledPIDController<wpi::units::radians>` from kKp, kKi and kKd. Its last argument is a `wpi::math::TrapezoidProfile<wpi::units::radians>::Constraints` made from the maximum velocity and acceleration constants (`wpi::units::radians_per_second_t{...}` and `wpi::units::radians_per_second_squared_t{...}`). Do not call `EnableContinuousInput`. That would let the controller wrap the error around, and the turret would take the shortcut straight through the cable stop.
3. Physical target: `wpi::math::AngleModulus` wraps any angle into (-pi, pi]. Whole turns are 2 pi apart, so the angles that point the same way as the goal are the wrapped goal plus or minus a whole turn. Keep only the ones inside the legal range. If two are left, take the one nearer the current encoder angle.
4. Output: set the physical target as the goal of the controller (`SetGoal`), ask it for its output with the encoder angle (`Calculate`), ask the feedforward for its volts using the velocity of the controller's current profile setpoint (`GetSetpoint().velocity`), add the two and send the sum with `motor_.SetVoltage(...)`.

About `wpi::units`: WPILib C++ numbers carry their unit in the type, so you cannot pass radians where seconds are expected. `wpi::units::radian_t{x}` wraps a double `x`, and `.value()` gives the plain double back. The encoder's `GetDistance()` returns a plain double in radians (you set that with `SetDistancePerPulse`), so wrap it with `wpi::units::radian_t{...}` before giving it to the controller. `AngleModulus` takes and returns a `radian_t`.

After this works, tune kKp, kKd and the profile limits and watch the score table.
