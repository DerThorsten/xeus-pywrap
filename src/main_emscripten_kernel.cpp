/***************************************************************************
* Copyright (c) 2024, Thorsten Beier                                  
*                                                                          
* Distributed under the terms of the BSD 3-Clause License.                 
*                                                                          
* The full license is in the file LICENSE, distributed with this software. 
****************************************************************************/

#include <iostream>
#include <memory>


#include <emscripten/bind.h>

#include "xeus-pywrap/xinterpreter.hpp"
#include "xeus/xembind.hpp"
#include "pybind11/embed.h"

// pyjs >= 6: starts python with pyjs in it. libpyjs brings the module
// `pyjs_core` and its JavaScript side, nothing to export here.
#include <pyjs/pyjs.h>


namespace py = pybind11;

namespace xeus_pywrap
{
    void export_pywrap(py::module& m);
}


std::string extract_parameter(std::string param, std::vector<std::string> argv, bool mandatory)
{
    std::string res = "";
    for (std::size_t i = 0; i < argv.size(); ++i)
    {
        if ((std::string(argv[i]) == param) && (i + 1 < argv.size()))
        {
            res = argv[i + 1];
            return res;
        }
    }
    if(mandatory)
    {
        throw std::runtime_error("No parameter provided for " + param);
    }
    return res;
}

template <class interpreter_type>
static interpreter_type* builder_with_args(emscripten::val js_args)
{

    std::vector<std::string> args = emscripten::vecFromJSArray<std::string>(js_args);

    std::string module_name = extract_parameter("--module", args, true /*mandatory*/);
    std::string factory_name = extract_parameter("--factory", args, true /*mandatory*/);
    std::string connection_filename = extract_parameter("--connection", args, false /*mandatory*/);



    // The kernel is created once the loader has filled the file system with
    // the python environment: start python now (prefix = PYTHONHOME if the
    // loader set it, else "/"). The loader needs no python specific step.
    if (pyjs_initialize(nullptr) != 0)
    {
        throw std::runtime_error("xeus-pywrap: python did not start (see the console)");
    }

    auto globals = py::globals();
    
    nl::json interpreter_config = {
        {"py_module", module_name},
        {"py_factory", factory_name},
        {"py_args", args}
    };

    auto* res = new interpreter_type(globals, std::move(interpreter_config));
    return res;
}


PYBIND11_EMBEDDED_MODULE(_xpywrap, m) {
    xeus_pywrap::export_pywrap(m);
}

EMSCRIPTEN_BINDINGS(my_module) {
    xeus::export_core();
    using interpreter_type = xeus_pywrap::interpreter;
    xeus::export_kernel<interpreter_type, &builder_with_args<interpreter_type>>("xkernel");
}

