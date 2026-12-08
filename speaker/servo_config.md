Created with Claude (12/08)

# Configuring a Servo PWM Output in ModusToolbox

[RDS3218 Datasheet](https://aifitlab.com/products/dsservo-rds3218-servo-motor)

Use these settings to drive a hobby servo (tested with the RDS3218) from `CCU40` slice `CC40` on the XMC4700.

## Valid PWM Pins

Only pins with a `CCU40 OUT0` output can be used.

| Pin | Alt Function | Notes |
|---|---|---|
| P0.15 | ALT3 | Used in this project |
| P1.3 | ALT3 | Alternative pin |

This project uses the **XMC4700-F144 (LQFP-144)** with **P0.15**.

## 1. Configure the CCU4 Peripheral

1. Open the **Peripherals** section in the Device Configurator.
2. Select **CCU40 | CC40** (slice 0).
3. Set the parameters as follows:

| Parameter | Setting |
|---|---|
| Timer Mode | Edge Aligned |
| Prescaler | 512 |
| Timer Period Value | 843 |
| Timer Compare Value | 422 (overwritten by `servo.c`) |
| Timer Initial Value | 0 |
| Output Passive Level | **High** |
| Start After Initialization | Checked |

The Timer Period Value sets the PWM rate. The Hz field, if shown, is calculated from it.

## 2. Configure the Selected Pin

1. Open the **Pins** section.
2. Select **P0.15**.
3. Configure its properties as follows:

| Property | Setting |
|---|---|
| Pin Direction | Input/Output |
| Output Mode | Push Pull |
| Initial Output Level | Low |
| Driver Strength | Don't Care |
| Digital Output | `CCU40 out0 [USED]` |
| Store Config in Flash | Checked |

## 3. Check the Timing

The CCU clock is 144 MHz (PLL 12 MHz x 24, sysclk div 2, CCU div 1).

| Value | Calculation | Result |
|---|---|---|
| Tick length | 512 / 144 MHz | 3.556 us |
| PWM period | (843 + 1) x 3.556 us | 3.0 ms (about 333 Hz) |
| Pulse width | compare x 3.556 us | 0.5 ms to 2.5 ms |

`servo.c` uses `compare = 141 + degrees / 180 * 562`, which gives 0.5 ms at 0 degrees, 1.5 ms at 90 degrees and 2.5 ms at 180 degrees. This assumes the passive level is **High**. With **Low** the pulse is inverted and the servo shakes or does not move correctly.

## 4. Save and Program

1. Save with **File > Save**.
2. Build the project.
3. Program the board and press reset.

## 5. Servo Wiring (RDS3218)

| Servo Wire | Connect To |
|---|---|
| Orange (S, signal) | P0.15 |
| Red (+) | External supply, 4.8 V to 6.8 V |
| Brown (-) | Supply ground **and** board GND |

- Do not power the servo from the board. Its stall current is up to 2.5 A.
- The board and the supply must share a common ground.
- Set the supply current limit above the servo's stall current (3 A is a safe choice).
- Optional: a 22 uF or larger capacitor across the servo power and ground helps with current surges.

## 6. Use It in Code

`servo.c` provides:

```c
void set_servo_degrees(XMC_CCU4_MODULE_t *module,
                       XMC_CCU4_SLICE_t *ccu4_slice,
                       const uint32_t shadow_transfer_mask,
                       float degrees);
```

Example call:

```c
set_servo_degrees(CCU40, CCU40_CC40, XMC_CCU4_SHADOW_TRANSFER_SLICE_0, 90.0);
```

`servo_ex()` steps the servo back and forth in a loop and is called from `main.c`.

## Final Checklist

- [ ] `CCU40 | CC40` is configured with prescaler **512** and period **843**.
- [ ] Output Passive Level is **High**.
- [ ] **P0.15** is set to `CCU40 out0` with push-pull output.
- [ ] **Store Config in Flash** is checked.
- [ ] The servo has its own supply with a common ground to the board.
- [ ] The configuration is saved and the board is programmed.

## Notes

- A 50 Hz period (Timer Period Value 5624) made the servo shake while holding position. About 333 Hz reduced the shaking a lot, so keep 843. Both servo datasheets list 50 Hz to 330 Hz as the supported range.
- A series resistor on the signal wire and extra capacitors on the power rails made very little difference in testing.
- Pin data is from the Infineon XMC4700/XMC4800 datasheet.
