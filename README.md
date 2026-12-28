# cpp-legacy-service

This is the course registration service for a made-up college. Students use it to look up sections, enroll, drop, and check their schedules. Part of it is newer C++ and part of it is an older module that's been around for years. All semester you'll work on it the way you would at a job: you get a ticket from another office, you reproduce the problem, you read the logs and the code, and you fix it without breaking anything else. All the people, courses and IDs in it are made up.

## Contents

- [Set up your computer](#set-up-your-computer)
- [Get the code and build it](#get-the-code-and-build-it)
- [Open the code in an editor](#open-the-code-in-an-editor)
- [Run the service](#run-the-service)
- [Try each endpoint](#try-each-endpoint)
- [Run the tests](#run-the-tests)
- [Run a scenario](#run-a-scenario)
- [Code style](#code-style)
- [Get each new release](#get-each-new-release)
- [Submit your work](#submit-your-work)
- [When you're stuck](#when-youre-stuck)

Also see [docs/workflow.md](docs/workflow.md) for how you work on a ticket from start to finish, [docs/code_map.md](docs/code_map.md) for a tour of the folders, and [docs/troubleshooting.md](docs/troubleshooting.md) for error messages and fixes.

## Set up your computer

You need git, CMake 3.16 or newer, and a C++17 compiler. Pick your OS below. If setup won't work on your computer, skip to [Use Codespaces instead](#use-codespaces-instead).

### macOS

Open Terminal and run:

```
xcode-select --install
```

That installs Apple's Command Line Tools, which include git and the clang compiler. You don't need the full Xcode app. Then install [Homebrew](https://brew.sh) if you don't have it, and run:

```
brew install cmake
```

Check it worked:

```
cmake --version
clang++ --version
```

You should see `cmake version 3.16` or higher and `Apple clang version 12` or higher.

### Windows

You have two choices. Pick one. MinGW and the g++ that comes with Code::Blocks or Dev-C++ won't build this project, because the HTTP library we use doesn't support MinGW.

**Option A: WSL (Ubuntu inside Windows).** Open PowerShell as administrator and run:

```
wsl --install -d Ubuntu
```

Restart when it asks, open **Ubuntu** from the Start menu, and pick a user name and password. From then on, work in the Ubuntu window and follow the [Linux](#linux-ubuntu-or-debian) steps. Every command in this README works there as written for macOS and Linux.

**Option B: Visual Studio Build Tools (MSVC).**

1. Install [Git for Windows](https://git-scm.com/download/win).
2. Install [Build Tools for Visual Studio](https://visualstudio.microsoft.com/visual-cpp-build-tools/) (or the full Visual Studio Community). Version 2026 is current, and 2022 or 2019 also work. In the installer, check **Desktop development with C++**. That gives you the compiler and CMake. You'll install clang-format in a later step (see [Code style](#code-style)).
3. From the Start menu, open **Developer PowerShell for VS 2026** (the name ends in whichever version you installed). Use this window for every command in this README. A regular PowerShell window won't find the compiler.

Check it worked:

```
cmake --version
cl
```

You should see `cmake version 3.16` or higher, and `cl` should print `Microsoft (R) C/C++ Optimizing Compiler Version 19.2` or higher.

Then check which CMake this window finds first:

```
where.exe cmake
```

The first line should be a path inside your Visual Studio folder, like `C:\Program Files\Microsoft Visual Studio\...\cmake.exe`. If it's somewhere else, an older CMake you installed on its own comes first, and it may not know your Visual Studio version. Uninstall that one, or move it lower in your PATH, then open a new Developer PowerShell window.

In the rest of this README, "Windows" means Option B. If you picked WSL, use the macOS and Linux commands.

### Linux (Ubuntu or Debian)

```
sudo apt update
sudo apt install git g++ cmake curl pipx
```

Check it worked:

```
cmake --version
g++ --version
```

You should see `cmake version 3.16` or higher and `g++ 9` or higher.

### Set your git name and email

Do this once on each computer, before your first commit. If you keep your email private on GitHub, it can turn away pushes that would show it, so use the no-reply address GitHub gives you. Find it at [github.com/settings/emails](https://github.com/settings/emails), under **Keep my email addresses private**. It looks like `12345678+your-user-name@users.noreply.github.com`.

```
git config --global user.name "Your Name"
git config --global user.email "12345678+your-user-name@users.noreply.github.com"
```

If you skip this or use another email, `git push` can fail with an error that mentions `GH007`.

### Sign in to GitHub from the terminal

GitHub doesn't take your account password for `git push`, so the first push on a new computer fails until you sign in another way. The GitHub CLI (`gh`) sets that up for you. Install it:

- macOS: `brew install gh`
- Linux and WSL: `sudo apt install gh`. If apt can't find it, follow the [GitHub CLI Linux instructions](https://github.com/cli/cli/blob/trunk/docs/install_linux.md).
- Windows with Build Tools: `winget install --id GitHub.cli --source winget`, then close Developer PowerShell and open a new window so it finds `gh`.

Then sign in:

```
gh auth login
```

Answer the questions like this:

1. Where do you use GitHub? **GitHub.com**
2. Preferred protocol for Git operations? **HTTPS**
3. Authenticate Git with your GitHub credentials? **Yes**
4. How would you like to authenticate? **Login with a web browser**

It shows a one-time code. Press Enter, sign in on the page that opens, and type the code. If no browser opens (this happens in WSL), go to [github.com/login/device](https://github.com/login/device) yourself and type the code there. Check it worked:

```
gh auth status
```

You should see `Logged in to github.com`.

### Use Codespaces instead

If your computer won't cooperate, open the repo on GitHub, click **Code**, then **Codespaces**, then **Create codespace on main**. You get a browser editor with everything installed, and you're already signed in to GitHub there. Run the Linux commands from the rest of this README in its terminal.

## Get the code and build it

You work in your own private copy of the repo on GitHub. Your instructor can see it, and other students can't.

1. Sign in to GitHub and [create a new repository](https://github.com/new). Name it `cpp-legacy-service`, set it to **Private**, and leave **Add a README file**, **.gitignore** and **license** unchecked. It has to start empty. Click **Create repository**. GitHub then shows a page of commands to get started. Ignore them: the commands in the next step do that job.
2. Clone the course repo and point it at your new private repo. Put your GitHub user name where it says `<your-user-name>`:

   ```
   git clone https://github.com/pwinters927012/cpp-legacy-service.git
   cd cpp-legacy-service
   git remote rename origin upstream
   git remote add origin https://github.com/<your-user-name>/cpp-legacy-service.git
   git push -u origin main
   git push origin --tags
   ```

   Now `origin` is your private repo, where you push your work, and `upstream` is the course repo, where new releases come from.
3. On GitHub, open your private repo, go to **Settings**, then **Collaborators**, click **Add people**, and add `pwinters927012`. That lets your instructor see your work.

4. Build:

   ```
   cmake -S . -B build
   cmake --build build
   ```

The first build takes a minute or two. It should finish with no warnings. If you see an error, look it up in [docs/troubleshooting.md](docs/troubleshooting.md).

Before you go further, run the setup check:

macOS and Linux:

```
./build/regservice --doctor
```

Windows:

```
.\build\Debug\regservice.exe --doctor
```

Each line starts with `[OK]` or `[FIX]`. A `[FIX]` line tells you what to fix. When everything is set up, the last line says `All checks passed.`

## Open the code in an editor

You can use any editor or IDE you like. In class we use [Visual Studio Code](https://code.visualstudio.com/) (VS Code), so that's what our examples use. It's free and works the same on macOS, Windows and Linux.

1. Download VS Code from [code.visualstudio.com](https://code.visualstudio.com/) and install it. On Windows, leave **Add to PATH** checked in the installer.
2. Open VS Code, click the **Extensions** icon on the left side (four small squares), search for **C/C++** from Microsoft, and click **Install**. It lets you jump to where a function is defined and find everywhere it's used.
3. Open the repo folder:
   - macOS, Linux and Windows with Build Tools: choose **File**, then **Open Folder**, and pick your `cpp-legacy-service` folder.
   - Windows with WSL: install the **WSL** extension from Microsoft too. Then, in your Ubuntu window, `cd` into `cpp-legacy-service` and run `code .` to open the folder.

Two things that help when you read code:

- Right-click a function name and choose **Go to Definition** to jump to its code.
- Press Ctrl+Shift+F (Cmd+Shift+F on a Mac) to search every file in the repo.

Keep building and running the service from the same terminal you've used so far. On Windows with Build Tools, that's Developer PowerShell. VS Code's own terminal there is a regular PowerShell window, which won't find the compiler.

## Run the service

macOS and Linux:

```
./build/regservice
```

Windows:

```
.\build\Debug\regservice.exe
```

The service starts on port 8080 and keeps running until you press Ctrl+C. Leave it running and open a second terminal for the commands below.

You can also pass:

| Flag | What it does |
|---|---|
| `--port <n>` | Listen on a different port |
| `--log-level <level>` | `DEBUG`, `INFO`, `WARN` or `ERROR`. Default is `INFO` |
| `--data-dir <path>` | Load the CSV files from a different folder |
| `--scenario <name>` | Run a scenario (see below) |
| `--replay` | With `--scenario`, send the scenario's requests, write the log, and exit |
| `--doctor` | Check your setup and exit |
| `--version` | Print the version and exit |
| `--help` | List these flags and exit |

The log goes to `logs/regservice.log` and to the terminal. The log file starts over each time the service starts, so if you want to keep one, copy it somewhere else before you start the service again.

## Try each endpoint

Run these in your second terminal while the service is running. On Windows, type `curl.exe` instead of `curl`, because PowerShell has its own `curl` that works differently.

Check that the service is up:

```
curl http://127.0.0.1:8080/health
```

You should see:

```
{"status":"ok","version":"1.1.0"}
```

List the courses and sections for a term:

```
curl "http://127.0.0.1:8080/courses?term=2027SP"
```

That's a lot of JSON on one line. To make it easier to read, send it through Python's JSON formatter:

```
curl "http://127.0.0.1:8080/courses?term=2027SP" | python3 -m json.tool
```

On Windows with Build Tools, use `curl.exe` and `py -m json.tool`.

Add `credits` to see only the courses worth that many credits:

```
curl "http://127.0.0.1:8080/courses?term=2027SP&credits=4"
```

Look up one section, with seats left and waitlist length:

```
curl "http://127.0.0.1:8080/section?id=30117"
```

See a student's schedule:

```
curl "http://127.0.0.1:8080/schedule?student=104233&term=2027SP"
```

Enroll a student in a section:

```
curl -X POST "http://127.0.0.1:8080/enroll?student=104233&section=30117&term=2027SP"
```

Drop a section:

```
curl -X POST "http://127.0.0.1:8080/drop?student=104233&section=30117&term=2027SP"
```

See a section's waitlist:

```
curl "http://127.0.0.1:8080/waitlist?section=30142"
```

Enroll and drop save their changes to `data/enrollments_local.csv`, so if you run the enroll example twice, the second one says `DUPLICATE`. Git ignores that file, and the service loads it at startup when it's there. To start over with the original data, stop the service and delete it:

macOS and Linux:

```
rm data/enrollments_local.csv
```

Windows:

```
Remove-Item data\enrollments_local.csv
```

To see the response headers too, including `X-Request-Id`, add `-i` after `curl`. The request id matches the log lines for that request, so you can find them with a search.

When something goes wrong, you get an error status and a body like this one. Student 104251 has an account hold, so this request fails:

```
curl -i -X POST "http://127.0.0.1:8080/enroll?student=104251&section=30117&term=2027SP"
```

```
{"error":"HOLD","message":"Student 104251 has an account hold.","request_id":"0008"}
```

Your `request_id` will likely be a different number. It counts the requests the service has answered since it started, so it depends on how many you've sent.

| Status | Error | When |
|---|---|---|
| 400 | `MISSING_PARAM` | A parameter the route needs is missing, on any route |
| 400 | `BAD_TERM` | The term isn't a year plus `SP`, `SU` or `FA` (`/courses`, `/enroll`) |
| 403 | `HOLD` | The student has an account hold (`/enroll`) |
| 404 | `NOT_FOUND` | No such student, section or enrollment (`/section`, `/schedule`, `/enroll`, `/drop`, `/waitlist`) |
| 405 | `METHOD_NOT_ALLOWED` | You used GET on a POST route, or POST on a GET route. Check for `-X POST` |
| 409 | `CLOSED` | Registration for that term isn't open right now (`/enroll`) |
| 409 | `PREREQ` | The student hasn't finished a prerequisite (`/enroll`) |
| 409 | `DUPLICATE` | The student already has a seat or waitlist spot in that course this term (`/enroll`) |
| 409 | `CREDITS` | The enrollment would put the student over 18 credits (`/enroll`) |
| 409 | `FULL` | The section and its waitlist are both full (`/enroll`) |
| 500 | `INTERNAL` | Something unexpected went wrong. The log has an `ERROR` line with the same request id |

## Run the tests

macOS and Linux:

```
ctest --test-dir build
```

Windows:

```
ctest --test-dir build -C Debug
```

You should see every test pass, and near the end a line starting with `100% tests passed`. To see each check when something fails, add `--output-on-failure`.

Rebuild before you run the tests again after a change: `cmake --build build`.

## Run a scenario

Each ticket comes with a scenario: a file in `scenarios/` that sets the clock, the data, and anything else needed to make the problem show up on your computer.

Start the service with a scenario and send requests yourself:

```
./build/regservice --scenario sample
```

Or have it send the scenario's own requests, write the log and exit:

```
./build/regservice --scenario sample --replay
```

Then open `logs/regservice.log` and read what happened. Copy it first if you want to keep it, because the next run starts a new one. On Windows, use `.\build\Debug\regservice.exe` in place of `./build/regservice`.

## Code style

We follow the [Google C++ Style Guide](https://google.github.io/styleguide/cppguide.html). [reference/style_guide.md](reference/style_guide.md) sums up the parts you'll use most, and [reference/toc.md](reference/toc.md) lists the C++ you can use in each release.

`clang-format` fixes spacing and braces for you, using the `.clang-format` file in this repo. Different versions of clang-format format code a little differently, so everyone uses the same one as CI: version 23.1.8. We install it with `pipx`, which keeps it in its own folder and puts it on your PATH.

macOS:

```
/usr/bin/python3 -m pip install --user pipx
/usr/bin/python3 -m pipx ensurepath
/usr/bin/python3 -m pipx install clang-format==23.1.8
```

These use Apple's own Python at `/usr/bin/python3`, which came with the Command Line Tools. Type the full path even if you have another Python from Homebrew.

Linux and WSL (you installed `pipx` during setup):

```
pipx ensurepath
pipx install clang-format==23.1.8
```

Windows with Build Tools: install [Python](https://www.python.org/downloads/) first and check **Add python.exe to PATH** in the installer. Then in Developer PowerShell:

```
py -m pip install --user pipx
py -m pipx ensurepath
py -m pipx install clang-format==23.1.8
```

Codespaces already has it.

Close your terminal and open a new one so it picks up the new PATH, then check:

```
clang-format --version
```

You should see `clang-format version 23.1.8`. If it shows another version, see [docs/troubleshooting.md](docs/troubleshooting.md).

Format a file you changed:

```
clang-format -i src/core/registration_service.cpp
```

Don't run it on `src/legacy/` or `vendor/`. Those folders have their own settings that leave them alone. CI checks formatting on every push, so run it before you commit.

## Get each new release

We post a new release to the course repo for each assignment, tagged `a1`, `a2` and so on. We build each one on its own branch, like `release/a2` for Assignment 2, so `main` in the course repo only changes when a release is ready. Don't pull from the `release/` branches. They're unfinished. When a new one comes out, get it into your private repo:

```
git checkout main
git fetch upstream --tags
git merge upstream/main
git push origin main --tags
```

Then build again with `cmake --build build`.

## Submit your work

Code work goes in as a pull request (PR) in your private repo, then you post the link on Blackboard. [docs/workflow.md](docs/workflow.md) walks through the whole process, including how to test by hand and what CI checks. Written work, like your write-up in Assignment 1, doesn't go in the repo or the PR: upload it to Blackboard as one file.

To turn in code:

1. Make a branch for the ticket before you change anything:

   ```
   git checkout -b fix-<ticket-name>
   ```

2. Make your fix, add a test for it, and check that the build has no warnings and every test passes.
3. Format the files you changed with `clang-format -i` (see [Code style](#code-style)).
4. Commit and push your branch:

   ```
   git add <the files you changed>
   git commit -m "Fix <short description>"
   git push -u origin fix-<ticket-name>
   ```

   This pushes the branch to your private repo (`origin`), not to the course repo.

5. On GitHub, open your private repo and click **Compare & pull request**. The base should be `main` in your own repo. In the description, say what was wrong, what you changed, and how you checked it.
6. On Blackboard, submit your PR link and your last commit hash. Get the hash with `git log --oneline -1`.

Your assignment on Blackboard has the details for each ticket.

## When you're stuck

First, check [docs/troubleshooting.md](docs/troubleshooting.md) for your exact error message. If that doesn't help, send us this, all in one message:

1. What you ran, copied from the terminal (not a screenshot)
2. What you expected to happen
3. What happened instead, with the full error text
4. The output of `./build/regservice --doctor` (or `.\build\Debug\regservice.exe --doctor` on Windows)
5. Your OS and how you set up (macOS, Windows with WSL, Windows with Build Tools, Linux, or Codespaces)
6. Which tag or branch you're on: the output of `git status` and `git log --oneline -3`
7. If it's about a ticket: the ticket name and the last 20 lines of `logs/regservice.log`
