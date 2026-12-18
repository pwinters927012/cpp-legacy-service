# Troubleshooting

Find the error text you see in the left column. If your error isn't here, see "When you're stuck" in the [README](../README.md#when-youre-stuck).

## Setup and build

| You see | What it means | Fix |
|---|---|---|
| `cmake: command not found` (macOS, Linux) or `'cmake' is not recognized` (Windows) | CMake isn't installed, or this terminal can't find it | macOS: `brew install cmake`. Linux: `sudo apt install cmake`. Windows: open **Developer PowerShell for VS** (2026 or the version you installed) from the Start menu, not a regular PowerShell window |
| `CMake 3.16 or higher is required` | Your CMake is too old | Update CMake (`brew upgrade cmake`, or install a newer one from cmake.org) |
| `MinGW isn't supported. See the README for Windows setup` | CMake found MinGW's g++ (often from Code::Blocks or Dev-C++) | Use WSL, or install Build Tools for Visual Studio with **Desktop development with C++** and build from Developer PowerShell (see the README). Delete the `build` folder first so CMake picks the new compiler |
| `Your compiler is too old (<compiler> <version>). You need g++ 9, clang 10 or Visual Studio 2019 or newer.` | Your compiler is older than this project needs | Update your compiler (see the README for your OS), delete the `build` folder, and run both cmake commands again |
| `No CMAKE_CXX_COMPILER could be found` | No C++ compiler is installed, or this terminal can't see it | macOS: `xcode-select --install`. Linux: `sudo apt install g++`. Windows: use Developer PowerShell |
| `xcrun: error: invalid active developer path` (macOS) | The Xcode command line tools are missing, often after a macOS update | `xcode-select --install` |
| `Does not match the generator used previously` | You built once with a different compiler or tool | Delete the `build` folder and run both cmake commands again |
| `fatal error: httplib.h: No such file or directory` | The `vendor/` folder is missing or you're building outside the repo folder | `cd` into the repo folder. Run `git status` to check that `vendor/httplib.h` is there |
| Any warning during the build | We build with zero warnings | If it's in code you changed, fix it. If it's in code you didn't touch, send it to us (see the README) |

| `Password authentication is not supported for Git operations` or `Authentication failed` on `git push` | GitHub doesn't take your account password from the terminal | Run `gh auth login` (see "Sign in to GitHub from the terminal" in the README) and push again |
| `gh: command not found` or `'gh' is not recognized` | The GitHub CLI isn't installed, or this terminal started before you installed it | Install it (see the README), then open a new terminal window |
| `GH007: Your push would publish a private email address` | Your commits use the email you keep private on GitHub | Set your no-reply email (see "Set your git name and email" in the README), then fix the last commit with `git commit --amend --reset-author --no-edit` and push again |

## Starting the service

| You see | What it means | Fix |
|---|---|---|
| `Can't find the data folder at <path>. See docs/troubleshooting.md.` | The service can't find the CSV files | Run it from the repo folder, or pass `--data-dir` with the path to the `data` folder. If you moved the repo after building, delete `build` and build again |
| A Windows Defender Firewall window asks about `regservice.exe` | Windows asks the first time a program listens on a port | The service only listens on your own computer (127.0.0.1), so you can click **Cancel** or **Allow**. Either way, curl from the same computer still works |
| `Port 8080 is already in use. See docs/troubleshooting.md.` | Another program, often an older copy of the service, is using the port | Find the other terminal that's running the service and press Ctrl+C there. Or start this one with `--port 8081` and use 8081 in your curl commands |
| `Unknown scenario '<name>'. See docs/troubleshooting.md.` | There's no `scenarios/<name>.csv` | Check the spelling against the ticket and the files in `scenarios/`. Leave off `.csv` |
| `Unknown key '<key>' in scenarios/<name>.csv line <n>. See docs/troubleshooting.md.` | The scenario file has a line the service doesn't understand | Scenario files come with the ticket, so you shouldn't need to edit them. Run `git checkout scenarios/` to put them back |
| `Can't write to the logs folder. See docs/troubleshooting.md.` | The service can't create `logs/regservice.log` | Run it from the repo folder. Check that you can create files there |
| `Can't read <path>/config.csv. See docs/troubleshooting.md.` | The data folder is there but `config.csv` is missing or locked | Run `git status`. If `data/config.csv` shows as deleted or changed, put it back with `git checkout data/config.csv` |
| `config.csv has a bad value '<value>' for <key>. See docs/troubleshooting.md.` or `config.csv needs term, registration_opens and registration_closes. See docs/troubleshooting.md.` | `config.csv` was edited and a line is wrong or missing | Put it back with `git checkout data/config.csv`, unless a ticket asks you to change it |
| `Can't read the data files in <folder>. Run regservice --doctor to see which one.` | One of the CSV files is missing or can't be opened | Run `--doctor`. It names the file. Put it back with `git checkout data/` |
| `Bad value '<value>' for '<key>' in scenarios/<name>.csv line <n>. See docs/troubleshooting.md.` | A scenario line has a value the service can't use | Run `git checkout scenarios/` to put the scenario files back |
| `Unknown option '<option>'. Run regservice --help.` | A typo in a flag, or a flag this version doesn't have | Flags start with two dashes, like `--port`. Run `--help` to see them all |
| `--replay needs --scenario <name> too.` | `--replay` sends a scenario's requests, so it needs a scenario | Add `--scenario <name>` |
| `--port needs a number from 1 to 65535, not '<value>'.` | The port isn't a number, or is out of range | Use something like `--port 8081` |
| A `--doctor` line starts with `[FIX]` | One setup check failed | The line says what to fix. Fix that one, then run `--doctor` again |

