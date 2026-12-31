# Every name is specific

> A name says **exactly what the thing does, no more**, and nobody can take it for its neighbour. Whoever reads the **path alone**, a person or an agent, knows what the file answers for and where the next one like it belongs.

## Why

- **A search is how code is found,** by people and by AI. Repeated names cost people time and AI tokens because each match has to be opened.
- **A wide name on a narrow thing** promises what is not there. Others use it wrongly, or build the same again.
- **Names that hardly differ** hide each other: the wrong one is changed.
- **A path is the first thing that everybody sees:** in a search, a list of changes, an error. One that says nothing makes each reader open the file, and the next file is put into the wrong place.

## How

1. **As narrow as the thing itself.** It handles one case, one format or one system: the name says which one.
2. **Different from its neighbours at a glance:** the word that parts the two stands in both names.
3. **Read alone it is enough,** without the folder, the class or the code around it, for whoever finds it in a search. Could the same name stand for something else in this project? Then it says more: `linker-cache-size`, not `size`. The words that somebody would search for stand in it.
4. **The thing grows or shrinks: its name follows,** in every place that uses it. A second duty is a second thing, not a wider name.
5. **A general word stays for what is general:** only what really serves all cases may have it.
6. **One thing has one word** everywhere, in whole plain words. No empty word with no meaning of its own (examples: `misc`, `common`, `utils`, `helpers`, `new`, `first`).
7. **Named by what it is:** a folder by what lies in it, a file by its duty, a check by what has to be true, a function by what it does. Never by an order or a feeling.
8. **Files and folders in lower case with hyphens,** code in the spelling of its language. [Folders have many levels](folders-have-many-levels.md), and each level answers one question.

Statements too are literally true in the defined sense of each word, quantifiers in their logical sense, none figurative; a class by its defining property, a list only for a complete finite set, an example after the property, marked as an example, never as its bound.

| Where | Names |
|---|---|
| Files | files, folders, documents, headings, pictures |
| Code | namespaces, classes, structs, enums and their values, functions, parameters, variables, constants, macros, templates, types |
| Build | targets, options, presets, modes, functions, variables, caches |
| Checks | tests, test cases, rules, gates |
| Outside | commands, switches, environment variables, settings, log lines, messages |
| Work | scripts, workflows, jobs, steps, artifacts, branches, issues, pull requests, instructions for agents |

## Example

| Wrong | Why | Right |
|---|---|---|
| `disk` | only asks how the disk treats letters | `disk-ignores-letter-case` |
| `write`, `write-file` | which one is which? | `write-or-stop`, `write-or-report-failure` |
| `Process()` | reads one format | `ReadNinjaPlan()` |
| `cmake/first/check2.cmake` | says neither what it checks nor when | `cmake/checks/before-configure/tools/ninja-is-new-enough.cmake` |

The levels of the last path answer: which part of the project, which kind of file, before which event, what it looks at. The file says what has to be true.

## Guard

Nothing checks it yet: the review asks for it — whether each name says exactly what its thing does, and the path alone what the file answers for.

## Exception

- A name that the original game, its files or mods use stays as it is there.
- A file of the engine in [`src`](../../../src) has the name of the class or topic that it holds, in the spelling of its class. The rest of this rule holds there too.
