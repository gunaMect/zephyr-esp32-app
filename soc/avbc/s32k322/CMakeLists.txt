# SPDX-License-Identifier: Apache-2.0

zephyr_library()

zephyr_library_sources(uart_console.c)
zephyr_library_sources_ifdef(CONFIG_XIP boot_header.c)
zephyr_library_sources_ifdef(CONFIG_SOC_EARLY_RESET_HOOK early_reset.S)

zephyr_include_directories(.)
zephyr_linker_sources(SECTIONS sections.ld)

set(SOC_LINKER_SCRIPT ${CMAKE_CURRENT_SOURCE_DIR}/linker.ld CACHE INTERNAL "")
