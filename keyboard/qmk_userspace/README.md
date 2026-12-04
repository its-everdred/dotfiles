# Hotdox76 v2 keymap (QMK)

Port of Oryx layout `JzaoO` (kweaver-keys) to the Hotdox76 v2. Edit `keyboards/hotdox76v2/keymaps/kweaver/keymap.c`.

## One-time setup (macOS)
    brew install qmk/qmk/qmk
    qmk setup -y
    qmk config user.overlay_dir="$HOME/dotfiles/keyboard/qmk_userspace"

Linux: `python3 -m pip install --user qmk && qmk setup -y`, then the same `qmk config` line.

## Build and flash (do each half)
    qmk flash -kb hotdox76v2 -km kweaver

When it says "Waiting for bootloader", plug in one half by itself and press its reset button
(or hold the top-left key while plugging in). Repeat for the other half.
After the first flash, hold `;` + tap the top-right `-` key to enter the bootloader (QK_BOOT).

Plug the USB cable into the LEFT half for daily use.
