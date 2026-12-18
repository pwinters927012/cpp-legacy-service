# How you work on a ticket

This page walks you through one ticket from start to finish: get the latest release, make a branch, see the problem for yourself, fix it, test it by hand, push it, let CI check it, and turn it in. Do the steps in this order every time.

You set up your computer and your private repo once, at the start of the semester. If you haven't done that yet, start with [Set up your computer](../README.md#set-up-your-computer) and [Get the code and build it](../README.md#get-the-code-and-build-it) in the README.

On Windows with Build Tools, swap in these commands wherever you see the macOS and Linux ones:

| macOS, Linux, WSL, Codespaces | Windows with Build Tools |
|---|---|
| `./build/regservice` | `.\build\Debug\regservice.exe` |
| `ctest --test-dir build` | `ctest --test-dir build -C Debug` |
| `curl` | `curl.exe` |

## The big picture

You have two copies of the repo on GitHub, plus one on your computer:

| Name | Where | What it's for |
|---|---|---|
| `upstream` | The course repo, `pwinters927012/cpp-legacy-service` | We post each assignment's release here, on `main`. You only pull from it |
| `origin` | Your private repo on GitHub | You push your branches here and open your pull requests here |
| Your local copy | The folder on your computer | Where you build, run, test and change the code |

Each ticket gets its own branch. Your `main` branch stays a clean copy of the latest release, so you always have a working version to start the next ticket from.

The course repo's `main` works the same way. We build each release on a branch named for its assignment, like `release/a2` for Assignment 2, and move it to `main` only when it's ready. So the course repo's `main` only changes on release day. You'll see those `release/` branches on GitHub, but leave them alone: they're unfinished, and their code can change or break. Always get releases from `upstream/main`.

## 1. Get the latest release

Do this when we post a new release, and before you start any ticket.

First, check that you don't have changes you haven't committed:

```
git status
```

If it says `nothing to commit, working tree clean`, you're ready. If it lists changed files, commit them on the branch you're on (see step 7) before you go on.

Then switch to `main` and pull in the new release:

```
git checkout main
git fetch upstream --tags
git merge upstream/main
git push origin main --tags
```

Build it and run the tests so you know you're starting from a working copy:

```
cmake --build build
ctest --test-dir build
```

