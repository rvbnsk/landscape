set(NAME Landscape)

add_library(${NAME} INTERFACE)

add_library(Landscape::Landscape ALIAS ${NAME})

target_include_directories(${NAME} INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)

target_compile_features(${NAME} INTERFACE cxx_std_23)
