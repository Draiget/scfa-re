# An architecture guard reads words

> A rule about **code** that reads the project's files works on the **words** that a tokenizer cuts them into, not on a regular expression. A rule about other text, such as a page or a commit message, may use one.

## Why

A regular-expression check over every file costs more than cutting the same files into words once, and it finds words that stand in comments and texts as if they were code. A slow check is run less often.

## How

1. Take the reader of the kind of file.
2. Compare its words: a name, its place, its neighbours.
3. No reader for this kind? Write one that cuts the file in one pass, with a test of its comments and texts.

## Example

```cpp
// wrong: reads the whole text, and finds the comment "# include(x)" too
std::regex_search(text, std::regex(R"(include\()"));

// right
command.name == "include"
```

## Guard

Nothing checks it yet: the review asks for it — that no check reads a file by a regular expression.

## Exception

A case that words cannot decide is named in review with the case and why words cannot decide it; it is not added silently. Two are there: [the build of the checker](../../../tools/architecture-guard/CMakeLists.txt) takes the endings of files from the reader, which is not built yet, and [`OwnTreeTests.cpp`](../../../tests/architecture-guard/itself/OwnTreeTests.cpp) looks for readers, as no fact tells what a class derives from.
