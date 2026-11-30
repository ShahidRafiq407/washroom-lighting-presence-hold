# Washroom Lighting with Presence Hold

An earlier automatic-lighting revision that uses ultrasonic entry detection and a PIR sensor to keep the light on while movement continues.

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
