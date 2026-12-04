# Hotdox76 v2 keymap (QMK)

Port of Oryx layout `JzaoO` (kweaver-keys) to the Hotdox76 v2. Edit `keyboards/hotdox76v2/keymaps/kweaver/keymap.c`.

## One-time setup (macOS)
    brew install qmk/qmk/qmk
    qmk setup -y
    qmk config user.overlay_dir="$HOME/dotfiles/keyboard/qmk_userspace"
    export PATH="/opt/homebrew/opt/avr-gcc@8/bin:$PATH"   # keg-only avr-gcc, add to your shell rc

Linux: `python3 -m pip install --user qmk && qmk setup -y`, then the same `qmk config` line.

## Build and flash (once per half)
Handedness is stored in EEPROM (`EE_HANDS`), so each half is flashed once with its own target:

    qmk flash -kb hotdox76v2 -km kweaver -bl dfu-split-left
    qmk flash -kb hotdox76v2 -km kweaver -bl dfu-split-right

When it says "Waiting for bootloader", plug in that half by itself and press its reset button
(or hold the top-left key while plugging in). Do the left command with the left half, then the right.
After the first flash, hold `;` + tap the top-right `-` key to enter the bootloader (QK_BOOT).
Later flashes keep handedness: use `-bl dfu-split-left` / `-bl dfu-split-right` again, or plain `qmk flash`.

Plug the USB cable into EITHER half; the half with USB becomes master (`SPLIT_USB_DETECT`).

## Lighting
Boots into the rainbow `RGB_MATRIX_CYCLE_LEFT_RIGHT` on both halves, even if an old solid colour is
saved in EEPROM. The colour keys only change hue/sat/val; `CLR_SOLID` returns to the rainbow.
