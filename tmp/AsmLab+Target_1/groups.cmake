# groups.cmake

# group src
add_library(Group_src OBJECT
  "${SOLUTION_ROOT}/src/main.c"
)
target_include_directories(Group_src PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_INCLUDE_DIRECTORIES>
)
target_compile_definitions(Group_src PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_COMPILE_DEFINITIONS>
)
add_library(Group_src_ABSTRACTIONS INTERFACE)
target_link_libraries(Group_src_ABSTRACTIONS INTERFACE
  ${CONTEXT}_ABSTRACTIONS
)
target_compile_options(Group_src PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_COMPILE_OPTIONS>
)
target_link_libraries(Group_src PUBLIC
  Group_src_ABSTRACTIONS
)

# group drivers
add_library(Group_drivers OBJECT
  "${SOLUTION_ROOT}/drivers/adc.c"
  "${SOLUTION_ROOT}/drivers/comparator.c"
  "${SOLUTION_ROOT}/drivers/gpio.c"
  "${SOLUTION_ROOT}/drivers/i2c.c"
  "${SOLUTION_ROOT}/drivers/stm32f4xx_adc.c"
  "${SOLUTION_ROOT}/drivers/stm32f4xx_gpio.c"
  "${SOLUTION_ROOT}/drivers/stm32f4xx_i2c.c"
  "${SOLUTION_ROOT}/drivers/stm32f4xx_rcc.c"
  "${SOLUTION_ROOT}/drivers/stm32f4xx_usart.c"
  "${SOLUTION_ROOT}/drivers/timer.c"
  "${SOLUTION_ROOT}/drivers/uart.c"
)
target_include_directories(Group_drivers PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_INCLUDE_DIRECTORIES>
  "${SOLUTION_ROOT}/drivers"
)
target_compile_definitions(Group_drivers PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_COMPILE_DEFINITIONS>
)
add_library(Group_drivers_ABSTRACTIONS INTERFACE)
target_link_libraries(Group_drivers_ABSTRACTIONS INTERFACE
  ${CONTEXT}_ABSTRACTIONS
)
target_compile_options(Group_drivers PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_COMPILE_OPTIONS>
)
target_link_libraries(Group_drivers PUBLIC
  Group_drivers_ABSTRACTIONS
)

# group StringC
add_library(Group_StringC OBJECT
  "${SOLUTION_ROOT}/code_M1/stringC/src/string_c.c"
)
target_include_directories(Group_StringC PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_INCLUDE_DIRECTORIES>
)
target_compile_definitions(Group_StringC PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_COMPILE_DEFINITIONS>
)
add_library(Group_StringC_ABSTRACTIONS INTERFACE)
target_link_libraries(Group_StringC_ABSTRACTIONS INTERFACE
  ${CONTEXT}_ABSTRACTIONS
)
target_compile_options(Group_StringC PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_COMPILE_OPTIONS>
)
target_link_libraries(Group_StringC PUBLIC
  Group_StringC_ABSTRACTIONS
)
