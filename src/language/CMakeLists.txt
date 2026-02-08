set(FBS_INPUT ${CMAKE_CURRENT_SOURCE_DIR}/language.fbs)
set(GEN_DIR   ${CMAKE_CURRENT_SOURCE_DIR}/generated)
set(GEN_HEADER ${GEN_DIR}/language_generated.h)

add_custom_command(
    OUTPUT ${GEN_HEADER}
    COMMAND ${dep_flatbuf}/build/Release/flatc
            --cpp
            -o ${GEN_DIR}
            ${FBS_INPUT}
    DEPENDS ${FBS_INPUT}
    COMMENT "Generating FlatBuffers for language"
    VERBATIM
)

add_custom_target(language_fbs DEPENDS ${GEN_HEADER})
