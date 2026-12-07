/*
 * NoHold - ignores the PSP HOLD switch completely.
 *
 * Derived from Hold+ v4.0 by Torch, which in turn is based on Booster's
 * SysCon hook sample. All Hold+ features (screen off, underclock, LEDs,
 * button passthrough, suspend protection, music-browser patch) were removed.
 * The only thing left: hook the SysCon controller packets (cmd 0x07 / 0x08)
 * and force the HOLD bit to "not pressed" before the firmware reads it.
 *
 * Kernel-mode PRX. UNTESTED on hardware - see notes when installing.
 */

#include <pspkernel.h>
#include "sysconhk.h"

PSP_MODULE_INFO("NoHold", 0x1000, 1, 0);
PSP_MAIN_THREAD_ATTR(0);

/*
 * Called from the SysCon "after receive" hook for every controller packet.
 *
 * The button dword in rx_data is ACTIVE LOW (bit cleared = pressed).
 * HOLD engaged  -> bit is 0.  Setting it to 1 makes the switch look released.
 */
void syscon_ctrl(sceSysconPacket *packet)
{
	u32 raw;

	/* only touch successful responses to the controller commands */
	if (packet->rx_response != 0x07 && packet->rx_response != 0x08)
	{
		return;
	}

	raw = syscon_get_dword(packet->rx_data);

	/* HOLD bit already set (= not held): nothing to do */
	if (raw & SYSCON_CTRL_HOLD)
	{
		return;
	}

	raw |= SYSCON_CTRL_HOLD;
	syscon_put_dword(packet->rx_data, raw);
	syscon_make_checksum(&packet->rx_sts);
}

/* Install the hook from its own thread, same pattern Hold+ uses. */
static int install_thread(SceSize args, void *argp)
{
	install_syscon_hook();
	sceKernelExitDeleteThread(0);
	return 0;
}

int module_start(SceSize args, void *argp)
{
	SceUID th = sceKernelCreateThread("nohold_install", install_thread, 0x12, 0x1000, 0, NULL);

	if (th >= 0)
	{
		sceKernelStartThread(th, args, argp);
	}

	return 0;
}

int module_stop(SceSize args, void *argp)
{
	uninstall_syscon_hook();
	return 0;
}
