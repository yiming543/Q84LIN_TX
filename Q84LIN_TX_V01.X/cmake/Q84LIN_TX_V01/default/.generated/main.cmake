include("${CMAKE_CURRENT_LIST_DIR}/rule.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/file.cmake")

set(Q84LIN_TX_V01_default_library_list )

set(OUTPUT_SUFFIX elf)
# Handle files with suffix (s|as|asm|AS|ASM|As|aS|Asm), for group default-XC8
if(Q84LIN_TX_V01_default_default_XC8_FILE_TYPE_assemble)
add_library(Q84LIN_TX_V01_default_default_XC8_assemble OBJECT ${Q84LIN_TX_V01_default_default_XC8_FILE_TYPE_assemble})
    Q84LIN_TX_V01_default_default_XC8_assemble_rule(Q84LIN_TX_V01_default_default_XC8_assemble)
    list(APPEND Q84LIN_TX_V01_default_library_list "$<TARGET_OBJECTS:Q84LIN_TX_V01_default_default_XC8_assemble>")

endif()

# Handle files with suffix S, for group default-XC8
if(Q84LIN_TX_V01_default_default_XC8_FILE_TYPE_assemblePreprocess)
add_library(Q84LIN_TX_V01_default_default_XC8_assemblePreprocess OBJECT ${Q84LIN_TX_V01_default_default_XC8_FILE_TYPE_assemblePreprocess})
    Q84LIN_TX_V01_default_default_XC8_assemblePreprocess_rule(Q84LIN_TX_V01_default_default_XC8_assemblePreprocess)
    list(APPEND Q84LIN_TX_V01_default_library_list "$<TARGET_OBJECTS:Q84LIN_TX_V01_default_default_XC8_assemblePreprocess>")

endif()

# Handle files with suffix [cC], for group default-XC8
if(Q84LIN_TX_V01_default_default_XC8_FILE_TYPE_compile)
add_library(Q84LIN_TX_V01_default_default_XC8_compile OBJECT ${Q84LIN_TX_V01_default_default_XC8_FILE_TYPE_compile})
    Q84LIN_TX_V01_default_default_XC8_compile_rule(Q84LIN_TX_V01_default_default_XC8_compile)
    list(APPEND Q84LIN_TX_V01_default_library_list "$<TARGET_OBJECTS:Q84LIN_TX_V01_default_default_XC8_compile>")

endif()

# Handle files with suffix elf, for group default-XC8
if(Q84LIN_TX_V01_default_default_XC8_FILE_TYPE_objcopy_lss)
add_library(Q84LIN_TX_V01_default_default_XC8_objcopy_lss OBJECT ${Q84LIN_TX_V01_default_default_XC8_FILE_TYPE_objcopy_lss})
    Q84LIN_TX_V01_default_default_XC8_objcopy_lss_rule(Q84LIN_TX_V01_default_default_XC8_objcopy_lss)
    list(APPEND Q84LIN_TX_V01_default_library_list "$<TARGET_OBJECTS:Q84LIN_TX_V01_default_default_XC8_objcopy_lss>")

endif()


# Main target for this project
add_executable(Q84LIN_TX_V01_default_image_kjs5lYaC ${Q84LIN_TX_V01_default_library_list})

set_target_properties(Q84LIN_TX_V01_default_image_kjs5lYaC PROPERTIES
    OUTPUT_NAME "default"
    SUFFIX ".elf"
    ADDITIONAL_CLEAN_FILES "${output_extensions}"
    RUNTIME_OUTPUT_DIRECTORY "${Q84LIN_TX_V01_default_output_dir}")
target_link_libraries(Q84LIN_TX_V01_default_image_kjs5lYaC PRIVATE ${Q84LIN_TX_V01_default_default_XC8_FILE_TYPE_link})
# Add the link options from the rule file.
Q84LIN_TX_V01_default_link_rule( Q84LIN_TX_V01_default_image_kjs5lYaC)


#Add objcopy steps
Q84LIN_TX_V01_default_objcopy_lss_rule(Q84LIN_TX_V01_default_image_kjs5lYaC)

