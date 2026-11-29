/*
 * SPDX-License-Identifier: Apache-2.0
 */

#include <zephyr/kernel.h>

/*
 * Layout read by avbcontroller_bootloader (src/security_attrs.h) and the S32K3 boot ROM:
 *   0x0C  vector table of CM7_0, the bootloader takes the reset handler from its entry 1
 *   0x28  firmware version [rev, patch, minor, major]
 *   0x2C  image end address + signature length
 */
#define AVBC_IVT_MARKER   0x5AA55AA5U
#define AVBC_CM7_0_ENABLE 0x1U
#define AVBC_SIGNATURE_LEN 512

extern char _vector_start[];
extern char __avbc_image_end[];

struct avbc_boot_header {
	uint32_t marker;
	uint32_t boot_config;
	uint32_t reserved_0;
	const void *cm7_0_vector_table;
	uint32_t reserved_1;
	const void *cm7_1_vector_table;
	uint32_t reserved_2;
	uint32_t xrdc_config;
	uint32_t lifecycle_config;
	uint32_t reserved_3;
	uint32_t fw_version;
	uintptr_t image_size;
	uint8_t padding[0x100 - 0x30];
};

const struct avbc_boot_header avbc_boot_header __attribute__((section(".avbc_boot_header"), used)) = {
	.marker = AVBC_IVT_MARKER,
	.boot_config = AVBC_CM7_0_ENABLE,
	.cm7_0_vector_table = _vector_start,
	.fw_version = CONFIG_AVBC_APP_VERSION,
	.image_size = (uintptr_t)(__avbc_image_end + AVBC_SIGNATURE_LEN),
};
