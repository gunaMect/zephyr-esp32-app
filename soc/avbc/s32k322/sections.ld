/*
 * SPDX-License-Identifier: Apache-2.0
 */

#if defined(CONFIG_XIP)

.avbc_boot_header ORIGIN(IVT_HEADER) : ALIGN(4)
{
	KEEP(*(.avbc_boot_header*));
} > IVT_HEADER

/* End of the loaded image, same meaning as __ROM_ITCM_END in the AVBC linker scripts */
__avbc_image_end = __rom_region_start + _flash_used;

#endif
