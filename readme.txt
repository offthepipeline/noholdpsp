NoHold

PSP plugin that completely ignores the HOLD switch. Fixes a faulty slider that locks your buttons in the middle of a game.

Tested on a PSP-3000 with ARK-4. Other models and firmware are untested.

Install
Go to the root folder of the memory card and create a folder named seplugins (skip if it already exists). Copy nohold.prx into it (ms0:/seplugins/nohold.prx).
On the PSP, go to the main menu (XMB), open Extras, then Custom Launcher.
In the Custom Launcher, launch the plugin from there (select nohold.prx) and install it to VSH.
Restart the PSP.

Or add one line to PLUGINS.TXT instead:

vsh, ms0:/seplugins/nohold.prx, on
Disable

Hold START while booting to turn plugins off for that run, or remove it in ARK's plugin manager.

Notes
Don't use it together with Hold+.
Based on Hold+ by Torch (SysCon hook sample by Booster).
Use at your own risk.
