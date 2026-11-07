set(NAME Benchmarker)

add_library(${NAME} INTERFACE)

add_library(Benchmarker::Benchmarker ALIAS ${NAME})

target_include_directories(${NAME} INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)
