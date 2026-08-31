add_library(jvt_lib
    src/buffer.cc
)

target_include_directories(jvt_lib
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)
