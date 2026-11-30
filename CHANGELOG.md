# Changelog

All notable changes to this project are documented here. Releases correspond to Git tags where available.

## [v2.2.0](../../tree/v2.2.0)

Plugin version: **2.2.0**

- Added **Gatto2**, a 16-step gate sequencer with fixed gate lengths from 0 to 2 seconds per step.
  - Added clock, run, reset, step-count, gate, and end-of-cycle controls.
  - Added rotate-left and rotate-right context-menu actions.
  - Documented Gatto2 and added module artwork and a panel variant.
- Updated the Civciv fine-pitch default to 0 V.
- Refreshed module descriptions in the README.
- Updated the project screenshot.

## [v2.1.0](../../tree/v2.1.0) 

Plugin version: **2.1.0**

- Added the **Frisbee** 16-step trigger sequencer with an internal variable clock.
  - Each step knob controls how long that step takes, from 0 to 2 seconds.
  - Added sequence start and loop controls.
- Added an end-of-cycle (EOC) output to Clockode.
- Changed step timing display from conventional tempo notation to 16th-note timing.
- Updated step-knob labels to percentages and corrected their display values.
- Updated module documentation and panels.

## [v1.0.0](../../tree/v1.0.0)

Plugin version: **2.0.0**

- Initial tagged release of the four-module Sparrows collection:
  - **Clockode** — 16-step clock source with shiftable step timing.
  - **Gatto** — 16-step gate sequencer with variable gate length.
  - **Civciv** — 16-step CV sequencer with octave switches, quantization, and slide controls.
  - **Triggo** — compact 16-step trigger sequencer.
- Established the GPL-3.0-or-later license and VCV Rack 2.4.0 minimum version.
