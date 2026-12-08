NoHold

PSP plugin that completely ignores the HOLD switch. Fixes a faulty slider that locks your buttons in the middle of a game.

Tested on a PSP-3000 with ARK-4. Other models and firmware are untested.

## Before you start (both methods)

Go to the root folder of the memory card and create a folder named `seplugins` (skip if it already exists). Copy `nohold.prx` into it, so the path is `ms0:/seplugins/nohold.prx`.

Then pick **one** of the two methods below.

## Method 1: Install from the PSP menu

Use this if your buttons still work.

1. On the PSP main menu (XMB), open **Extras**, then **Custom Launcher**.
2. In the Custom Launcher, launch the plugin from there (select `nohold.prx`) and install it to **VSH**.
3. Restart the PSP.

## Method 2: Install with a text file only

Use this if your console is stuck in HOLD and you can't reach the main menu. You only need a computer and the memory card.

1. On your computer, open a text editor (Notepad, TextEdit, etc.) and paste this single line:

   ```
   vsh, ms0:/seplugins/nohold.prx, on
   ```

2. Save the file as `PLUGINS.TXT` (all capitals, plain text, not `.txt.txt`) inside the `seplugins` folder on the memory card.
3. Put the memory card back in the PSP and turn it on. The plugin loads at startup.

If a `PLUGINS.TXT` already exists in that folder, don't replace it. Open it and add the line above on a new line.

## Turn it off

- **For one boot:** hold **START** while the PSP starts.
- **Permanently:** remove it in ARK's plugin manager, or delete its line from `PLUGINS.TXT`.

## Notes

- Don't use it together with Hold+.
- Based on Hold+ by Torch (SysCon hook sample by Booster).
- Use at your own risk.
