# LVGL Dashboard on Zephyr Using native_sim

## Overview

This project implements a simple embedded dashboard UI for an e-bike style
display using:

- Zephyr RTOS
- LVGL graphics library
- native_sim target
- C language

The dashboard presents three live metrics on screen:

- Speed
- SOC (state of charge)
- Time

All values update automatically every second.

## Task Requirements Coverage

1. Initialize LVGL in a Zephyr application

   The application is built as a Zephyr app and uses LVGL widgets for all UI
   elements. Display initialization and blanking control are handled in
   the UI setup.

2. Show three fields (Speed, SOC, Time)

   The dashboard includes labels and gauge style elements for:

   - Speed (km/h)
   - SOC (%)
   - Time (HH:MM)

3. Update values every second

   A periodic LVGL timer updates values once per second.

4. Run on native_sim

   The app is built and executed on the native simulator target,
   including native_sim/native/64.

5. Keep code clean and modular

   The project is split into focused files:

   - src/main.c: app entry point and periodic update callback
   - src/ui.c: UI creation and styling
   - src/ui.h: UI function declarations
   - src/app.h: shared application data model
   - src/battery.c: battery icon asset

## Visual Design Notes

The dashboard includes extra UI polish as bonus scope:

- Circular speed gauge and arc based indicators
- Dynamic SOC color transitions (green, yellow, red)
- Battery icon recolor based on SOC
- Clean dark background with high contrast text

## Build and Run (native_sim)

From this project root:

```bash
west build -p always -b native_sim/native/64 .
west build -t run
```

If your setup uses the non-64 variant (not tested):

```bash
west build -p always -b native_sim .
west build -t run
```

## Expected Runtime Output

When running, the simulator window shows:

- Title labels for each metric
- Speed value changing over time
- SOC value changing over time
- Time updating every second

## Notes

Portions of this project documentation were generated with AI assistance.