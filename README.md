<div align="center">
  <img src="assets/repository-banner.svg" width="100%" alt="KURA RoboCup Asia-Pacific 2025 competition robotics" />
  <br /><br />
  <a href="https://github.com/Hasan-Al-Hussein"><img src="https://img.shields.io/badge/ENGINEERING_PORTFOLIO-0F172A?style=for-the-badge&logo=github&logoColor=white" alt="Back to Hasan Al Hussein's engineering portfolio" /></a>
</div>

# KURA RoboCup Asia-Pacific 2025

> Humanoid robot football at ADNEC, Abu Dhabi. C++ behavior tuning, crabwalk adjustment, and set-piece positioning for Khalifa University Robotics Athletes.

![RoboCup](https://img.shields.io/badge/RoboCup-Asia--Pacific%202025-0f172a?style=for-the-badge)
![KURA](https://img.shields.io/badge/Team-KURA-2563eb?style=for-the-badge)
![C++](https://img.shields.io/badge/C%2B%2B-Robot%20Behavior-00599c?style=for-the-badge&logo=cplusplus&logoColor=white)
![Humanoid Soccer](https://img.shields.io/badge/Humanoid%20Soccer-KidSize%20%2B%20AdultSize-16a34a?style=for-the-badge)

<p align="center">
  <img src="assets/robot-tuning-adnec.png" alt="Robot tuning at ADNEC during RoboCup Asia-Pacific 2025" width="48%">
  <img src="assets/sideline-robot-calibration.png" alt="Sideline calibration with humanoid robot on the RoboCup field" width="48%">
</p>

## Overview

This repository documents my robotics work with **KURA - Khalifa University Robotics Athletes** during RoboCup Asia-Pacific 2025 in Abu Dhabi.

The competition was not only about robots playing football. It was a pressure test of robot behavior, field positioning, debugging discipline, and team resilience. We reached the finals in both the KidSize and AdultSize Humanoid leagues and finished second, turning months of code and testing into real match performance.

This is a **portfolio repository**, not a dump of the full team codebase. It highlights the parts I personally worked on and explains the behavior logic at a high level.

## My Contribution

I worked on robot motion and game behavior inside the brain/controller logic, especially:

| Area | What I Worked On | Why It Mattered |
| --- | --- | --- |
| Adjust behavior | Tuned the `Adjust` logic used when the robot approaches the ball. | Helped the robot align to the ball and goal more reliably before kicking. |
| Crabwalk behavior | Added side-shuffle conditions when the ball is near, in front, and offset to the side. | Reduced awkward over-rotation and allowed cleaner final approach. |
| Penalty-area straight mode | Avoided unnecessary crabwalk when the robot was aligned near goal. | Helped preserve direct shot opportunities. |
| Backup gate | Added logic for when the ball is behind the kicking axis. | Prevented bad touches caused by approaching from the wrong side. |
| Set-piece positioning | Worked on free kick, kickoff, corner kick, and goal-kick positioning logic. | Helped robots organize into useful roles before restarts. |

## Competition Context

<p align="center">
  <img src="assets/field-terminal-debugging.png" alt="Terminal debugging at the RoboCup field" width="48%">
  <img src="assets/booster-field-setup.png" alt="Field setup and robot testing with Booster humanoid robot" width="48%">
</p>

At the venue, every change had to survive the real world: uneven lighting, match pressure, network hiccups, robot stability, localization uncertainty, and time. The work was iterative:

1. Watch how the robot behaved on the field.
2. Identify the failure mode: wrong approach angle, bad final adjustment, unsafe spacing, or restart confusion.
3. Tune behavior logic in C++.
4. Test again under match-like pressure.
5. Repeat until the robot movement became more reliable.

## Technical Focus

### Adjust And Crabwalk Logic

The robot needed a more deliberate final approach to the ball. The behavior I worked on introduced gates for:

- whether the ball was known and visible,
- whether the ball was in front or behind the kick axis,
- whether the robot was near enough for a final adjustment,
- whether the ball was far enough to the side to justify crabwalking,
- whether the robot was in a direct shooting lane near the penalty area.

Representative snippet:

```cpp
if (ballBehind && xAlongKickAxis < -0.5) {
    return Backup;
}

if (inPenaltyArea && alignedWithGoal && ballInFront) {
    return PenaltyStraight;
}

if (ballInFront && nearBall && ballOnSide) {
    return Crabwalk;
}

return NormalAdjust;
```

See [snippets/adjust-crabwalk.cpp](snippets/adjust-crabwalk.cpp) for a condensed, portfolio-safe version of the logic.

### Set-Piece Positioning

I have also been working on set-piece behaviors for:

- free kick positioning,
- kickoff positioning,
- corner-kick direction and robot placement,
- goal-kick positioning.

The goal is to make restarts less chaotic by giving robots role-aware positions instead of letting every robot chase the same ball or occupy unsafe space.

Representative responsibilities:

```cpp
switch (tacticalSlotId) {
    case 2: return kickoffStrikerPosition;
    case 3: return wideLeftSupport;
    case 4: return wideRightSupport;
    case 5: return defensiveBackstop;
}
```

See [snippets/set-piece-positioning.cpp](snippets/set-piece-positioning.cpp) for the condensed version.

## Results

- RoboCup Asia-Pacific 2025, Abu Dhabi.
- KURA competed in Humanoid Soccer.
- Finals reached in both KidSize and AdultSize Humanoid leagues.
- Second place finish.
- Stronger robot behavior through repeated field testing, debugging, and match pressure.

<p align="center">
  <img src="assets/khalifa-university-team-feature.png" alt="Khalifa University RoboCup Asia-Pacific 2025 team feature" width="90%">
</p>

## What This Repository Includes

```text
assets/
  Competition and field photos used in this README.

snippets/
  adjust-crabwalk.cpp
  set-piece-positioning.cpp

README.md
  Project story, contribution summary, and technical explanation.
```

## What This Repository Does Not Include

To respect team code ownership and avoid publishing unnecessary competition source, this repository does **not** include:

- the full KURA codebase,
- ROS build artifacts,
- robot configuration dumps,
- logs,
- private team files,
- full behavior-tree implementation files.

Only condensed snippets related to my contribution are included.

## Skills Demonstrated

- C++ behavior logic for humanoid robots.
- Robot motion tuning under real field constraints.
- Behavior-tree style decision logic.
- Debugging under competition pressure.
- Team-based robotics development.
- Field testing and iteration.
- Translating match problems into code-level fixes.

## Reflection

RoboCup Asia-Pacific 2025 was a reminder that robotics is never just code. A movement that looks simple on the field can depend on localization, balance, perception, timing, communication, and one carefully tuned condition in a behavior tree.

The biggest lesson: reliable robot behavior is built through repeated failure, observation, and adjustment.

## Links

- GitHub profile: [Hasan-Al-Hussein](https://github.com/Hasan-Al-Hussein)
- Khalifa University: [kustar.ac.ae](https://www.ku.ac.ae/)
