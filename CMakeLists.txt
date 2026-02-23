cmake_minimum_required(VERSION 3.28)
project(CppPlayground LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 1. Find Python first (Required by nanobind)
find_package(Python COMPONENTS Interpreter Development.Module REQUIRED)

# 2. Now find nanobind
find_package(nanobind CONFIG REQUIRED)

# 3. Create the module
nanobind_add_module(cpp_playground_ext src/cpp_playground_ext/bridge.cpp)

install(TARGETS cpp_playground_ext
	LIBRARY DESTINATION . COMPONENT python_modules
	RUNTIME DESTINATION . COMPONENT python_modules
	ARCHIVE DESTINATION . COMPONENT python_modules)