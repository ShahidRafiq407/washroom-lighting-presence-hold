# Washroom Lighting with Presence Hold

An earlier automatic-lighting revision that uses ultrasonic entry detection and a PIR sensor to keep the light on while movement continues.

**Full build guide:** wiring, parts list, firmware notes and bench photos are in the [complete Washroom Lighting with Presence Hold guide on SMB Robotics](https://smbrobotic.com/robotics-build-guides/washroom-lighting-with-presence-hold/).

**Stage** · Firmware prototype

## System overview

```mermaid
flowchart TD
    n0["Ultrasonic entry and ambient light"] --> n1["Light activation logic"]
    n1["Light activation logic"] --> n2["PIR presence and idle timer"]
    n2["PIR presence and idle timer"] --> n3["Light relay"]
```

## Project notes

- The controller uses an idle timer after activity stops.
- The ambient-light input provides a daytime override.

## Components

| Component | Use | Verified model or detail |
| --- | --- | --- |
| Arduino-compatible controller | Lighting control | Exact board model not stated in v3 sketch |
| Ultrasonic distance module | Doorway detection | Trigger and echo interface |
| PIR sensor | Movement hold input | Digital input |
| Ambient light sensor | Daylight override | Digital input |
| Relay module | Light output control | Active-LOW firmware assignment |

## Pin assignments

| Board | Signal | Pin | Notes |
| --- | --- | --- | --- |
| Arduino (board unspecified) | Ultrasonic trigger | Digital 9 | Output |
| Arduino (board unspecified) | Ultrasonic echo | Digital 8 | Input |
| Arduino (board unspecified) | PIR movement sensor | Digital 3 | Input |
| Arduino (board unspecified) | Ambient light sensor | Digital 2 | Dark state is HIGH in firmware |
| Arduino (board unspecified) | Light relay control | Digital 7 | Active-LOW output |

## Setup and verification

1. Use an indicator or a low-voltage load to observe the relay output.
2. Simulate doorway entry in a dark test condition, then trigger the PIR input to verify the hold behavior.
3. Stop motion and verify timeout behavior. Repeat in a light condition to verify the daylight override.

## Configuration notes

- This earlier firmware revision uses a PIR hold input. The separate v4.1 revision uses an ultrasonic toggle instead.

## Source files

- [source/firmware/washroom_autolight_v3/washroom_autolight_v3.ino](source/firmware/washroom_autolight_v3/washroom_autolight_v3.ino)

## Release notes

- The public source is the original v3 sketch. It differs from v4.1 by holding the relay on in response to PIR movement.

## Built by SMB Robotics

This project was built and tested by [SMB Robotics](https://smbrobotic.com/), an engineering team in Pakistan. Browse more open builds in our [ESP32 project ideas we have actually built](https://smbrobotic.com/esp32-project-ideas/). Need a custom version? See our [custom robotics services](https://smbrobotic.com/custom-robotics-services/) and [custom PCB design services](https://smbrobotic.com/custom-pcb-design-services/).
