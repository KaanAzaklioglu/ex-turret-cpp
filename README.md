# Turret (C++)

Turret CAD: Codeblvd Turret (self-made), CC BY 4.0 (creativecommons.org/licenses/by/4.0/)

## Goal

Make a simulated turret turn to a goal angle and hold it. You write the control code in `Turret::ReachGoal`; a hidden grader drives it through several situations and gives you a score out of 100. All angles are in radians: 0 is straight ahead and a positive angle turns the turret counter-clockwise seen from above.

The new idea: the goal is a wrapped angle between -pi and pi, but your encoder is not wrapped, and the turret can turn a bit more than one full turn each way. Many goals can be reached two ways, one turn apart. Pick the physical angle that is inside the legal range and nearest where the turret is now.

## The real game

The replay CAD is a gear-driven turret from FRC 2022 RAPID REACT. Robots that year turned a shooter toward the Upper Hub (a ring 4 ft across, 8 ft 8 in up) while they drove, and fired Cargo: red or blue balls, 9.5 in across. The picture shows a segment of the Hub rim with its green vision tape, lowered so it fits, and one Cargo of each colour.

| Named heading | Goal | What you see on the CAD |
| ------------- | ---- | ----------------------- |
| Hub ahead | 0 rad | the shooter points at the rim |
| Hub to the left | a quarter turn (pi / 2 rad) | the shooter points to the left, seen from above |
| Hub behind | pi rad, which is also -pi rad | one heading with two physical angles: the wrapped goal this exercise is about |

## What is in this project

| Path | What it is |
| ---- | ---------- |
| `src/main/include/subsystems/Turret.h` | The class you finish. Two of the four numbered `TODO` markers are here (the members). |
| `src/main/cpp/subsystems/Turret.cpp` | The other two `TODO` markers (`ReachGoal`). The motor and encoder are members, so the destructor frees them for you. |
| `src/main/include/Constants.h` | Ports, legal angle range, the published feedforward numbers, and the numbers you tune. |
| `src/main/include/Robot.h`, `src/main/cpp/Robot.cpp` | Scaffolding robot (trigger turns the turret). The grader does not use it. |
| `src/test/cpp/TurretSmokeTest.cpp` | Four quick checks (Catch2) you can run any time. |
| `hints/` | Three hints, from a small nudge to a near-solution. |
| `CREDITS.md` | Where the CAD and the code come from. |

There is no physics model in this project. The simulated turret lives in the grader, so your code only talks to a motor and an encoder, like on a real robot.

## Data sheet

| Item | Value |
| ---- | ----- |
| Motor | one NEO |
| Gearing | 60 to 1 |
| Moment of inertia | 0.30 kg m^2 |
| Travel | -4.2 to 4.2 rad, with hard stops (more than one full turn in total) |
| Legal angles | -3.9 to 3.9 rad |
| Start | 0 rad (straight ahead) |
| Feedforward | kS 0, kG 0, kV 1.191, kA 0.0231 |
| Loop time | 20 ms |
| Motor | PWM channel 0 |
| Encoder | DIO channels 0 and 1 |

The turret spins about a vertical axis, so gravity does not pull on it and `kG` is zero. Past the legal range the cable is close to its stop.

## What is scored

Each item below is worth part of the 100 points. The grader tells you what it measured, never the limits it compares against.

- Reaches each goal, judged as a wrapped angle.
- Takes the short way round instead of a long detour.
- Stays inside both soft limits, away from the cable stop.
- Does not overshoot the goal.
- Settles in a reasonable time.
- Holds still without chatter in the motor command.
- Still works when the inertia, the gearing or the drive strength changes.
- Does not draw absurd current.

A score of 85 or more out of 100 is a green. If the turret never gets near the goal, the other checks are not scored, so start by making it move to the goal.

## How to run it

1. `./gradlew test` builds your code and runs the four smoke tests (release build only). On the starter exactly one is red and its message names the step to do next. Make that one green first. The very first C++ build downloads about 140 MB of WPILib files, so give it a minute.
2. `./gradlew grade` downloads the grader (once), runs your `Turret` through the scenarios and prints a score table with a short tip for every check that lost points. Run it as often as you like. Type the whole word `grade`: a shortened name such as `gr` is refused with a message.

The C++ grader is built for Linux: x86_64 (Codespaces and x86_64 dev containers) and, when the template lists it, arm64 (an arm64 Linux dev container, for example one built on an Apple-silicon Mac; the starter picks the right grader by itself). On any other kind of computer `./gradlew grade` stops with a message that says so.

The grade also writes two files under `build/codeblvd/`:

- `score.json`: the table in machine-readable form.
- `trace.json`: the recorded run of the practice scenario (angle, goal, velocity, voltage, current over time). The Codeblvd viewer plays it back (see "See your run" below).

A line per grade is added to `.codeblvd/history.jsonl` in this project so you can see your own progress. It stays on your computer.

## See your run

1. `./gradlew grade` writes `build/codeblvd/trace.json`.
2. Get the file. On your own computer it is already in the project folder. In a Codespace, open `build/codeblvd`, right-click `trace.json` in the Explorer and choose Download. If you do not see Download, open the file, copy all its text and use the paste box in step 3.
3. Open the Codeblvd site, open the Turret page and choose "Watch a run on the real CAD". Then choose the file or drop it on the page, or open "Paste the file text" and paste it.
4. The score shown there comes from your file and is not verified. The real score is the one `./gradlew grade` prints and `score.json` holds.

## Hints

Try on your own for ten minutes first. Then open `hints/hint-1.md`. Still stuck? `hint-2.md`, then `hint-3.md`. Each hint gives away more than the one before.

## A simplified model

This is a simplified simulation. A real robot also needs SysId to measure its feedforward numbers and tuning on the hardware: friction, backlash, an absolute encoder or a homing routine, cable drag and battery sag all add effects that this exercise leaves out.
