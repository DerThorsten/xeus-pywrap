"""The smallest useful kernel: a cell is python code, run with `exec`.

Also what the wasm tests use: a test cell can import anything of the python
environment the kernel runs in (e.g. `pyjs`).
"""
import io
from contextlib import redirect_stdout

import xpywrap


class Interpreter(xpywrap.BlockingInterpreterBase):

    def __init__(self):
        super().__init__()
        # the namespace of all cells
        self.scope = {"__name__": "__main__"}

    def kernel_info_request(self):
        return xpywrap.create_kernel_info_reply(
            implementation="xeus-pyexec",
            implementation_version="0.1.0",
            language_name="python",
            language_mimetype="text/x-python",
            language_file_extension=".py",
        )

    def execute_request(self, execution_count, code, silent, store_history, user_expressions, allow_stdin):
        # (an exception is reported by the base class: traceback on stderr)
        out = io.StringIO()
        try:
            with redirect_stdout(out):
                exec(compile(code, f"<cell {execution_count}>", "exec"), self.scope)
        finally:
            if out.getvalue():
                self.publish_stdout(out.getvalue())
        return xpywrap.create_successful_reply()


def make_interpreter(*args, **kwargs):
    return Interpreter()
