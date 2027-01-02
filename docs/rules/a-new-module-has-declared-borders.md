# A new module has declared borders

> A new module says in one place **what it gives and what it may use**. Code that is there already changes nothing for this rule. It comes over step by step, when somebody works on it.

A module is a folder or a library in `src` with one duty.

## Why

A border that nobody wrote down is crossed unseen. When the simulation was first linked without window, graphics and sound code, four of its files still included the window library. Two files that it needs are in the folder for drawing, and without them the first recorded game went out of step ([`5eca8c5`](https://github.com/Draiget/scfa-re/commit/5eca8c5242)).

## How

1. **Write down before the code,** in a file [`architecture.module`](../development/architecture-guard/README.md#how-a-module-joins): its one duty, the headers that others may include, and the modules and libraries that it may use.
2. **Let the build hold it where it can:** a library of its own, which links only what it may use.
3. **Others include only its public headers.**
4. **It needs something that its border leaves out?** It says what it needs in an interface of its own, and the outer side fulfils it.
5. **Old code comes over in small steps:** one part, its border, the same result as before. A part that nobody works on stays as it is.

## Example

| | A new module for sound needs a call of the system |
|---|---|
| wrong | `#if` for each system at each place that plays a sound |
| right | the module names what it needs, and [`src/platform`](../../src/platform) has one implementation for each system |

## Guard

[`HeadlessImports.cmake`](../../cmake/HeadlessImports.cmake) holds one border, on Windows: the game without a window does not link when its simulation reaches window, graphics or sound code.

Once a module has its declaration, the [architecture guard](a-module-stays-within-its-declared-architecture.md) checks its files and includes. **Nothing finds a new module without one:** the review asks for it.

## Exception

Code that stood before this rule, until somebody declares its border.
