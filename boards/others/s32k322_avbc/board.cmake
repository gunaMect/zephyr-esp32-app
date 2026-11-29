# SPDX-License-Identifier: Apache-2.0

board_runner_args(jlink "--device=S32K322" "--reset-after-load")
include(${ZEPHYR_BASE}/boards/common/jlink.board.cmake)

# The image already starts at the boot header (0x00422000), so the hex is application-only.
if(CONFIG_BUILD_OUTPUT_HEX)
  get_filename_component(_avbc_app_name ${APPLICATION_SOURCE_DIR} NAME)

  set_property(GLOBAL APPEND PROPERTY extra_post_build_commands
    COMMAND ${CMAKE_COMMAND} -E copy
      ${PROJECT_BINARY_DIR}/${KERNEL_HEX_NAME}
      ${PROJECT_BINARY_DIR}/${_avbc_app_name}_app.hex
  )
  set_property(GLOBAL APPEND PROPERTY extra_post_build_byproducts
    ${PROJECT_BINARY_DIR}/${_avbc_app_name}_app.hex
  )
endif()
