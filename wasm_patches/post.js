// Emscripten has a bug where it accidentally exposes an empty object as Module.ERRNO_CODES
Module.ERRNO_CODES = ERRNO_CODES;

// Python is started from C++ when the kernel is created (pyjs_initialize in
// src/main_emscripten_kernel.cpp): nothing python specific here.
