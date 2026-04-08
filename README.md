# Geant4 Bragg Curve Simulation for Alpha Particles

## Overview

This project simulates the energy loss of alpha particles in matter using Geant4. The simulation is used to study how stopping power depends on:

* Particle energy
* Atomic number (Z) of the material

The results can be compared with the Bethe formula for charged particle energy loss.

---

## Objective

* Study variation of stopping power with depth (Bragg curve)
* Analyze how energy loss changes with particle energy
* Compare different materials to observe Z dependence
* Relate simulation results with the Bethe formula

---

## What the Simulation Does

* Generates alpha particles (default: 5.49 MeV)
* Sends them into a material
* Divides the material into many thin slices
* Records energy deposited in each slice
* Computes stopping power (dE/dx)
* Stores results for analysis

---

## Geometry

* **World**: Air
* **Absorber (detector)**: Solid block of material
* **Slicing**:

  * The absorber is divided into 1000 slices along the z-axis
  * Each slice records local energy deposition

---

## Material Study (Z Dependence)

You can change the material to study atomic number effects:

* Aluminum (Z = 13)
* Silver (Z = 47)
* Gold (Z = 79)

Only one material should be active at a time.

---

## Physics

* Physics list: `FTFP_BERT`
* Particle: Alpha particle
* Energy: Adjustable (default 5.49 MeV)

The simulation models energy loss due to interactions with electrons in the material.

---

## Relation to Bethe Formula

The stopping power follows the Bethe formula:

* Energy loss increases with atomic number (Z)
* Energy loss depends on particle velocity
* A peak (Bragg peak) appears near the end of particle range

This simulation reproduces these trends numerically.

---

## How It Works

1. Alpha particle is generated at z = -1 cm
2. It enters the absorber material
3. Energy deposition is recorded in each slice
4. Total energy deposited per slice is accumulated
5. Stopping power (dE/dx) is calculated
6. Results are written to a file

---

## Output

The simulation generates:

```id="fileC"
bragg_correct.txt
```

Format:

```id="fileD"
Depth(um)    StoppingPower(MeV/um)
```

This data can be used to plot the Bragg curve and study energy/Z dependence.

---

## How to Run

### Build

```bash
mkdir build
cd build
cmake ..
cmake --build . --config Release
```

### Run

```bash
Release\exampleB1.exe
```

(Default: 100000 events)

---

## Key Components

* `PrimaryGeneratorAction` → Alpha particle source
* `DetectorConstruction` → Material and slicing
* `SteppingAction` → Energy deposition tracking
* `ActionInitialization` → Simulation setup

---

## Possible Extensions

* Plot Bragg curve and compare with theory
* Study effect of changing particle energy
* Perform quantitative comparison with Bethe equation
* Extend to other charged particles

---

## Author

Anamika Patel
Engineering Physics, IIT Roorkee
