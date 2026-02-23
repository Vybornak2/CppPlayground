#include <nanobind/nanobind.h>
#include <iostream> 

namespace nb = nanobind;

void hello_hpc() {
    std::cout << "Hello from C++23! The toolchain is alive." << std::endl;
}

// Defining the module that Python will import
NB_MODULE(cpp_playground_ext, m) {
    m.def("hello_hpc", &hello_hpc, "A simple hello world function");
}