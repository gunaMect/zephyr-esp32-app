/*
 * SPDX-License-Identifier: Apache-2.0
 */

#include <zephyr/toolchain.h>
#include <zephyr/linker/sections.h>

_ASM_FILE_PROLOGUE

GTEXT(soc_early_reset_hook)

/*
 * Entered from the bootloader with its NVIC, SysTick and MPU setup still live and its
 * vector table in RAM. No stack is used here.
 */
SECTION_FUNC(TEXT, soc_early_reset_hook)
	cpsid	i

	ldr	r0, =0xE000E180		/* NVIC_ICER0 */
	mvn	r1, #0
	movs	r2, #8
nvic_clear_loop:
	str	r1, [r0]
	str	r1, [r0, #0x100]	/* NVIC_ICPR0 */
	adds	r0, r0, #4
	subs	r2, r2, #1
	bne	nvic_clear_loop

	movs	r1, #0
	ldr	r0, =0xE000E010		/* SYST_CSR */
	str	r1, [r0]
	ldr	r0, =0xE000ED94		/* MPU_CTRL */
	str	r1, [r0]
	ldr	r0, =0xE000ED04		/* ICSR: PENDSVCLR | PENDSTCLR */
	ldr	r1, =0x0A000000
	str	r1, [r0]

	dsb
	isb
	bx	lr
