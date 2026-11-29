/*
 * SPDX-License-Identifier: Apache-2.0
 */

#include <zephyr/devicetree.h>

#if defined(CONFIG_XIP)

/* Boot header (IVT) in front of the code partition, read by the AVBC bootloader */
MEMORY
{
	IVT_HEADER (r) : ORIGIN = (CONFIG_FLASH_BASE_ADDRESS + DT_REG_ADDR(DT_NODELABEL(ivt_header))),
			 LENGTH = DT_REG_SIZE(DT_NODELABEL(ivt_header))
}

#endif

#include <zephyr/arch/arm/cortex_m/scripts/linker.ld>
