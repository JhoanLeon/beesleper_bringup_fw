# The following variables contains the files used by the different stages of the build process.
set(bringup_test_default_default_AVR_GCC_FILE_TYPE_assemble)
set_source_files_properties(${bringup_test_default_default_AVR_GCC_FILE_TYPE_assemble} PROPERTIES LANGUAGE ASM)

# For assembly files, add "." to the include path for each file so that .include with a relative path works
foreach(source_file ${bringup_test_default_default_AVR_GCC_FILE_TYPE_assemble})
        set_source_files_properties(${source_file} PROPERTIES INCLUDE_DIRECTORIES "$<PATH:NORMAL_PATH,$<PATH:REMOVE_FILENAME,${source_file}>>")
endforeach()

set(bringup_test_default_default_AVR_GCC_FILE_TYPE_assembleWithPreprocess)
set_source_files_properties(${bringup_test_default_default_AVR_GCC_FILE_TYPE_assembleWithPreprocess} PROPERTIES LANGUAGE ASM)

# For assembly files, add "." to the include path for each file so that .include with a relative path works
foreach(source_file ${bringup_test_default_default_AVR_GCC_FILE_TYPE_assembleWithPreprocess})
        set_source_files_properties(${source_file} PROPERTIES INCLUDE_DIRECTORIES "$<PATH:NORMAL_PATH,$<PATH:REMOVE_FILENAME,${source_file}>>")
endforeach()

set(bringup_test_default_default_AVR_GCC_FILE_TYPE_compile
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../bsp.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../../main.c")
set_source_files_properties(${bringup_test_default_default_AVR_GCC_FILE_TYPE_compile} PROPERTIES LANGUAGE C)
set(bringup_test_default_default_AVR_GCC_FILE_TYPE_compile_cpp)
set_source_files_properties(${bringup_test_default_default_AVR_GCC_FILE_TYPE_compile_cpp} PROPERTIES LANGUAGE CXX)
set(bringup_test_default_default_AVR_GCC_FILE_TYPE_link)
set(bringup_test_default_default_AVR_GCC_FILE_TYPE_objcopy_ihex)
set(bringup_test_default_default_AVR_GCC_FILE_TYPE_objcopy_eep)
set(bringup_test_default_default_AVR_GCC_FILE_TYPE_objcopy_lss)
set(bringup_test_default_default_AVR_GCC_FILE_TYPE_objcopy_srec)
set(bringup_test_default_default_AVR_GCC_FILE_TYPE_objcopy_sig)
set(bringup_test_default_default_AVR_GCC_FILE_TYPE_objcopy_memusage)
set(bringup_test_default_image_name "default.elf")
set(bringup_test_default_image_base_name "default")

# The output directory of the final image.
set(bringup_test_default_output_dir "${CMAKE_CURRENT_SOURCE_DIR}/../../../out/bringup_test")

# The full path to the final image.
set(bringup_test_default_full_path_to_image ${bringup_test_default_output_dir}/${bringup_test_default_image_name})

# Potential output file extensions
set(output_extensions
    .hex
    .lss
    .eep
    .srec
    .usersignatures)
list(TRANSFORM output_extensions PREPEND "${bringup_test_default_output_dir}/${bringup_test_default_image_base_name}")
