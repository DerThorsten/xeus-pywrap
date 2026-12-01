# One cell of the kernel xeus_pyexec (python code run with exec): the kernel
# wrapper works, python runs in wasm, and pyjs (>= 6) is usable from it.
import platform
import sys

assert sys.platform == "emscripten"
assert platform.machine() in ("wasm32", "wasm64")
assert sys.maxsize == (2**31 - 1 if platform.machine() == "wasm32" else 2**63 - 1)

# the kernel side
import xpywrap

assert xpywrap.get_interpreter() is not None

# pyjs >= 6: the core module is part of the kernel binary
assert "pyjs_core" in sys.builtin_module_names

import pyjs

# python -> javascript
assert pyjs.js.Math.sqrt(16) == 4
assert pyjs.js.JSON.parse('{"a": [1, 2]}').to_py() == {"a": [1, 2]}

# javascript -> python
add_one = pyjs.js.Function("f", "x", "return f(x) + 1")
assert add_one(lambda x: 2 * x, 20) == 41

# a javascript error is a python exception
try:
    pyjs.js.Function("throw new TypeError('from js')")()
except pyjs.JSException as error:
    assert "from js" in str(error)
else:
    raise AssertionError("no exception")

# the PEP 818 / pyodide names
import js
from pyodide.ffi import create_proxy

proxy = create_proxy(lambda: 42)
assert js.Function("f", "return f()")(proxy) == 42
proxy.destroy()

print("xeus-pywrap cell done")
