NoHold

A tiny kernel plugin for the PSP that completely ignores the HOLD switch.

If your HOLD slider is worn or faulty and keeps locking your buttons in the middle of a game (the little key icon appears at the top right and your inputs stop working), NoHold stops the console from ever seeing the switch. The buttons keep working no matter what position the slider is in.

Confirmed working on a PSP-3000 running ARK-4.

What it does

The PSP reads its buttons, including the HOLD switch, from a controller packet sent by the SysCon chip. NoHold hooks that packet and sets the HOLD bit back to "not pressed" before the firmware reads it. Nothing else is changed.

It does not:

change the screen, brightness, CPU speed or LEDs
affect any other button or the power switch
touch the memory stick, the UMD drive or any game files
Requirements
A PSP with custom firmware that loads kernel plugins (tested with ARK-4)
Access to the memory card (USB cable or card reader)
Installation (ARK-4)
Copy nohold.prx to the seplugins folder at the root of the memory card (ms0:/seplugins/nohold.prx). Create the folder if it does not exist.
Boot into ARK's custom launcher, open its file manager, go to seplugins, select nohold.prx and press the accept button.
Choose where to load it (see the next section).
Restart the game or the PSP and flip the HOLD slider to test it.

You can also add it by hand to PLUGINS.TXT in the ARK folder on the memory card:

game, ms0:/seplugins/nohold.prx, on
GAME vs VSH (where it loads)
Setting	When it loads	Result
game	Every time a PSP game starts	HOLD is ignored in games. The XMB menu still uses HOLD normally.
vsh	When the XMB (main menu) starts	HOLD is ignored in the XMB only.
all	In games, the XMB and PS1 games	HOLD is ignored everywhere.

Recommended: start with game, since that is where accidental HOLD does the most damage. If it works for you and you also want HOLD ignored in the menus, switch to all:

all, ms0:/seplugins/nohold.prx, on
Disabling or removing it
Temporarily: hold START while the PSP boots, or while a game starts or exits, to turn plugins off for that run.
Permanently: use ARK's plugin manager (XMB or recovery menu) and set NoHold to disabled or remove it. You can also delete its line from PLUGINS.TXT.
Recovery menu: hold R while powering on the PSP.
Compatibility
Setup	Status
PSP-3000 with ARK-4	Works (tested)
Other PSP models (1000, 2000, Street)	Untested, may work
PSP Go	Untested
Other custom firmware (PRO, ME)	Untested. The code is based on Hold+, which was made for those CFWs, so it may work
Stock (non-modded) firmware	Not supported. It needs a kernel plugin loader

Known limits:

Do not run it with Hold+. Only one SysCon hook can be active at a time, so the two plugins conflict.
Pushing the HOLD slider does nothing, but the power direction still works. If the slider overshoots to the power side, the PSP can still go to sleep. Hold+'s protection for this was removed on purpose. For that, use PSP-KillSwitch (KillSwitchHold), which was tested on ARK-4.
The built-in force shut-down (holding the power switch for about 10 to 15 seconds) always works. No plugin can disable it.
If your slider is damaged, ignoring it in software does not repair it. A small physical stop in the HOLD direction or a replacement switch flex cable will still be needed if the switch also causes other trouble.
Building from source

The plugin is built from the Hold+ source files with the PSPDEV toolchain.

Take the Hold+ source repository (Makefile, import.S, exports.exp, sysconhk.h).
Replace main.c and sysconhk.c with the NoHold versions.
Remove -lpspsystemctrl_kernel from LIBS in the Makefile (NoHold does not use systemctrl).
Build with PSPDEV, for example: docker run --rm -v "$PWD:/src" -w /src ghcr.io/pspdev/pspdev make

A GitHub Actions workflow (.github/workflows/build.yml) that does this automatically is included.

Credits
Hold+ by Torch, the plugin this one is derived from
Booster, for the SysCon hook sample Hold+ is built on
crozone, for PSP-KillSwitch, a useful companion plugin
The ARK-4 team, for the custom firmware and plugin system

Check the original Hold+ release for its terms before redistributing this plugin.

Disclaimer

Use at your own risk. This is a kernel-mode plugin for a modified console. It has only been tested on one device.
