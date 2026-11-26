# Gribanov contest project

Open Gribanov.code-workspace from Ubuntu WSL with `code Gribanov.code-workspace`. Install the recommended Microsoft C/C++ extension in the WSL window. GDB is needed for interactive debugging. Check with `gdb --version` and, if missing, install with `sudo apt install gdb`.

## VS Code

- Ctrl+Shift+B builds all solutions.
- Run “Tasks: Run Task” and choose “Run sample G”, “Run sample H”, or “Check solutions”.
- Set a breakpoint in src/G.cpp or src/H.cpp, choose “Debug G” or “Debug H” in Run and Debug, and press F5. Paste the problem input into the integrated terminal.
- To use C++23, set C_Cpp.default.cppStandard to c++23 in .vscode/settings.json. IntelliSense, build tasks, sample runs, tests, and debug launches use this setting.

## Shell

| Command | Result |
| --- | --- |
| `make doctor` | Reports tools and compiles and runs a C++20 sanitizer probe |
| `make -j2` | Builds all solutions under build/c++20/release |
| `make sample-G sample-H` | Runs the supplied examples |
| `make check` | Release oracle tests, sanitizer tests, maximum-size release cases |
| `make STD=c++23 check` | Same suite with C++23 |
| `make test CASES=1000 SEED=47` | Changes random test count per task and seed |
| `./build/c++20/release/G < samples/G.in` | Runs a solution with input from a file |

The shell defaults to C++20. Use STD=c++23 on a make command or export STD=c++23 for the shell session. Build outputs are separate for each standard and profile.

Submit src/G.cpp and src/H.cpp individually. The H checker accepts any feasible optimum, including ties. For another task add src/NAME.cpp and samples/NAME.in. The build and make sample-NAME work by filename. Add a checker in tests/check.py for the new task and a launch entry if desired.
