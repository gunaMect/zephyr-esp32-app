/*
 * SPDX-License-Identifier: Apache-2.0
 */

#include <zephyr/init.h>
#include <zephyr/devicetree.h>
#include <zephyr/sys/sys_io.h>
#include <zephyr/sys/printk-hooks.h>
#include <zephyr/sys/libc-hooks.h>

/* Clock, pin mux and baud rate are left as the bootloader configured them. */
#define LPUART_BASE DT_REG_ADDR(DT_CHOSEN(zephyr_console))
#define LPUART_STAT (LPUART_BASE + 0x14)
#define LPUART_CTRL (LPUART_BASE + 0x18)
#define LPUART_DATA (LPUART_BASE + 0x1C)

#define LPUART_STAT_TDRE BIT(23)
#define LPUART_CTRL_TE   BIT(19)

static void lpuart_put(uint8_t c)
{
	while (!(sys_read32(LPUART_STAT) & LPUART_STAT_TDRE)) {
	}

	sys_write32(c, LPUART_DATA);
}

static int avbc_uart_out(int c)
{
	if (c == '\n') {
		lpuart_put('\r');
	}

	lpuart_put((uint8_t)c);

	return c;
}

static int avbc_uart_console_init(void)
{
	sys_write32(sys_read32(LPUART_CTRL) | LPUART_CTRL_TE, LPUART_CTRL);

	__printk_hook_install(avbc_uart_out);
	__stdout_hook_install(avbc_uart_out);

	return 0;
}

SYS_INIT(avbc_uart_console_init, PRE_KERNEL_1, 0);
