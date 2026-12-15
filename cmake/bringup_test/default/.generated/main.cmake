include("${CMAKE_CURRENT_LIST_DIR}/rule.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/file.cmake")

set(bringup_test_default_library_list )

set(OUTPUT_SUFFIX elf)
# Handle files with suffix s, for group default-AVR-GCC
if(bringup_test_default_default_AVR_GCC_FILE_TYPE_assemble)
add_library(bringup_test_default_default_AVR_GCC_assemble OBJECT ${bringup_test_default_default_AVR_GCC_FILE_TYPE_assemble})
    bringup_test_default_default_AVR_GCC_assemble_rule(bringup_test_default_default_AVR_GCC_assemble)
    list(APPEND bringup_test_default_library_list "$<TARGET_OBJECTS:bringup_test_default_default_AVR_GCC_assemble>")

endif()

# Handle files with suffix S, for group default-AVR-GCC
if(bringup_test_default_default_AVR_GCC_FILE_TYPE_assembleWithPreprocess)
add_library(bringup_test_default_default_AVR_GCC_assembleWithPreprocess OBJECT ${bringup_test_default_default_AVR_GCC_FILE_TYPE_assembleWithPreprocess})
    bringup_test_default_default_AVR_GCC_assembleWithPreprocess_rule(bringup_test_default_default_AVR_GCC_assembleWithPreprocess)
    list(APPEND bringup_test_default_library_list "$<TARGET_OBJECTS:bringup_test_default_default_AVR_GCC_assembleWithPreprocess>")

endif()

# Handle files with suffix [cC], for group default-AVR-GCC
if(bringup_test_default_default_AVR_GCC_FILE_TYPE_compile)
add_library(bringup_test_default_default_AVR_GCC_compile OBJECT ${bringup_test_default_default_AVR_GCC_FILE_TYPE_compile})
    bringup_test_default_default_AVR_GCC_compile_rule(bringup_test_default_default_AVR_GCC_compile)
    list(APPEND bringup_test_default_library_list "$<TARGET_OBJECTS:bringup_test_default_default_AVR_GCC_compile>")

endif()

# Handle files with suffix cpp, for group default-AVR-GCC
if(bringup_test_default_default_AVR_GCC_FILE_TYPE_compile_cpp)
add_library(bringup_test_default_default_AVR_GCC_compile_cpp OBJECT ${bringup_test_default_default_AVR_GCC_FILE_TYPE_compile_cpp})
    bringup_test_default_default_AVR_GCC_compile_cpp_rule(bringup_test_default_default_AVR_GCC_compile_cpp)
    list(APPEND bringup_test_default_library_list "$<TARGET_OBJECTS:bringup_test_default_default_AVR_GCC_compile_cpp>")

endif()

# Handle files with suffix elf, for group default-AVR-GCC
if(bringup_test_default_default_AVR_GCC_FILE_TYPE_objcopy_ihex)
add_library(bringup_test_default_default_AVR_GCC_objcopy_ihex OBJECT ${bringup_test_default_default_AVR_GCC_FILE_TYPE_objcopy_ihex})
    bringup_test_default_default_AVR_GCC_objcopy_ihex_rule(bringup_test_default_default_AVR_GCC_objcopy_ihex)
    list(APPEND bringup_test_default_library_list "$<TARGET_OBJECTS:bringup_test_default_default_AVR_GCC_objcopy_ihex>")

endif()

# Handle files with suffix elf, for group default-AVR-GCC
if(bringup_test_default_default_AVR_GCC_FILE_TYPE_objcopy_eep)
add_library(bringup_test_default_default_AVR_GCC_objcopy_eep OBJECT ${bringup_test_default_default_AVR_GCC_FILE_TYPE_objcopy_eep})
    bringup_test_default_default_AVR_GCC_objcopy_eep_rule(bringup_test_default_default_AVR_GCC_objcopy_eep)
    list(APPEND bringup_test_default_library_list "$<TARGET_OBJECTS:bringup_test_default_default_AVR_GCC_objcopy_eep>")

