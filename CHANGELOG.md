# Changelog

We tag each release by assignment: `a1`, `a2` and so on. Check out a tag to see the service as it was for that assignment, for example `git checkout a1`.

## 1.1.0 (a3)

- `GET /courses` takes an optional `credits` filter, like `/courses?term=2027SP&credits=4`. Leave it out to see every course for the term
- New ticket: [Course finder breaks when students type in the credits box](incidents/course-finder.md), with its scenario `course-finder`
- `reference/toc.md` adds Chapter 2 Exceptions to what you can use

## 1.0.1 (a2)

- New ticket: [Registration is down for Advising App users](incidents/registration-down.md), with its scenario `registration-down`
- `reference/toc.md` now lists releases by assignment tag
- The version is now 1.0.1. The service code is the same as 1.0.0

## 1.0.0 (a1)

First release of the registration service.

- Look up courses and sections for a term: `GET /courses`, `GET /section`
- Enroll in and drop sections: `POST /enroll`, `POST /drop`
- See a student's schedule and credit total: `GET /schedule`
- See who's on a section's waitlist: `GET /waitlist`
- Health check: `GET /health`
- Enroll checks, in order: term format, registration window, student, section, holds, prerequisites, duplicate enrollment, the 18-credit limit, then a seat or a waitlist spot
- Every response carries an `X-Request-Id` header that matches the log
- Logs go to `logs/regservice.log` and the terminal, with `--log-level` to change how much you see
- Run a scenario with `--scenario <name>`, and replay its requests with `--replay`
- `--doctor` checks your setup, `--version` prints the version
- Seed data for the Spring 2027 term in `data/`
- Tests for each class and the API, run with `ctest`
