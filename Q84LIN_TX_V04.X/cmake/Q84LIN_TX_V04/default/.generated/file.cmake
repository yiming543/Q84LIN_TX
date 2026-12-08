# The following variables contains the files used by the different stages of the build process.
set(Q84LIN_TX_V04_default_default_XC8_FILE_TYPE_assemble)
set_source_files_properties(${Q84LIN_TX_V04_default_default_XC8_FILE_TYPE_assemble} PROPERTIES LANGUAGE ASM)

# For assembly files, add "." to the include path for each file so that .include with a relative path works
foreach(source_file ${Q84LIN_TX_V04_default_default_XC8_FILE_TYPE_assemble})
        set_source_files_properties(${source_file} PROPERTIES INCLUDE_DIRECTORIES "$<PATH:NORMAL_PATH,$<PATH:REMOVE_FILENAME,${source_file}>>")
endforeach()

set(Q84LIN_TX_V04_default_default_XC8_FILE_TYPE_assemblePreprocess)
set_source_files_properties(${Q84LIN_TX_V04_default_default_XC8_FILE_TYPE_assemblePreprocess} PROPERTIES LANGUAGE ASM)

# For assembly files, add "." to the include path for each file so that .include with a relative path works
foreach(source_file ${Q84LIN_TX_V04_default_default_XC8_FILE_TYPE_assemblePreprocess})
        set_source_files_properties(${source_file} PROPERTIES INCLUDE_DIRECTORIES "$<PATH:NORMAL_PATH,$<PATH:REMOVE_FILENAME,${source_file}>>")
endforeach()

set(Q84LIN_TX_V04_default_default_XC8_FILE_TYPE_compile
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../BOARD.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../LED.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../SWITCH.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../Warning_ignored.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../lin_master_dma.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../main.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../mcc_generated_files/device_config.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../mcc_generated_files/dma1.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../mcc_generated_files/dma2.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../mcc_generated_files/interrupt_manager.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../mcc_generated_files/mcc.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../mcc_generated_files/pin_manager.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../mcc_generated_files/tmr0.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../mcc_generated_files/uart1.c")
set_source_files_properties(${Q84LIN_TX_V04_default_default_XC8_FILE_TYPE_compile} PROPERTIES LANGUAGE C)
set(Q84LIN_TX_V04_default_default_XC8_FILE_TYPE_link)
set(Q84LIN_TX_V04_default_default_XC8_FILE_TYPE_objcopy_lss)
set(Q84LIN_TX_V04_default_image_name "default.elf")
set(Q84LIN_TX_V04_default_image_base_name "default")

# The output directory of the final image.
set(Q84LIN_TX_V04_default_output_dir "${CMAKE_CURRENT_SOURCE_DIR}/../../../out/Q84LIN_TX_V04")

# The full path to the final image.
set(Q84LIN_TX_V04_default_full_path_to_image ${Q84LIN_TX_V04_default_output_dir}/${Q84LIN_TX_V04_default_image_name})

# Potential output file extensions
set(output_extensions
    .hex
    .hxl
    .mum
    .o
    .sdb
    .sym
    .cmf)
list(TRANSFORM output_extensions PREPEND "${Q84LIN_TX_V04_default_output_dir}/${Q84LIN_TX_V04_default_image_base_name}")