endif()

# Handle files with suffix elf, for group default-AVR-GCC
if(bringup_test_default_default_AVR_GCC_FILE_TYPE_objcopy_lss)
add_library(bringup_test_default_default_AVR_GCC_objcopy_lss OBJECT ${bringup_test_default_default_AVR_GCC_FILE_TYPE_objcopy_lss})
    bringup_test_default_default_AVR_GCC_objcopy_lss_rule(bringup_test_default_default_AVR_GCC_objcopy_lss)
    list(APPEND bringup_test_default_library_list "$<TARGET_OBJECTS:bringup_test_default_default_AVR_GCC_objcopy_lss>")

endif()

# Handle files with suffix elf, for group default-AVR-GCC
if(bringup_test_default_default_AVR_GCC_FILE_TYPE_objcopy_srec)
add_library(bringup_test_default_default_AVR_GCC_objcopy_srec OBJECT ${bringup_test_default_default_AVR_GCC_FILE_TYPE_objcopy_srec})
    bringup_test_default_default_AVR_GCC_objcopy_srec_rule(bringup_test_default_default_AVR_GCC_objcopy_srec)
    list(APPEND bringup_test_default_library_list "$<TARGET_OBJECTS:bringup_test_default_default_AVR_GCC_objcopy_srec>")

endif()

# Handle files with suffix elf, for group default-AVR-GCC
if(bringup_test_default_default_AVR_GCC_FILE_TYPE_objcopy_sig)
add_library(bringup_test_default_default_AVR_GCC_objcopy_sig OBJECT ${bringup_test_default_default_AVR_GCC_FILE_TYPE_objcopy_sig})
    bringup_test_default_default_AVR_GCC_objcopy_sig_rule(bringup_test_default_default_AVR_GCC_objcopy_sig)
    list(APPEND bringup_test_default_library_list "$<TARGET_OBJECTS:bringup_test_default_default_AVR_GCC_objcopy_sig>")

endif()

# Handle files with suffix elf, for group default-AVR-GCC
if(bringup_test_default_default_AVR_GCC_FILE_TYPE_objcopy_memusage)
add_library(bringup_test_default_default_AVR_GCC_objcopy_memusage OBJECT ${bringup_test_default_default_AVR_GCC_FILE_TYPE_objcopy_memusage})
    bringup_test_default_default_AVR_GCC_objcopy_memusage_rule(bringup_test_default_default_AVR_GCC_objcopy_memusage)
    list(APPEND bringup_test_default_library_list "$<TARGET_OBJECTS:bringup_test_default_default_AVR_GCC_objcopy_memusage>")

endif()


# Main target for this project
add_executable(bringup_test_default_image_w9sw2eeA ${bringup_test_default_library_list})

set_target_properties(bringup_test_default_image_w9sw2eeA PROPERTIES
    OUTPUT_NAME "default"
    SUFFIX ".elf"
    ADDITIONAL_CLEAN_FILES "${output_extensions}"
    RUNTIME_OUTPUT_DIRECTORY "${bringup_test_default_output_dir}")
target_link_libraries(bringup_test_default_image_w9sw2eeA PRIVATE ${bringup_test_default_default_AVR_GCC_FILE_TYPE_link})
# Add the link options from the rule file.
bringup_test_default_link_rule( bringup_test_default_image_w9sw2eeA)


#Add objcopy steps
bringup_test_default_objcopy_ihex_rule(bringup_test_default_image_w9sw2eeA)
bringup_test_default_objcopy_eep_rule(bringup_test_default_image_w9sw2eeA)
bringup_test_default_objcopy_lss_rule(bringup_test_default_image_w9sw2eeA)
bringup_test_default_objcopy_srec_rule(bringup_test_default_image_w9sw2eeA)
bringup_test_default_objcopy_sig_rule(bringup_test_default_image_w9sw2eeA)
bringup_test_default_objcopy_memusage_rule(bringup_test_default_image_w9sw2eeA)

