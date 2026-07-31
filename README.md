# Autonomous Sumo Robot

**TEJ200** school project: detect an opponent and push them out of a ring while staying inside the black boundary tape.

**Awards:** 2nd place (2024) — see `images/sumo-robot-2nd.png`

## How to run (from lab manual)

1. Ring with **white** interior and **black** outer tape  
2. Place this robot + opponent in the ring  
3. Power on and wait — robot searches, then charges when it sees a target  
4. If it hits black tape, it backs up / turns (edge recovery)

## Hardware

| Part | Role |
|------|------|
| Arduino | Controller |
| L298N | Motor driver |
| 2× gearbox motors | Drive |
| HC-SR04 (front) | Opponent ranging |
| IR sensors (down) | Black edge detect |
| LEDs | Light when opponent acquired |

## Firmware

`firmware/sumo_robot/sumo_robot.ino`

Calibrate before a match:
- `EDGE_THRESHOLD` — print IR values on white vs black in Serial Monitor  
- `OPPONENT_CM` — max attack range  
- `ATTACK_SPEED` / `SEARCH_SPEED`

## Docs

- `docs/TEJ200 Lab Report FEP.pdf` — user manual / behaviour description  

## Note

Behaviour reconstructed from the TEJ200 lab report + competition photo. If you still have the original `.ino`, drop it in `firmware/` and replace this sketch.