You should see `100% tests passed`. If something fails here, before you've changed anything, tell us (see [When you're stuck](../README.md#when-youre-stuck)).

Read `CHANGELOG.md` to see what's new in this release.

## 2. Make a branch for the ticket

Make the branch from `main`, before you change any code:

```
git checkout main
git checkout -b fix-<ticket-name>
```

Use the ticket name from Blackboard, in lowercase with dashes, like `fix-waitlist-count`. Check which branch you're on any time with `git status`. The first line says `On branch ...`.

## 3. See the problem for yourself

Before you change anything, make the problem happen on your computer. If you can't make it happen, you can't tell if you fixed it.

1. Read the ticket in `incidents/`. Note the scenario name and the request the reporter sent.
2. Start the service with the ticket's scenario:

   ```
   ./build/regservice --scenario <scenario-name>
   ```

3. In a second terminal, send the request from the ticket, with `-i` so you see the status code and the request id:

   ```
   curl -i -X POST "http://127.0.0.1:8080/enroll?student=<id>&section=<id>&term=<term>"
   ```

4. Check that you get the same wrong answer the ticket describes.
5. Open `logs/regservice.log` and find the lines with that request id. They show which parts of the code handled the request.
6. Write down the exact request and the response you got. You'll send the same request again after your fix, and you'll need it for your pull request.

Stop the service with Ctrl+C when you're done. [docs/code_map.md](code_map.md) tells you where to start reading the code.

## 4. Make your change

1. Change the code. Keep the change to what the ticket needs. Some code is old-style on purpose, so leave code the ticket doesn't ask about alone.
2. Add a test in `tests/` that fails without your fix and passes with it.
3. Build and run the tests:

   ```
   cmake --build build
   ctest --test-dir build --output-on-failure
   ```

4. Fix every warning in code you changed. CI treats warnings as errors, so a warning that looks harmless here fails there. To make your own build strict the same way, run this once. CMake remembers the setting, so every build after it is strict too:

   ```
   cmake -S . -B build -DREGSERVICE_WARNINGS_AS_ERRORS=ON
   cmake --build build
   ```

Go around this loop (change, build, test) as many times as you need. Commit along the way if you want a save point (see step 7). Commits stay on your computer until you push.

## 5. Test it by hand

Passing tests tell you the rules you tested still hold. They don't tell you the service does the right thing when a real request comes in. So you test by hand too, the way the reporter would.

1. If the service is still running from earlier, stop it with Ctrl+C. Start it again with the ticket's scenario so it runs your new code:

   ```
   ./build/regservice --scenario <scenario-name>
   ```

2. Send the same request you wrote down in step 3. Check the response is what the ticket says it should be now.
3. Look at the log lines for that request id. Check they make sense and there's no `ERROR` line you didn't expect.
4. Try a few requests near your change, not only the one in the ticket. For example, if you fixed a seat count, try a full section, a section with one seat left, and a student who's already enrolled. Check you didn't break something next door.
5. Stop the service and run the replay, which sends the scenario's own requests and writes the log:

   ```
   ./build/regservice --scenario <scenario-name> --replay
   ```

6. Run the sample scenario too, since CI runs it on every push:

   ```
   ./build/regservice --scenario sample --replay
   ```

Enroll and drop save to `data/enrollments_local.csv`. If your results look off because of requests you sent earlier, stop the service and delete that file to start over (see [Try each endpoint](../README.md#try-each-endpoint)).

## 6. Format your code

Run clang-format on each file you changed, but never on `src/legacy/` or `vendor/`:

```
clang-format -i src/core/registration_service.cpp
```

Formatting can move lines around, so build and run the tests once more afterward.

## 7. Commit and push

See what you changed:

```
git status
git diff
```

Add only the files you meant to change. Don't add `build/`, `logs/` or `data/enrollments_local.csv`. Then commit and push your branch:

```
git add <the files you changed>
git commit -m "Fix <short description>"
git push -u origin fix-<ticket-name>
```

After the first push, `git push` on its own is enough for this branch.

## 8. Open a pull request

On GitHub, open your private repo. You'll see a yellow bar with your branch name and a **Compare & pull request** button. Click it.

1. Check the base is `main` in **your** repo, not the course repo.
2. Fill in the description:
   - **What was wrong:** the request you sent and the response you got (from step 3).
   - **What you changed:** which files, and why.
   - **How you checked it:** the test you added, and the requests you sent by hand (from step 5) with the responses.
3. Click **Create pull request**.

Don't merge the pull request yourself. We grade it as it is.

## 9. Let CI check your work

CI (continuous integration) is a set of checks GitHub runs for you each time you push, on clean computers that don't have anything from your setup. It catches things that work on your computer but not on someone else's.

Each push to your private repo runs one Linux job with these checks:

| Check | What it does |
|---|---|
| Build and test | Builds with warnings as errors, runs every test, runs `--doctor`, starts the service and checks `/health`, and replays the sample scenario |
| Check formatting | Checks that every file outside `src/legacy/` and `vendor/` is formatted |

CI runs on Linux only in your repo because GitHub gives each account a limited number of free minutes a month, and Linux uses the fewest. That's also why you shouldn't push after every small edit. Push when you've built and tested on your computer. If you push again while CI is still running, GitHub stops the old run and checks the new push.

You see the results at the bottom of your pull request, and as a mark next to each commit on GitHub. A yellow dot means it's still running, a green check means it passed, and a red X means something failed. The checks take a few minutes.

When a check fails:

1. Click **Details** next to the failed check.
2. Find the step with the red X and open it. The error is usually near the end.
3. Look it up in [docs/troubleshooting.md](troubleshooting.md). Common ones:
   - **Build** fails on a warning: fix the warning (turn on the strict build from step 4 to see it on your computer).
   - **Test** fails: run `ctest --test-dir build --output-on-failure` on your computer.
   - **Check formatting** fails: check your version with `clang-format --version`, run `clang-format -i` on the files you changed, and commit again.
4. Fix it on the same branch, commit, and push. The pull request picks up the new commit and CI runs again. You don't need a new pull request.

A green check doesn't mean the ticket is fixed. CI doesn't know what the ticket asked for. That's what your own test and step 5 are for.

## 10. Turn it in

When CI is green and you've tested by hand, submit on Blackboard:

- The link to your pull request
- Your last commit hash, from `git log --oneline -1`

If you push again after you submit, submit the new hash too.

## Start the next ticket

Go back to step 1. Switch to `main` and start each new ticket from there, not from the last ticket's branch:

```
git checkout main
```

## If a new release comes out while you're mid-ticket

Commit your work on your branch, then get the release into `main` (step 1). Then bring it into your branch:

```
git checkout fix-<ticket-name>
git merge main
```

If git says there's a conflict, it lists the files. Open each one, find the lines between `<<<<<<<` and `>>>>>>>`, keep what's right, delete the markers, then run `git add <file>` and `git commit`. If you're not sure what to keep, ask us before you push.

## Quick reference

```
# 1. Latest release
git checkout main
git fetch upstream --tags
git merge upstream/main
git push origin main --tags
cmake --build build
ctest --test-dir build

# 2. Branch
git checkout -b fix-<ticket-name>

# 3. See the problem
./build/regservice --scenario <scenario-name>
curl -i ...                      # in a second terminal

# 4. Change, build, test
cmake --build build
ctest --test-dir build --output-on-failure

# 5. Test by hand
./build/regservice --scenario <scenario-name>
curl -i ...
./build/regservice --scenario <scenario-name> --replay
./build/regservice --scenario sample --replay

# 6. Format
clang-format -i <files you changed>

# 7. Commit and push
git add <files you changed>
git commit -m "Fix <short description>"
git push -u origin fix-<ticket-name>

# 8-10. Open the PR on GitHub, wait for green CI, submit on Blackboard
```

## Glossary

| Term | What it means |
|---|---|
| Branch | A separate line of commits. You make one per ticket so your changes stay apart from `main` until they're ready |
| Build | Turning the C++ source into a program you can run. `cmake --build build` does it, and the program ends up in `build/` |
| CI (continuous integration) | Checks GitHub runs on its own computers each time you push: build, tests, a quick run of the service, and a format check |
| clang-format | A tool that fixes spacing and braces to match the `.clang-format` file. CI fails if a file you changed isn't formatted |
| Clone | A full copy of a repo on your computer, made with `git clone` |
| CMake | The tool that sets up and runs the build. `cmake -S . -B build` sets it up and `cmake --build build` builds |
| Commit | A saved snapshot of your changes, with a message that says what you did. It stays on your computer until you push |
| Commit hash | The id of a commit, like `1f415dc`. `git log --oneline -1` shows the latest one |
| Conflict | What happens when git can't merge two sets of changes on its own, because both changed the same lines. You pick what to keep |
| ctest | The program that runs the tests. `ctest --test-dir build` runs them all |
| curl | A command-line tool that sends a request to a web service and shows the response. On Windows it's `curl.exe` |
| Endpoint | One URL the service answers, like `/enroll` or `/health` |
| Fetch | Downloading new commits from a remote without changing your files. `git fetch upstream` gets the latest release |
| Log | The file where the service writes what it did for each request: `logs/regservice.log` |
| `main` | The main branch. In your repo, it's your clean copy of the latest release |
| Merge | Combining the commits from one branch into another. `git merge upstream/main` brings the new release into your `main` |
| `origin` | The name for your private repo on GitHub. You push here |
| Pull request (PR) | A request on GitHub to merge your branch into `main`. It shows your changes and the CI results, and it's what you turn in |
| Push | Sending your commits from your computer to GitHub. `git push` sends them to `origin` |
| Release | The new version of the service we post for each assignment on the course repo's `main`, tagged `a1`, `a2` and so on |
| Remote | A copy of the repo somewhere else, like GitHub. You have two: `origin` and `upstream` |
| Replay | Running a scenario with `--replay`: the service sends the scenario's own requests, writes the log, and stops |
| Repo (repository) | A project folder plus its whole history of commits |
| Request id | The number on each request, in the `X-Request-Id` header and in the log. Use it to find the log lines for one request |
| Scenario | A file in `scenarios/` that sets the clock, the data and anything else needed to make a ticket's problem show up |
| Severity (Sev) | How urgent a ticket is, set by the team that reports it. **Sev 1**: the service is down or wrong for many people, and it needs a fix right away. **Sev 2**: something important is broken for a group of people, and it needs a fix within a day or two. **Sev 3**: a smaller problem with a workaround, fixed when there's time |
| Tag | A fixed name for one commit, like `a3`. Tags don't move, so `git checkout a3` always shows the code for Assignment 3 |
| Test | Code in `tests/` that checks one rule of the service and passes or fails |
| Ticket | A problem report from another office, in `incidents/`. Each one is a piece of work for you |
| `upstream` | The name for the course repo. You pull each new release from here and never push to it |
| Warning | A message from the compiler that something looks wrong but still builds. We build with zero warnings, and CI fails on any |
