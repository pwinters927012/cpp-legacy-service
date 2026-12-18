# Code map

You don't need to understand every file to fix one problem. Most tickets touch one or two files. Start with the three files below, follow the log, and open other files only when the trail leads there.

## Read these three first

1. `src/api/` route table: which function handles each URL. Find the endpoint from the ticket here.
2. `src/core/registration_service.cpp`: the enroll and drop rules, in order. Most tickets pass through here.
3. `logs/regservice.log` after you run the ticket's scenario. Each line names the component (the class) that wrote it.

## Folders

| Folder | What's in it | Will you edit it? |
|---|---|---|
| `src/main.cpp` | Starts everything: picks real or fake parts and starts the server | Rarely |
| `src/startup/` | Reads the command-line flags and `config.csv`, and runs the `--doctor` checks | Rarely |
| `src/api/` | The route table and one handler function per route. Handlers read the request, call the service, and build the JSON reply | Often |
| `src/core/` | The newer code: `Course`, `Section`, `Student`, `Enrollment`, `Catalog`, `Schedule`, `Result` and `RegistrationService` | Often |
| `src/legacy/` | The older registration module (`reg_legacy.h` and `reg_legacy.cpp`). Old style on purpose: fixed arrays, `char*`, globals and long functions. Some routes still go through it | Sometimes, and only as much as the ticket needs |
| `src/legacy_bridge/` | The glue between the newer code and the older module: it copies ids into the fixed-size `char` buffers the legacy functions want and reads their answers back | Sometimes |
| `src/interfaces/` | Abstract classes for things outside the service: `Clock`, `Notifier`, `HoldChecker`, `CatalogStore`, `Logger` | Rarely |
| `src/real/` | The real versions: system time, the outbox file, the CSV files, the log file | Sometimes |
| `src/fakes/` | Fake versions for tests and scenarios: a clock you set, a notifier that records sends, and so on | Rarely |
| `src/scenario/` | Reads `scenarios/<name>.csv` and sets up the fakes | Rarely |
| `tests/` | `test_runner.h` and one test file per area. Add a test here when you fix a bug | Often |
| `data/` | The CSV files the service loads: config, courses, sections, students, transcripts, enrollments, holds | Sometimes |
| `scenarios/` | One file per ticket that sets up the conditions to see the problem | No |
| `incidents/` | Ticket text | No |
| `logs/` | Created when the service runs. Not in git | No |
| `vendor/` | `httplib.h`, the HTTP library we use. Never edited | No |
| `reference/` | The style guide and what C++ you've covered by each release | No |
| `docs/` | This file and the troubleshooting table | No |

## How a request flows

This is the path one `POST /enroll` takes. Follow it in the code once, start to finish, and the rest of the service gets much less confusing.

1. A request like `POST /enroll` arrives. The route table in `src/api/` hands it to the matching handler.
2. The handler reads the query parameters and calls `RegistrationService`.
3. `RegistrationService` checks each enroll rule in order. It asks the interfaces for the time, holds and catalog data, and calls some legacy functions for seat counts and the waitlist.
4. It returns a `Result` (ok, code, message). The handler turns that into a status code and a JSON body.
5. New code writes one log line per event to `logs/regservice.log`. Legacy code prints short lines like `enroll ok` to the terminal only, so check both places.

## Real and fake parts

Each outside dependency has a real version and a fake one. Tests always use the fakes, so they give the same result every run. When you run a scenario, the clock and notifier are fake by default, and the rest are real. The first lines of the log say which parts are fake.
