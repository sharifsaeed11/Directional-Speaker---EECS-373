Created with ChatGPT by Andrew (11/22), updated with Claude (12/01)

# Configuring a UART TX Pin in ModusToolbox

Use these settings to configure a pin as the UART transmit (TX) output for `USIC0_CH0` on the XMC4700.

## Valid TX Pins

Only pins with a `USIC0_CH0 DOUT0` output can be used.

| Pin | LQFP-144 Pin | LQFP-100 Pin | LFBGA-196 Ball | Notes |
|---|---|---|---|---|
| P1.5 | 107 | 74 | F10 | Relax Kit USB virtual COM port TX |
| P1.7 | 115 | 82 | D10 | Labeled `CYBSP_MMC_DAT2` (SD card) on the Relax Kit |
| P5.1 | 83 | 57 | K8 | Used for the LCD screen |
| P8.7 | Not available | Not available | B4 | LFBGA-196 package only |

**Not valid:** P0.13 has no `USIC0_CH0` TX function.

This project uses the **XMC4700-F144 (LQFP-144)**, so choose P1.5, P1.7 or P5.1.

## 1. Configure the UART Peripheral

1. Open the **Peripherals** section in the Device Configurator.
2. Select **USIC0_CH0 | UART-1.0**.
3. Set **TXD** to a valid pin from the table above.

## 2. Configure the Selected Pin

1. Open the **Pins** section.
2. Select the same pin assigned to **TXD**.
3. Configure its properties as follows:

| Property | Setting |
|---|---|
| Pin Direction | Input/Output |
| Output Mode | Push Pull |
| Initial Output Level | Low |
| Driver Strength | Don't Care |
| Digital Input | `<unassigned>` |
| Digital Output | `USIC0_CH0 dout0 (CYBSP_DEBUG_UART) [USED]` |
| Store Config in Flash | Checked |

## 3. Set the UART Parameters

| Parameter | Setting |
|---|---|
| Baud Rate | 9600 |
| Word Length | 8 |
| Frame Length | 8 |
| Stop Bits | 1 |
| Parity Mode | No Parity |
| Start After Initialization | Checked |

## 4. Save and Program

1. Save with **File > Save**.
2. Build the project.
3. Program the board and press reset.

## 5. LCD Wiring (Newhaven Serial LCD)

- Connect the selected TX pin to the LCD **RX** pin.
- Connect the board and LCD **grounds**.
- Power the LCD with the voltage its datasheet requires (5 V for the NHD-0420D3Z).
- Do not apply 5 V to any XMC pin.

## Final Checklist

- [ ] `USIC0_CH0 | UART-1.0` is selected.
- [ ] **TXD** is assigned to a valid pin.
- [ ] The selected pin has all the settings listed above.
- [ ] Baud rate is **9600**, with 8 data bits, no parity and 1 stop bit.
- [ ] **Store Config in Flash** is checked.
- [ ] The configuration is saved and the board is programmed.

## Notes

- `printf()` output through `uart_printf.c` uses this same UART, so it also goes to the selected pin.
- Pin data is from the Infineon XMC4700/XMC4800 datasheet V1.3, Tables 10 and 12.