## Sending requests

| You see | What it means | Fix |
|---|---|---|
| `Failed to connect to 127.0.0.1 port 8080` or `Connection refused` | The service isn't running, or it's on another port | Start the service in another terminal and leave it running. Check the port it printed when it started |
| curl hangs, times out, or gets an error page or a message about a proxy, even though the service is running | Your computer sends web traffic through a proxy or VPN, often on a work or school laptop, and curl sends your request there instead of to the service | Add `--noproxy "*"` after `curl`, like `curl --noproxy "*" -i http://127.0.0.1:8080/health` |
| `Invoke-WebRequest : A parameter cannot be found` (PowerShell) | PowerShell's `curl` isn't the real curl | Type `curl.exe` instead of `curl` |
| Only part of your request seems to arrive, or you get `BAD_TERM` for a term that looks right | The shell cut the URL at the `&` | Put the whole URL in double quotes |
| `{"error":"BAD_TERM",...}` | The term isn't in the right format | Terms look like `2027SP`: the year, then `SP`, `SU` or `FA` |
| `{"error":"DUPLICATE",...}` when you run an enroll example a second time | The first run saved the enrollment to `data/enrollments_local.csv` | Drop it with the drop example, or stop the service and delete `data/enrollments_local.csv` to start over (see the README) |
| `{"error":"NOT_FOUND",...}` | No student, section or schedule matches what you sent | Check the id. Student ids have 6 digits and section ids have 5 |

## Tests

| You see | What it means | Fix |
|---|---|---|
| `No tests were found!!!` | ctest is looking in the wrong place, or you haven't built yet | Build first (`cmake --build build`). On Windows, add `-C Debug`: `ctest --test-dir build -C Debug` |
| `Test not available without configuration` (Windows) | ctest needs to know which build to test | Add `-C Debug` |
| A test fails right after you changed something | Your change broke a rule that test checks | Run `ctest --test-dir build --output-on-failure` to see the check that failed, with the value it got and the value it expected |
| `clang-format` check fails in CI | A file you changed isn't formatted, or you formatted it with a different clang-format version | Check `clang-format --version` shows 23.1.8, run `clang-format -i` on the files you changed (see "Code style" in the README), and push again |
| `clang-format --version` shows a version other than 23.1.8 | An older clang-format from Homebrew, apt or Visual Studio comes first on your PATH | Open a new terminal after `pipx ensurepath`. If it still shows the old one, run the pipx copy directly: `~/.local/bin/clang-format` on macOS and Linux, or `py -m pipx run clang-format==23.1.8` on Windows |
| `error: externally-managed-environment` when you install pipx (macOS) | The command ran Homebrew's Python, which doesn't let pip install into it | Type the full path `/usr/bin/python3` at the start of each of the three commands, as the README shows, so they run Apple's Python |
| `clang-format: command not found` or `'clang-format' is not recognized` | pipx's folder isn't on your PATH yet | Run `pipx ensurepath` (macOS: `/usr/bin/python3 -m pipx ensurepath`, Windows: `py -m pipx ensurepath`), close the terminal, and open a new one |
