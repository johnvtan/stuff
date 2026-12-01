add_executable(buffer_test buffer_test.cc)
target_link_libraries(buffer_test PRIVATE jvt_lib)

add_executable(inplace_vector_test inplace_vector_test.cc)
target_link_libraries(inplace_vector_test PRIVATE jvt_lib)

add_executable(concepts_test concepts_test.cc)
target_link_libraries(concepts_test PRIVATE jvt_lib)

add_executable(node_stack_test node_stack_test.cc)
target_link_libraries(node_stack_test PRIVATE jvt_lib)

add_executable(object_pool_test object_pool_test.cc)
target_link_libraries(object_pool_test PRIVATE jvt_lib)

add_executable(string_search string_search.cc)
target_link_libraries(string_search PRIVATE jvt_lib)

add_executable(ring_buffer_test ring_buffer_test.cc)
target_link_libraries(ring_buffer_test PRIVATE jvt_lib)

add_subdirectory(aoc)
