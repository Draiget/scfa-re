# Architecture guard: draw the border once

<img src="pictures/first-look.svg" width="100%" alt="A part of the game says what it may use. An allowed use passes, one across the border is refused with its line. 4,323 files are checked in 0.95 seconds, a look after a change takes 0.15 seconds.">

**Say in one small file what your part of the engine may use. From then on every include that crosses the border is named with its file, its line, the reason and the way out, before the game is compiled.**

```sh
./scfa check
```

That is all there is to run. The same check looks at every pull request. The guard alone, which builds itself on the first run:

```sh
cmake -P tools/architecture-guard/Check.cmake
```

| You want to | Go to |
|---|---|
| put your own code behind a border | [How a module joins](#how-a-module-joins) |
| look up a word or a refusal | [The rules and the words](RULES.md) |
| add a rule, a language or an output | [How it grows](GROWTH.md) |
| see a whole declaration with its files | [One batch of unit motion](EXAMPLE.md) |
| know what it does not see | [Known holes](#known-holes) |

## See it on the game

Two folders bring your game to a friend over the internet: `src/remote/net` carries the bytes, `src/netlink` finds the best path. For a trial, a copy of these 45 files got a declaration of 16 lines, and they passed as they are. Then one line was added to `NetChannel.cpp`, an include of the simulation:

```text
src/remote/net/NetChannel.cpp:4: a file of the layer `remote/net` says `moho/sim/Sim.h`, a word that the layer avoids [layer-avoids-foreign-words: foreign-word]
  why:  The layer would know something that belongs further outside, and could not be used without it.
  next: Let the outer layer hand it in: as a value, or in the declaration that the program reads.
```

Of all these files two were read again for that answer.

## What you get

- **An answer, not a riddle.** Each finding has its line, `why` and `next`, and [a page](RULES.md) with every refusal, its cause and its cure.
- **A border in both directions.** Code outside a module takes only the headers that the module offers with `api`. For that the guard reads every file that git knows, or would take in, and that has an ending of C, C++ or Objective-C, in small or large letters. So no file has to join first.
- **A map that is always true.** The declaration says what each part is for and what it uses. A permission that nothing uses any more is refused too, so the file never goes stale.
- **Code that you can take out and test alone.** A part that knows only what it names can be built, tried and replaced without the rest.
- **Nobody has to know it all by heart.** A newcomer, or an AI agent, puts a file in the wrong place and is told where it belongs.
- **Room for your own checks.** A rule is one function with its samples, and it proves on them at every start that it still finds what it is for. [The examples](GROWTH.md) add a rule, a language and a limit for work, whole and compiled.

## Fast enough for every change

<img src="pictures/speed.svg" width="100%" alt="Time to check the whole engine: 0.95 seconds the first time, 0.15 seconds after a change of one file, 0.15 seconds when nothing changed.">

For this measurement the whole engine was declared as one module, a part for each folder, and only the files of that module were read. A run also reads the code around its modules, once. After that only a file that has changed is read again. No part of the game is built for it.

The report of that run, counted by area, is a map of the engine:

<img src="pictures/map-of-the-engine.svg" width="100%" alt="Ten areas of the engine and how many includes lead from each to each, 9,364 together.">

## How a module joins

It needs its declaration and one line that names it. First put the checks around files that already follow the boundaries. If an existing file crosses the wrong boundary, move that dependency to its owner. The example is a module `clock` in `tools/clock`, with a part that computes, one that says what it needs from outside, and one that draws:

```text
tools/clock/architecture.module
tools/clock/core/time/Time.h
tools/clock/core/time/Time.cpp
tools/clock/ports/Screen.h
tools/clock/adapters/console/ConsoleScreen.h
```

1. Write `tools/clock/architecture.module`. The first layer is the innermost, and a part may only use what stands above it:

   ```text
   # The clock of the example.
   module clock
   duty   Shows the time.

   layer  core
   duty   Computes, and knows no system.
   avoid  windows
   part   core/time
   duty   Adds and compares times.
   public Time.h
   header cstdint

   layer  ports
   duty   What the clock needs from outside, in its own words.
   part   ports
   duty   A place where a time is shown.
   public Screen.h
   use    core/time

   layer  adapters
   parts  apart
   duty   Ways to show a time.
   part   adapters/console
   duty   Shows it as text.
   use    ports core/time
   header iostream
   ```

2. Add `--needs=clock` in [`Check.cmake`](../../../tools/architecture-guard/Check.cmake), beside the others. The declaration and files must be visible to Git, either tracked or unignored. A discovered module without that entry or a required module without its declaration makes the run `not judged`.
3. Run the check. It names each include that nothing permits and each permission that nothing uses, until the declaration says what the code does. In the example `Time.h` includes `<cstdint>`; `Time.cpp`, `Screen.h` and `ConsoleScreen.h` include `"core/time/Time.h"`, from the root of the module; `ConsoleScreen.h` also `"ports/Screen.h"` and `<iostream>`. Declare a header `public` when another part of the module includes it. A finding that shows a wrong direction is cured in the code, not in the declaration: `outwards` cannot be permitted at all.
4. Offer what code outside the module needs. A program that shows this clock includes `"tools/clock/adapters/console/ConsoleScreen.h"`: write `api ConsoleScreen.h` at the part `adapters/console`. Every other header is the module's own, and an include of it from anywhere else in the project is refused. Tests outside the module may take in every header when a line `tests`, below `duty` of the module, names their folder from the root of the project, like `tests tests/clock`. It lies below the project's folder `tests`. The line opens the headers alone: a source, a link into the module, and a function that only a source of it defines are refused there too. That folder is for the tests of one module: no other code, the module itself included, may take in a header of it, and it may not be, hold or lie in a module or another folder of tests, of this module or of any other.
5. Write the header into the `#include` itself. Of an include by a macro outside the module, every definition of that macro in the project counts, for a text does not tell which of them the compiler sees there. When one of them may lead into the module, the include is refused. Write the header into the line, or give the other macro a name of its own.
6. Check both sides of the boundary. Exercise the module through its public headers, and plant a forbidden include to confirm that the guard refuses it. Link each part with only the targets it may use. Review the calls that the checker and the linker cannot see.

The core of a module may take in headers of the C and C++ libraries by `header`, and none of this project from outside the module. What belongs to the core follows from the first layer, the innermost: the widest folder around it that leaves another layer outside. In a module of one layer it is each folder `core`.

`module` stands in the first line that is no comment. Lines that begin with `#` are comments. One line may have several values, and one word may have several lines.

## How it works

```mermaid
flowchart TB
  start["adapters/inbound: ways to start"] --> ports
  out["adapters/outbound: tree, readers, store, report"] --> ports
  assembly["assembly: rules, readers, program"] --> start
  assembly --> out
  assembly --> run
  assembly --> checks
  run["application/run: one run, step by step"] --> ports["application/ports: what it offers and needs"]
  ports --> outcome["application/outcome: what a run ends with"]
  outcome --> rule
  checks["core/checks: the rules"] --> rule["core/rule: what a rule is, and its proof"]
  rule --> evidence["core/evidence: the facts of one module, joined"]
  evidence --> kinds["core/facts/kinds: what a row says"]
  kinds --> facts["core/facts: tables of facts"]
  facts --> model["core/model: names, paths, declaration, finding"]
```

The arrows show the order of the layers, and point inwards. A part may use only what its own `use` or that of its layer names. These permissions, the public headers of each part and the headers that it takes from outside stand in [the checker's own declaration](../../../tools/architecture-guard/architecture.module), which the checker is held to like any other module.

A run goes through its facts in this order:

1. The rules judge their own samples. A rule that does not find exactly what a sample states makes the whole run "not judged".
2. The files that git knows, and those that it would take in, come by their names. Each `architecture.module` among them is a module, and all files below its folder are the module's.
3. Each plain file, in a module or outside of all, that a reader knows by its name is read once, and every such reader writes rows of facts from it: its includes, what it defines and declares by hand, and, in a module, its words. Any other file, such as a `CMakeLists.txt`, is judged by its name and place alone and never opened. The facts of a file that has not changed since the last run come from `build/architecture-guard/facts` instead, a file in the format of [`KeptFacts.fbs`](../../../tools/architecture-guard/adapters/outbound/store/schema/KeptFacts.fbs) that is checked in full first.
4. The facts of a module are joined once with its declaration: which part each file lies in, and which file each include reaches. The code around the modules is put in order once for all of them, by the names that it says, and each module looks up its own: where that code includes, declares by hand or links to a file of the module.
5. Each rule goes through these rows and writes its findings as records. The sentences are made from the records at the very end, by the report.

## States and events

| What happens | What the check says | Exit status of the program |
|---|---|---|
| Every module keeps to its declaration | `passed`, with the counts of files, of files read, of rules and of samples | 0 |
| Something is refused | each finding with its place, cause and cure | 1 |
| No file came, or no module was found | not judged: a check that looked at nothing has shown nothing | 2 |
| A module named by `--needs` is not there | not judged, with its name | 2 |
| A module is there and not named by `--needs` | not judged, with its name | 2 |
| A file is called `architecture.module` but for the case of its letters | not judged, with the file | 2 |
| Two modules have one name | not judged, with the name | 2 |
| A file of a module, or any file of code, cannot be read, or holds a zero byte as no text does | not judged, with the file | 2 |
| Where a link outside every module leads cannot be read, or a link leads back to itself | not judged, with the link: it may show the inside of a module | 2 |
| A file that git names is no longer there | it is left out: git names a deleted file until the deletion is staged | that of the findings |
| A rule fails on its samples, or has none for one of its refusals | not judged, with the rule and the sample, and no file is read | 2 |
| The list of names is cut off | not judged | 2 |
| A file is written while it is read | its facts are used once and not kept | that of the findings |
| The kept facts are missing, not as they were written, or of another build of the checker | every file is read again | that of the findings |

When several of these come together, "not judged" outweighs a refusal: the findings are told too, and the exit status is 2.

[`CheckProjectTests.cpp`](../../../tests/architecture-guard/application/CheckProjectTests.cpp) and the tests of the adapters beside it bring about each of these.

## Decisions

| Decision | Why | Refused |
|---|---|---|
| Each module has its own declaration, beside its code | Whoever changes the module sees it. Of a new module only the name stands in a central place, so that its declaration cannot vanish unseen | one list of all modules with their parts |
| One neutral set of rules for all modules | The checker cannot be easier on itself than on others | rules of its own for the checker |
| A name from outside that no header offers is permitted by `extern`, one by one | The reviewer sees it like a `header`, and the next one is again a decision | to refuse it always, for then code that needs one could never join; to let it pass unseen |
| A pragma that nobody here knows is refused | What it does to other files is not known either | a list of the harmful ones, which the next compiler makes untrue |
| A permission that nothing uses is refused | The declaration stays the true picture, and the next dependency is again a decision | a warning |
| No exceptions | A list of exceptions grows, and nobody sees its reason later | a file or word that lets one finding pass |
| Calls are left to the linker | It knows every call; a reader of text would guess | a rule that looks for calls |
| Findings and samples are records | Two sentences can look alike and mean different things | a comparison of words |
| What is kept between runs is facts, never verdicts | A verdict also depends on the declaration and on other files | skipping files that passed before |
| It is kept in [FlatBuffers](https://flatbuffers.dev/), and only the store knows that | The schema is the one source of the format, the library checks a file before the first read, and the facts are read where they lie | a format and a reader of our own |
| Work is told in counts | They are the same on every computer | times |

## Known holes

| What it does not see | What could happen | What helps meanwhile |
|---|---|---|
| Macros that write an include, a name or a call | A dependency hidden in a macro of another part | An include by a macro is refused. Separate link targets can catch a call to an unavailable part |
| A function or an Objective-C class of another part that is declared by hand without `extern`, and used, in a module that does not link its parts apart | A dependency that nobody declared | Link each part with only what it uses, as [the checker's `CMakeLists.txt`](../../../tools/architecture-guard/CMakeLists.txt) does |
| What a module of the C++ language brings, in a file of a module with a declaration: `import`, `export module` | Nothing: a file that says so is refused, and cannot join yet | Take in headers. The reader has to learn how a name leads to files first |
| `import clock.time;` in code outside | It takes in what a file exports under that name. An `import` of a header is judged like an include of it | Nothing today: no file of a module may export a name |
| An include outside a module by a macro that the build defines with `-D`, or that a library defines or takes in, also when the project itself defines one of that name as something else | It takes in a header that the module keeps to itself | An include by a macro that the code of the project defines is followed, and refused when its parts are put together. Reading the change for the rest |
| A header of a module that the build takes in, by `-include` or a precompiled header, or that a file without a reader names | It takes in a header that the module keeps to itself | Reading the change of the build |
| Code outside a module that declares a function of it by hand without `extern`, announces an Objective-C class of it with `@class`, or has a copy of a class of it | It calls past the module's `api` | Reading the change |
| Code outside a module that calls it from an `__asm { }` block of MSVC, or names as the linker does a constructor, an operator, an instance of a template or a function that the compiler makes by itself, or puts the name together from `R"(...)"` texts | It calls past the module's `api` | Reading the change. The name of any other function or variable is judged, with or without `__imp_` and also when it is put together from plain texts: in `asm("...")`, in an attribute, in a pragma for the linker |
| A file of code that git does not list: in a project of its own inside this one, ignored, or written by the build | It takes in a header that the module keeps to itself | Reading the change of `.gitmodules`, of `.gitignore` or of what writes the file |
| An include outside a module that only may mean a header of its `api`, as another file of that name is there too | The `api` counts as used, though nobody may need it any more | Write the longer path into the include |
| `<namepool.h>` outside a module that has a `NamePool.h` | On a disk that does not tell letters apart by their size it takes in that header | Nothing here: a name without a folder in `<>` is taken for a library's unless the letters are the same. Where the disk tells them apart, the file does not compile |
| A target of the game that compiles a source of a module or of its tests, or that is linked with one of them | Its inside, or its tests, would become a part of the game | The checker has a build of its own, which the build of the game does not take in. For another module: reading the change of the build |
| A function that is looked up by its name while the program runs (`dlsym`, `GetProcAddress`) | A dependency that neither the check nor the linker sees | Reading the change |
| The names of files | `avoid` holds for what files say, not for how they are called | Reading the change. A name in an include is judged |
| Trigraphs, as in `??=include` | An include that is not seen | C++ has none since C++17, and the compilers pass over them |
| A name of the standard library or of another part that came through a permitted header | The code uses a header or a part that it does not name | Whether it builds with every compiler. For another part: reading the change |
| A header that stands under a condition of the preprocessor | It must be declared for every system, also where it is not taken | Nothing is missed: all branches are read |
| A permission of a layer holds for each of its parts | One of them may use what only another needs | Declare `use` and `header` at the part |
| A file whose content changed and whose size, times and number in the file system did not | Kept facts would be used once more | A new checkout, as on GitHub, keeps none. Here: `cmake -E rm build/architecture-guard/facts` |
| A comment that names what the layer avoids | Nothing: the program does not depend on it | Comments may explain what the code must not know |
| Files of C++ that lie directly in the folder of a module | A module that has some cannot declare itself: they belong to no part and are refused | Move them into a part first |
| A file outside the module whose path ends like an include of the module | A search path of the compiler that leads there first takes that file, and the check counts the module's own | Reading the change of a search path. Two files of the module that fit one include are refused, unless the include is in quotes and one of them lies beside the file that has it |
| A header of the system with the same name as a file of the module | In the module the include is refused, and no permission helps. Outside, `<time.h>` passes beside a `Time.h` of the module, and only the same letters, `<Time.h>`, are refused | Give the file of the module another name |
| `__declspec(allocate(...))` and `__attribute__((section(...)))` | Data of two parts meet in one section of the program, and nobody declared it | Reading the change |
| Files of a language without a reader, such as `.hlsl`, `.lua` or the `CMakeLists.txt` of a part | They are refused inside a part. Outside the parts `file` names them, and what they depend on is not judged | Reading the change |

## How to change it

- To add something, take [the page about growth](GROWTH.md): no inner layer changes for it.
- After a change of a rule or a word, write its page anew with `cmake -P tools/architecture-guard/Check.cmake page`. A test compares the two.
- A check is never made weaker so that a change passes. When a rule is wrong, change it in a pull request of its own, with a sample that shows the mistake and all the old samples still in place.

## What holds the checker itself

The tests of the guard hold it to what it promises. It has a declaration like every other module. Its tests take the parts and the permissions from the declaration, so a part that is added is tried like the others:

| Fault in the checker | What refuses it |
|---|---|
| An include against a direction | [`OwnTreeTests.cpp`](../../../tests/architecture-guard/itself/OwnTreeTests.cpp) plants one for every ordered pair of parts, and compares what passes with the declaration |
| A function of another part, declared by hand and called | the linker: each part is linked with only what it uses. [`calls-by-hand`](../../../tests/architecture-guard/calls-by-hand/) plants a call for every forbidden pair, and one for every permitted pair |
| A link in the build that the declaration does not permit | `OwnTreeTests.cpp` compares the declaration with what CMake says each part is linked with, and sees a link that is planted there |
| A word that a layer avoids | the check itself. The tests plant each of the words in each part |
| A file outside the parts, a header or a permission too much | the check itself. The tests plant one of each |
| A rule or a reader that is written and not started | the word `collects` in the declaration of `assembly`, for a part of its own. `OwnTreeTests.cpp` counts those in the code, for one more in a part that is there |
| A file that is judged and not compiled, or a header that lives on what another one includes before it | [`CMakeLists.txt`](../../../tools/architecture-guard/CMakeLists.txt) compiles every source that the reader of C++ reads and each header alone. A source named for one system, `*Posix.cpp` or `*Windows.cpp`, is compiled there: the tests run on each. [`parts-in-the-build`](../../../tests/architecture-guard/parts-in-the-build/) plants a file of each ending |
| A rule that overlooks something | its samples. [`ProofTests.cpp`](../../../tests/architecture-guard/core/rule/ProofTests.cpp) lets each rule overlook each of its refusals in turn, and the proof must fail |
| A case that is skipped, so that it shows nothing | [`CMakeLists.txt`](../../../tests/architecture-guard/CMakeLists.txt) of the tests makes the run fail for it, and plants the line that GoogleTest writes then |
| A kept fact that comes back with another value, or a file of an older schema that is read | [`FlatBuffersStoreTests.cpp`](../../../tests/architecture-guard/adapters/store/FlatBuffersStoreTests.cpp) compares every member of every kind without the list that the store goes by, and plants another version |
| A test that is deleted, or whose file is not compiled | [`RunTests.cmake`](../../../tests/architecture-guard/RunTests.cmake) compares the tests of the program with [`cases.txt`](../../../tests/architecture-guard/cases.txt) |
| A program that is linked with the rules and so reaches the headers inside the checker | [`parts-in-the-build`](../../../tests/architecture-guard/parts-in-the-build/): the target of all parts hands on no folder and no library |
| Work that is done twice: a file looked at, read or asked for its state again | [`CheckProjectTests.cpp`](../../../tests/architecture-guard/application/CheckProjectTests.cpp) counts each, in a first run and in one that finds nothing changed |
| Kept facts that answer otherwise than a new reading | the same tests compare each such run with one that starts from nothing: findings, hindrances and counts |
| A page or a file that the tests read, and whose change does not start them | [`WatchedFiles.h`](../../../tests/architecture-guard/project-on-disk/WatchedFiles.h): the tests read the project only through it, and it fails for a file that their workflow does not list |
| The checker, its tests or a declaration is changed so that it lets more through | [`pr-guards.js`](../../../.github/scripts/pr-guards.js): the pull request waits for a maintainer |

[One workflow](../../../.github/workflows/architecture-guard.yml) runs the check for every pull request. A merge waits for it only once a maintainer has made it a required check. [Another](../../../.github/workflows/architecture-guard-tests.yml) runs the tests on Linux, Windows and macOS when the checker changes. It does not start for other code that the checker reads, for that is nearly every file of the game: the first workflow judges each such change, and one text has one verdict on every system. To run them here:

```sh
cmake -P tests/architecture-guard/RunTests.cmake
```
