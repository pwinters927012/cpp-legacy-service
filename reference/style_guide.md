# Code style

We follow the [Google C++ Style Guide](https://google.github.io/styleguide/cppguide.html). This page covers the parts you'll run into most. When this page and the full guide differ, the full guide wins.

`clang-format` handles spacing, braces and line length for you. Run it before you commit (see "Code style" in the README). CI runs the same check, so code that isn't formatted fails the build.

`src/legacy/` and `vendor/` are never reformatted. Leave their style alone unless a ticket asks you to change it.

## Names

| Kind | Style | Example |
|---|---|---|
| Files | lowercase with underscores | `registration_service.cpp`, `catalog.h` |
| Classes and structs | CamelCase | `RegistrationService`, `Result` |
| Functions | CamelCase | `FindSection()`, `HasHold()` |
| Local variables and parameters | lowercase with underscores | `section_id`, `seats_left` |
| Class data members | lowercase with a trailing underscore | `capacity_`, `enrolled_` |
| Struct data members | lowercase with underscores, no trailing underscore | `ok`, `code`, `message` |
| Constants | `k` then CamelCase | `kMaxCredits` |

Accessors and mutators can match the variable they get or set: `capacity()` and `set_capacity()`.

## Formatting

- Indent 2 spaces. No tabs.
- Lines stay at or under 80 characters.
- The opening brace goes on the same line as the `if`, loop or function.
- One statement per line.

## Headers

- Every header has an include guard named after its path: `SRC_CORE_CATALOG_H_`.
- Include what you use. Don't count on another header to bring something in for you.
- Order: the matching header first, then C++ standard headers, then our headers, each group separated by a blank line.

## Classes

- Data members are private. Use getters and setters when outside code needs them.
- Mark member functions that don't change the object as `const`.
- Use a constructor initializer list to set members.
- One class per header and `.cpp` pair, in `src/core/`.

## Functions

- Pass objects you only read, like `std::string` and `std::vector`, by const reference: `const std::string& term`.
- Keep functions short enough to read in one screen. If a function does three jobs, it can probably be three functions.
- Name things for what they mean, not how they're stored: `seats_left`, not `n2`.

## Comments

- Start each file with a short comment that says what it's for.
- Comment why, not what. `// Waitlist is first come, first served` helps. `// add one to count` doesn't.
- Delete commented-out code instead of leaving it in.
