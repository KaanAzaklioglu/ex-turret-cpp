Read only after you tried for 10 minutes.

Pseudo-code for ReachGoal. Plain steps, no gains: finding good values is your job.

1. Read the encoder angle (in radians). It is not wrapped.
2. Wrap the goal you were given into the range -pi to pi.
3. List the angles that point the same way: the wrapped goal, and the wrapped goal plus or minus one whole turn (2 pi).
4. Throw away every candidate that is below the lowest legal angle or above the highest one.
5. From what is left, pick the candidate closest to the encoder angle. (If nothing is left, clamp the wrapped goal into the legal range.)
6. Hand that physical target to the profiled controller, which has no continuous input.
7. Ask the controller for its feedback output at the encoder angle (wrap the angle in `wpi::units::radian_t`, and call `.value()` on a typed result when you need a plain double).
8. Read the velocity of the controller's profile setpoint and ask the feedforward for the volts for that velocity.
9. Add the feedback output and the feedforward volts and send the sum to the motor as a voltage (`SetVoltage` takes a `wpi::units::volt_t`).

Then tune: raise or lower the feedback gain and the profile limits one at a time and read the tips in the score table.
