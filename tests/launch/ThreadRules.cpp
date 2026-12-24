// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
/**
 * A static object that owns a thread is never destroyed: it has `[[clang::no_destroy]]`.
 *
 * At its end a program destroys its static objects, and the destructor of such a one waits for its thread. On Windows
 * exit() holds a lock of the C library meanwhile, and a thread that comes to a function's static object for the first
 * time needs the same lock. Then both wait for ever: the game or a test has done its work, and its process stays. It
 * happens by chance, when the thread has only just begun. The system ends the threads and takes the memory anyway.
 *
 * An object whose destructor has work to do is stopped before the end instead, by a function that the program calls and
 * that the comment above the object names:
 *
 *     // Stopped before the end by `ONLINE_Shutdown`.
 *
 * Or it is joined at the end, and its threads come to no such object, because the thread that starts them hands over
 * all that they need. The comment gives the call that makes it and the call that takes it, and both have to stand in
 * the code of the file:
 *
 *     // On Windows its threads build no static object: `PlacementFor(role)`, `Place(placement);`.
 *
 * That is not enough for a thread that still has a job when the program ends: the job may come to such a static object.
 *
 * The function that stops an object is not one that is given to atexit: exit() calls it under the same lock. A fault
 * that is known and not cured yet has the link of its issue there.
 *
 * The rule reads the text of src. It follows members by the name of their class, in the same file, in a header that the
 * file includes, or where only one class has the name. A pointer or a reference owns nothing. It does not
 * follow base classes, nor `Type name(...)` outside of a function, which looks like the declaration of one.
 */

#include "Rules.h"

#include <algorithm>
#include <map>
#include <set>
#include <string_view>

using namespace rules;

namespace
{
  struct Token
  {
    std::string text;
    int line = 0;
  };

  /** The names and signs of a C++ text without comments, literals and lines of the preprocessor. */
  std::vector<Token> Tokens(
    const std::string& text
  )
  {
    std::vector<Token> tokens;
    int line = 1;
    bool first = true; // on its line
    const auto word = [](const char letter) {
      return std::isalnum(static_cast<unsigned char>(letter)) != 0 || letter == '_';
    };
    for (std::size_t at = 0; at < text.size();) {
      const char sign = text[at];
      std::size_t end = at + 1;
      if (sign == '\n') {
        first = true;
        ++line;
        ++at;
        continue;
      }
      if (std::isspace(static_cast<unsigned char>(sign)) != 0) {
        ++at;
        continue;
      }
      if (text.compare(at, 2, "//") == 0) {
        end = text.find('\n', at);
      } else if (text.compare(at, 2, "/*") == 0) {
        end = text.find("*/", at + 2);
        end += end == std::string::npos ? 0 : 2;
      } else if (sign == '#' && first) {
        do {
          end = text.find('\n', end + 1);
        } while (end != std::string::npos && text[end - 1] == '\\');
      } else if (text.compare(at, 2, "R\"") == 0) {
        const std::size_t open = text.find('(', at);
        end = open == std::string::npos ? open : text.find(")" + text.substr(at + 2, open - at - 2) + "\"", open);
        end += end == std::string::npos ? 0 : open - at;
      } else if (sign == '"' || (sign == '\'' && (at == 0 || !word(text[at - 1])))) { // not the ' in 1'000
        while (end < text.size() && text[end] != sign && text[end] != '\n') {
          end += text[end] == '\\' ? 2 : 1;
        }
        ++end;
      } else {
        while (word(sign) && end < text.size() && word(text[end])) {
          ++end;
        }
        tokens.push_back({text.substr(at, end - at), line});
      }
      first = false;
      end = std::min(end, text.size());
      line += static_cast<int>(std::count(
        text.begin() + static_cast<std::ptrdiff_t>(at), text.begin() + static_cast<std::ptrdiff_t>(end), '\n'
      ));
      at = end;
    }
    return tokens;
  }

  /** `Type name` as it stands in a class, in a namespace or, with `static`, in a function. */
  struct Declaration
  {
    std::vector<std::string> types; ///< the names in its type
    std::string name;
    int line = 0;
    bool kept = false; ///< has no_destroy
  };

  struct Class
  {
    std::string file;
    std::vector<Declaration> members;
  };

  struct Code
  {
    std::multimap<std::string, Class> classes; ///< by name, a nested one that is defined outside as `Outer::Inner`
    std::map<std::string, std::vector<Declaration>> statics; ///< by file
    std::map<std::string, std::set<std::string>> includes;   ///< by file, the names of the headers without folders
  };

  /** Reads a declaration, the tokens before its `=`, `{`, `(` or `;`. `types` stays empty when it owns nothing. */
  Declaration ReadDeclaration(
    const std::vector<Token>& tokens
  )
  {
    Declaration read;
    static const std::set<std::string> words = {
      "static", "inline", "const", "constinit", "constexpr", "mutable", "public", "private", "protected"
    };
    static const std::set<std::string> others = {
      "using",
      "typedef",
      "friend",
      "return",
      "extern",
      "weak_ptr",
      "enum",
      "class",
      "struct",
      "operator",
      "thread_local"
    };
    int attribute = 0;
    int colons = 0;
    for (const Token& token : tokens) {
      colons = token.text == ":" ? std::max(colons, 0) + 1 : -std::max(colons, 0); // negative at the token after them
      if (token.text == "[") {
        ++attribute;
      } else if (token.text == "]") {
        --attribute;
      } else if (attribute > 0) {
        read.kept |= token.text == "no_destroy";
      } else if (token.text == "*" || token.text == "&" || others.contains(token.text)) {
        return {};
      } else if (
        (std::isalpha(static_cast<unsigned char>(token.text[0])) != 0 || token.text[0] == '_') &&
        !words.contains(token.text)
      ) {
        std::string name = token.text;
        if (colons == -2 && !read.types.empty()) { // only the last name of a::b::C is the type
          if (
            read.types.back() == "std" &&
            (name == "thread" || name == "jthread" || name == "future" || name == "shared_future")
          ) {
            // Not fa::thread, which detaches its thread and waits for none. The future of std::async waits as well.
            name = "std::thread";
          }
          read.types.pop_back();
        }
        read.types.push_back(name);
        read.line = token.line;
      }
    }
    if (read.types.size() < 2) {
      return {};
    }
    read.name = read.types.back();
    read.types.pop_back();
    return read;
  }

  void ReadCode(
    Code& code,
    const std::string& file,
    const std::string& text
  )
  {
    for (const auto& [line, words] : Lines(text)) {
      if (words.starts_with("#include")) {
        const std::size_t end = words.find_last_of("\">");
        const std::size_t begin = words.find_last_of("/\"<", end == 0 ? 0 : end - 1);
        code.includes[file].insert(words.substr(begin + 1, end - begin - 1));
      }
    }
    enum class Kind
    {
      Namespace,
      Class,
      Other,
      Value ///< the braces of `Type name{...}`: the statement goes on after them
    };
    struct Scope
    {
      Kind kind = Kind::Namespace;
      Class* members = nullptr;
      std::string name;      ///< of the class
      bool isStatic = false; ///< the object behind the class, `static struct {...} object;`
    };
    std::vector<Scope> scopes{{}};
    std::vector<Token> statement;
    int round = 0;       // open parentheses
    bool called = false; // the statement has had one
    bool set = false;    // it has had its `=`
    bool done = false;   // its declaration is read
    const auto read = [&] {
      const Scope& scope = scopes.back();
      const bool isStatic = std::ranges::any_of(statement, [](const Token& token) {
        return token.text == "static";
      });
      if (done || statement.empty() || (scope.kind != Kind::Class && scope.kind != Kind::Namespace && !isStatic)) {
        return;
      }
      done = true;
      // `Type name(...)` is a function, but with `static` in a function's body it is an object.
      if (called && scope.kind != Kind::Other) {
        return;
      }
      if (Declaration declaration = ReadDeclaration(statement); !declaration.types.empty()) {
        if (scope.kind == Kind::Class && !isStatic) {
          scope.members->members.push_back(declaration);
        } else {
          code.statics[file].push_back(declaration);
        }
      }
    };
    const auto next = [&] {
      statement.clear();
      called = set = done = false;
    };
    for (const Token& token : Tokens(text)) {
      if (token.text == "(") {
        called |= !set;
        read();
        ++round;
      } else if (token.text == ")") {
        round = std::max(0, round - 1);
      } else if (token.text == "{") {
        Scope inner{Kind::Other, nullptr, ""};
        const auto has = [&](const std::string_view word) {
          return std::ranges::find(statement, word, &Token::text);
        };
        const auto kind = std::ranges::find_if(statement, [](const Token& one) {
          return one.text == "class" || one.text == "struct";
        });
        if (
          round == 0 && !called && !set && (has("namespace") != statement.end() || has("extern") != statement.end())
        ) {
          inner.kind = Kind::Namespace;
        } else if (round == 0 && !called && !set && kind != statement.end() && has("enum") == statement.end()) {
          std::string name;
          std::string outer;
          for (auto word = kind + 1; word != statement.end(); ++word) {
            const bool isOf = word->text == ":" && word + 1 != statement.end() && (word + 1)->text == ":";
            if (isOf) {
              outer = std::exchange(name, "") + "::";
              ++word;
            } else if (word->text == ":" || word->text == "final") {
              break;
            } else if (std::isalpha(static_cast<unsigned char>(word->text[0])) != 0) {
              name = word->text;
            }
          }
          if (name.empty()) {
            name = "class in line " + std::to_string(token.line);
          }
          inner = {Kind::Class, &code.classes.emplace(outer + name, Class{file, {}})->second, name};
          inner.isStatic = has("static") != statement.end();
        } else if (round > 0 || set || (!called && !statement.empty() && scopes.back().kind != Kind::Other)) {
          read();
          inner.kind = Kind::Value;
        } else if (!called && std::ranges::find(statement, "static", &Token::text) != statement.end()) {
          read();
          inner.kind = Kind::Value;
        }
        scopes.push_back(inner);
        if (inner.kind != Kind::Value) {
          next();
          round = 0;
        }
      } else if (token.text == "}") {
        const Kind kind = scopes.back().kind;
        const std::string name = scopes.back().name;
        const bool isStatic = scopes.back().isStatic;
        if (scopes.size() > 1) {
          scopes.pop_back();
        }
        if (kind != Kind::Value) {
          next();
        }
        if (kind == Kind::Class) {
          if (isStatic) {
            statement.push_back({"static", token.line});
          }
          statement.push_back({name, token.line}); // `struct Name {...} object;`
        }
      } else if (token.text == ";" && round == 0 && scopes.back().kind != Kind::Value) {
        read();
        next();
      } else if (round == 0 && scopes.back().kind != Kind::Value) {
        if (token.text == "=") {
          read();
          set = true;
        } else if (!set && !called) {
          statement.push_back(token);
          const bool label = statement.size() == 2 && token.text == ":" &&
            (statement[0].text == "public" || statement[0].text == "private" || statement[0].text == "protected");
          if (label) {
            next();
          }
        }
      }
    }
  }

  /** The class that `type` means in `file`, inside the class `outer`, or null. */
  const Class* Find(
    const Code& code,
    const std::string& type,
    const std::string& file,
    const std::string& outer
  )
  {
    if (const auto inner = code.classes.find(outer + "::" + type); !outer.empty() && inner != code.classes.end()) {
      return &inner->second;
    }
    const auto [begin, end] = code.classes.equal_range(type);
    const Class* included = nullptr;
    int count = 0;
    for (auto one = begin; one != end; ++one) {
      if (one->second.file == file) {
        return &one->second;
      }
      const auto headers = code.includes.find(file);
      const std::string name = one->second.file.substr(one->second.file.find_last_of('/') + 1);
      if (headers != code.includes.end() && headers->second.contains(name)) {
        included = &one->second;
      }
      ++count;
    }
    return included != nullptr ? included : (count == 1 ? &begin->second : nullptr);
  }

  /** The names and signs of the code with one space between them, whatever its layout is. */
  std::string OneLine(
    const std::string& text
  )
  {
    std::string line = " ";
    for (const Token& token : Tokens(text)) {
      line += token.text + ' ';
    }
    return line;
  }

  /** Whether the comment above `line` says why the object may be destroyed. What it says wrongly goes to `wrong`. */
  bool Explained(
    const Texts& texts,
    const std::string& file,
    const int line,
    std::string& wrong
  )
  {
    const auto lines = Lines(texts.at(file));
    std::string comment;
    for (int above = line - 1; above > 0; --above) {
      const std::string& text = lines[static_cast<std::size_t>(above) - 1].second;
      const std::size_t begin = text.find_first_not_of(' ');
      if (begin == std::string::npos || text.compare(begin, 2, "//") != 0) {
        break;
      }
      comment = text.substr(begin + 2) + comment;
    }
    static const std::regex issue(R"(https://github\.com/Draiget/scfa-re/issues/\d+)");
    static const std::regex stop(R"(Stopped before the end by `(\w+)`)");
    if (std::regex_search(comment, issue)) {
      return true;
    }
    std::smatch named;
    static const std::regex given(R"(On Windows its threads build no static object: `([^`]+)`, `([^`]+)`)");
    if (std::regex_search(comment, named, given)) {
      const std::string code = OneLine(texts.at(file));
      for (const std::size_t part : {1U, 2U}) {
        const std::string snippet = OneLine(named[part]);
        if (snippet == " " || !code.contains(snippet)) { // Tokens passes over the text of strings
          wrong =
            ". The file has no `" + named[part].str() + "` any more, by which its threads are given what they need";
          return false;
        }
      }
      return true;
    }
    if (!std::regex_search(comment, named, stop)) {
      return false;
    }
    const std::string call = named[1].str() + '(';
    bool called = false;
    for (const auto& [other, text] : texts) {
      if (text.contains("atexit(" + named[1].str()) || text.contains("atexit(&" + named[1].str())) {
        wrong = ". " + named[1].str() + " is given to atexit in " + other + ", which is the same fault";
        return false;
      }
      for (std::size_t at = text.find(call); at != std::string::npos && !called; at = text.find(call, at + 1)) {
        // A call has no type before it, and stands on one line.
        const std::size_t before = at == 0 ? at : text.find_last_not_of(' ', at - 1);
        const bool typed = at > 0 && before != std::string::npos && before + 1 < at &&
          (std::isalnum(static_cast<unsigned char>(text[before])) != 0 || text[before] == '_');
        const std::size_t end = text.find(';', at);
        const std::size_t line = text.find('\n', at);
        called =
          !typed && end != std::string::npos && text[end - 1] == ')' && (line == std::string::npos || end < line);
      }
    }
    wrong = called ? "" : ". Nobody calls " + named[1].str() + "()";
    return called;
  }

  /** Every static object in src that owns a thread and is destroyed. */
  Breaches ThreadsJoinedAtTheEnd(
    const Texts& texts
  )
  {
    Code code;
    for (const auto& [file, text] : texts) {
      if (file.starts_with("src/")) {
        ReadCode(code, file, text);
      }
    }
    std::set<const Class*> owners;
    const auto owns = [&](const Declaration& declaration, const std::string& file, const std::string& outer) {
      return std::ranges::any_of(declaration.types, [&](const std::string& type) {
        return type == "std::thread" || (type != "thread" && owners.contains(Find(code, type, file, outer)));
      });
    };
    for (std::size_t before = 1; before != owners.size();) {
      before = owners.size();
      for (const auto& [name, one] : code.classes) {
        if (!owners.contains(&one) && std::ranges::any_of(one.members, [&](const Declaration& member) {
          return owns(member, one.file, name);
        })) {
          owners.insert(&one);
        }
      }
      if (owners.empty()) {
        break;
      }
    }
    Breaches breaches;
    for (const auto& [file, statics] : code.statics) {
      for (const Declaration& object : statics) {
        std::string wrong;
        if (!object.kept && owns(object, file, "") && !Explained(texts, file, object.line, wrong)) {
          breaches.push_back(
            {file,
             object.line,
             object.name + " owns a thread and is destroyed at the end of the program" + wrong,
             "on Windows the program can stand for ever then, after all its work: exit() holds the lock that the "
             "thread needs",
             "Write [[clang::no_destroy]] before it. If its destructor has work to do, stop it before the end and say "
             "above it "
             "`Stopped before the end by ...` with the name of the function"}
          );
        }
      }
    }
    return breaches;
  }

  /**
   * Every place in src that starts a thread, and what it does (issue #959).
   *
   * A start is `std::thread`, `std::jthread`, `std::async`, `pthread_create`, `CreateThread`, `_beginthreadex`,
   * `SDL_CreateThread`, `fa::thread`, or `emplace_back` on a `std::vector<std::thread>` (the pools). A row names
   * the start by its file and the tokens of its line up to the `(` that starts it, in file order. `asks` is the
   * placement its thread's function really makes at its start (`PlaceCurrentThread`, `SetThreadWork`,
   * `PlaceNetworkThread`, `SetThreadPriority`, or `PlaceThisThreadOnce` for netlink's own sender thread), token
   * for token; empty asks nothing, and `why` says why. To start a thread: add its row here, place the thread at
   * the start of its function or write in `why` why it asks for nothing, and keep the rows of its file in order.
   */
  struct ThreadStartRow
  {
    const char* file;
    const char* snippet; ///< the tokens of the start's line, up to and including its `(`
    const char* work;    ///< frame, simulation, network, sound, loader, or not placed yet
    const char* asks;    ///< the placement calls expected, token for token, `;` between them; empty asks nothing
    const char* why;     ///< why it asks for nothing, when asks is empty
  };

  const ThreadStartRow kThreadStarts[] = {
    {"src/editor/doc/EdDocument.cpp",
     "mThread = std : : thread (",
     "loader",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/editor/doc/EdDocument.cpp",
     "mThread = std : : thread (",
     "loader",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/editor/doc/EdFafApi.cpp",
     "mThreads . emplace_back (",
     "network",
     "",
     "starts a callable handed in by the caller; the caller's function owns placement, and nothing asks at this start"},
    {"src/editor/doc/EdFafApi.cpp",
     "mThreads . emplace_back (",
     "network",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/editor/doc/EdVault.cpp",
     "mThread = std : : thread (",
     "loader",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/editor/graph/EdTextureGraph.cpp",
     "pool . emplace_back (",
     "loader",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/editor/terrain/EdFieldCore.cpp",
     "workers_ . emplace_back (",
     "loader",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/headless/LiveLockstep.cpp",
     "live - > ticker = std : : thread (",
     "network",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/headless/SimProbe.cpp",
     "gProbe . thread = std : : thread (",
     "simulation",
     "SetThreadPriority ( : : GetCurrentThread ( ) , THREAD_PRIORITY_BELOW_NORMAL )",
     ""},
    {"src/headless/SimProbeLua.cpp",
     "mThread = std : : thread (",
     "simulation",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/moho/app/LauncherLibrary.cpp",
     "job - > thread = std : : thread (",
     "loader",
     "",
     "starts a callable handed in by the caller; the caller's function owns placement, and nothing asks at this start"},
    {"src/moho/app/LauncherUpdates.cpp",
     "task . thread = std : : thread (",
     "loader",
     "",
     "starts a callable handed in by the caller; the caller's function owns placement, and nothing asks at this start"},
    {"src/moho/app/NetworkTray.cpp",
     "mThread = std : : thread (",
     "network",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/moho/app/OnlineLauncher.cpp",
     "gClosingViewer = std : : async (",
     "loader",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/moho/app/OnlineLauncher.cpp",
     "s . iceThread = std : : thread (",
     "network",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/moho/app/OnlineLauncher.cpp",
     "std : : thread (",
     "frame",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/moho/app/OnlineLauncher.cpp",
     "std : : thread (",
     "frame",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/moho/app/OnlineLauncher.cpp",
     "job - > worker = std : : thread (",
     "network",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/moho/app/SteamStatus.cpp",
     "s . retry = std : : async (",
     "network",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/moho/app/UserWorkerPool.cpp",
     "threads . emplace_back (",
     "frame",
     "PlaceCurrentThread ( placement ) ; PlacementFor ( EThreadRole :: UserWorker",
     ""},
    {"src/moho/app/WinMain.cpp",
     "HANDLE thread = : : CreateThread (",
     "loader",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/moho/audio/AudioEngine.cpp",
     "readers . emplace_back (",
     "sound",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/moho/audio/AudioEngine.cpp",
     "std : : thread creator (",
     "sound",
     "",
     "initializes COM at its start; no placement call"},
    {"src/moho/audio/CUserSoundManager.cpp",
     "early . builder = std : : thread (",
     "sound",
     "",
     "sets only its name at its start; no placement call"},
    {"src/moho/lua/ScriptChunkCache.cpp",
     "mWriter = std : : thread (",
     "loader",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/moho/lua/ScriptChunkCache.cpp",
     "mHelpers . emplace_back (",
     "loader",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/moho/movie/sfd/IndependentSfdBackend.cpp",
     "s . worker = std : : thread (",
     "sound",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/moho/net/CNetUDPConnector.cpp",
     "fa : : thread (",
     "network",
     "SetThreadPriority ( : : GetCurrentThread ( ) , 2 )",
     ""},
    {"src/moho/net/CReplayClient.cpp",
     "auto * const worker = new ( std : : nothrow ) fa : : thread (",
     "network",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/moho/net/LauncherLink.cpp", "mSocketThread = std : : thread (", "network", "PlaceNetworkThread ( )", ""},
    {"src/moho/net/NetlinkPeers.cpp", "mTicker = std : : thread (", "network", "PlaceNetworkThread ( )", ""},
    {"src/moho/render/EnvPrefilter.cpp",
     "workers [ static_cast < std : : size_t > ( face ) ] = std : : thread (",
     "loader",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/moho/render/HitMarks.cpp",
     "mListsComing = std : : async (",
     "loader",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/moho/render/font/MsdfFontCook.cpp",
     "pool . emplace_back (",
     "loader",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/moho/render/font/MsdfFontRegistry.cpp",
     "registry . mThread = std : : thread (",
     "loader",
     "SetThreadPriority ( : : GetCurrentThread ( ) , THREAD_PRIORITY_BELOW_NORMAL )",
     ""},
    {"src/moho/render/lights/LightFeeds.cpp",
     "gWarmup . threads . emplace_back (",
     "loader",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/moho/render/lights/LightTextureCache.cpp",
     "gWorker . thread = std : : thread (",
     "loader",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/moho/render/textures/UiTexturePrefetch.cpp",
     "std : : thread (",
     "loader",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/moho/resource/ResourceManager.cpp",
     "std : : thread (",
     "loader",
     "SetThreadPriority ( : : GetCurrentThread ( ) , THREAD_PRIORITY_BELOW_NORMAL )",
     ""},
    {"src/moho/resource/ResourceManager.cpp",
     "mPrefetchThread . reset ( new fa : : thread (",
     "loader",
     "SetThreadPriority ( : : GetCurrentThread ( ) , THREAD_PRIORITY_IDLE )",
     ""},
    {"src/moho/sim/CWldSessionLoaderImpl.cpp",
     "mThread = std : : thread (",
     "loader",
     "",
     "sets only its name and FP precision at its start; no placement call"},
    {"src/moho/sim/DesyncRecorder.cpp",
     "mImpl - > mThread = std : : thread (",
     "loader",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/moho/sim/DesyncTelemetry.cpp",
     "std : : thread (",
     "loader",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/moho/sim/RRuleGameRules.cpp",
     "state . prepareThread = std : : thread (",
     "loader",
     "",
     "sets only its name at its start; no placement call"},
    {"src/moho/sim/ReplayTimeline.cpp",
     "sCompressThread = new std : : thread (",
     "loader",
     "SetThreadPriority ( : : GetCurrentThread ( ) , THREAD_PRIORITY_BELOW_NORMAL )",
     ""},
    {"src/moho/sim/SimDriver.cpp",
     "mCreateSimThread = new fa : : thread (",
     "simulation",
     "PlaceCurrentThread ( EThreadRole :: Sim )",
     ""},
    {"src/moho/sim/SimDriver.cpp",
     "mSimThread = new fa : : thread (",
     "frame",
     "PlaceCurrentThread ( EThreadRole :: Issue )",
     ""},
    {"src/moho/sim/SimSyncData.inl",
     "prepared . builder = std : : thread (",
     "loader",
     "",
     "sets only FP precision and its name at its start; no placement call"},
    {"src/moho/sim/SimWorkerPool.cpp",
     "threads . emplace_back (",
     "simulation",
     "PlaceCurrentThread ( placement ) ; PlacementFor ( EThreadRole :: Sim",
     ""},
    {"src/moho/sim/WldSessionInfo.cpp",
     "worker = new ( std : : nothrow ) fa : : thread (",
     "loader",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/moho/terrain/CWldTerrainRes.cpp",
     "helpers . threads . emplace_back (",
     "loader",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/netlink/Link.cpp", "mThread = std : : thread (", "network", "PlaceThisThreadOnce ( placer )", ""},
    {"src/online/ControlService.cpp",
     "mThread = std : : thread (",
     "network",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/online/DiscordPresence.cpp",
     "worker_ = std : : thread (",
     "network",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/online/FafAuth.cpp",
     "mThreads . emplace_back (",
     "network",
     "",
     "starts a callable handed in by the caller; the caller's function owns placement, and nothing asks at this start"},
    {"src/online/FafChat.cpp",
     "mThread = std : : thread (",
     "network",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/online/FafServerSession.cpp",
     "mThread = std : : thread (",
     "network",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/online/HostReach.cpp",
     "std : : thread (",
     "network",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/online/HostedGame.cpp",
     "game - > mThread = std : : thread (",
     "network",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/online/LauncherHandoff.cpp",
     "mReader = std : : thread (",
     "network",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/online/PhoneShare.cpp",
     "connection . thread = std : : thread (",
     "network",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/online/PhoneShare.cpp",
     "impl - > acceptThread = std : : thread (",
     "network",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/online/PhoneShare.cpp",
     "impl - > announceThread = std : : thread (",
     "network",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/online/ReplayRelay.cpp",
     "mThread = std : : thread (",
     "network",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/online/ReplayRelay.cpp",
     "mThread = std : : thread (",
     "network",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/platform/posix/ClientMainPosix.cpp",
     "std : : thread (",
     "loader",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/platform/posix/ClientMainPosix.cpp",
     "std : : thread (",
     "frame",
     "",
     "Android shim runs the client on this thread; RunClient places the main thread inside, nothing asks here"},
    {"src/platform/posix/FpEnvPosix.cpp",
     "return __real_pthread_create (",
     "not placed yet",
     "",
     "wrapper only forwards the routine (and sets the sim FP environment); the routine's own row owns its placement"},
    {"src/platform/posix/FpEnvPosix.cpp",
     "const int result = __real_pthread_create (",
     "not placed yet",
     "",
     "wrapper only forwards the routine (and sets the sim FP environment); the routine's own row owns its placement"},
    {"src/platform/posix/FpEnvPosix.cpp",
     "return : : pthread_create (",
     "not placed yet",
     "",
     "wrapper only forwards the routine (and sets the sim FP environment); the routine's own row owns its placement"},
    {"src/platform/posix/FpEnvPosix.cpp",
     "return : : pthread_create (",
     "not placed yet",
     "",
     "wrapper only forwards the routine (and sets the sim FP environment); the routine's own row owns its placement"},
    {"src/platform/posix/FpEnvPosix.cpp",
     "const int result = : : pthread_create (",
     "not placed yet",
     "",
     "wrapper only forwards the routine (and sets the sim FP environment); the routine's own row owns its placement"},
    {"src/platform/posix/NetPosix.cpp",
     "std : : thread (",
     "network",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/platform/posix/ProcessPosix.cpp",
     "std : : thread (",
     "loader",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/platform/posix/SystemPosix.cpp",
     "if ( :: pthread_create (",
     "loader",
     "",
     "exit-with-parent watcher blocks in kevent; no placement call at its start"},
    {"src/platform/windows/ProcessWindows.cpp",
     "std : : thread outReader (",
     "loader",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/platform/windows/ProcessWindows.cpp",
     "std : : thread errReader (",
     "loader",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/remote/ViewJobs.cpp",
     "mThreads . emplace_back (",
     "simulation",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/remote/client/ServerConnect.cpp",
     "stallCover = std : : thread (",
     "network",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/remote/client/ServerConnect.cpp",
     "std : : thread (",
     "network",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/remote/net/GameLinks.cpp",
     "mPumpThread = std : : thread (",
     "network",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/scfa/core/diagnostics/FrameSampler.cpp",
     "HANDLE const thread = : : CreateThread (",
     "frame",
     "SetThreadPriority ( : : GetCurrentThread ( ) , THREAD_PRIORITY_TIME_CRITICAL )",
     ""},
    {"src/scfa/core/diagnostics/ProbeWatch.cpp",
     "HANDLE thread = : : CreateThread (",
     "loader",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/scfa/core/utils/BackgroundLogFile.cpp",
     "mWriter = std : : thread (",
     "loader",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/scfa/gal/backends/common/ImageCodec.cpp",
     "std : : thread (",
     "loader",
     "SetThreadPriority ( : : GetCurrentThread ( ) , THREAD_MODE_BACKGROUND_BEGIN )",
     ""},
    {"src/scfa/gal/backends/common/ImageCodec.cpp",
     "std : : thread (",
     "loader",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/scfa/gal/backends/d3d12/CommandRecorderD3D12.cpp",
     "mThread = std : : thread (",
     "frame",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/scfa/gal/backends/d3d12/DeviceD3D12.cpp",
     "early . builder = std : : thread (",
     "loader",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/scfa/gal/backends/d3d12/DeviceD3D12.cpp",
     "return std : : async (",
     "loader",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/scfa/gal/backends/d3d12/PipelineCacheD3D12.cpp",
     "std : : thread (",
     "loader",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/scfa/gal/backends/d3d12/PipelineCacheD3D12.cpp",
     "std : : thread (",
     "loader",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/scfa/gal/backends/vulkan/DeviceVulkan.cpp",
     "return std : : async (",
     "loader",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/scfa/gal/backends/vulkan/PipelineCacheVulkan.cpp",
     "std : : thread (",
     "loader",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/scfa/gal/effects/EffectRuntime.cpp",
     "std : : thread (",
     "loader",
     "SetThreadPriority ( : : GetCurrentThread ( ) , THREAD_PRIORITY_BELOW_NORMAL )",
     ""},
    {"src/server/LiveReplaySender.cpp",
     "mThread = std : : thread (",
     "network",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/server/ObserverListener.cpp",
     "mThread = std : : thread (",
     "network",
     "",
     "no placement call at its start; runs at its creator's class"},
    {"src/server/ServerNet.cpp",
     "mThread = std : : thread (",
     "network",
     "",
     "no placement call at its start; runs at its creator's class"},
  };

  using FileTokens = std::map<std::string, std::vector<Token>>;

  struct BodyRange
  {
    std::string file;
    std::size_t begin = 0; ///< the `{`
    std::size_t end = 0;   ///< its `}`
    bool found = false;
  };

  bool IsWord(
    const std::string& text
  )
  {
    return !text.empty() && (std::isalpha(static_cast<unsigned char>(text[0])) != 0 || text[0] == '_');
  }

  std::size_t MatchPair(
    const std::vector<Token>& tokens,
    const std::size_t open,
    const char* opens,
    const char* closes
  )
  {
    int depth = 0;
    for (std::size_t at = open; at < tokens.size(); ++at) {
      if (tokens[at].text == opens) {
        ++depth;
      } else if (tokens[at].text == closes && --depth == 0) {
        return at;
      }
    }
    return tokens.size();
  }

  std::string Joined(
    const std::vector<Token>& tokens,
    const std::size_t begin,
    const std::size_t end
  )
  {
    std::string joined = " ";
    for (std::size_t at = begin; at < end && at < tokens.size(); ++at) {
      joined += tokens[at].text + ' ';
    }
    return joined;
  }

  /** The body of the definition of `name`, in `preferred` first, then in any other file. */
  BodyRange FindDefinition(
    const FileTokens& all,
    const std::string& name,
    const std::string& preferred
  )
  {
    std::vector<std::string> order{preferred};
    for (const auto& [file, tokens] : all) {
      if (file != preferred) {
        order.push_back(file);
      }
    }
    for (const std::string& file : order) {
      const auto& tokens = all.at(file);
      for (std::size_t at = 0; at + 1 < tokens.size(); ++at) {
        if (tokens[at].text != name || tokens[at + 1].text != "(") {
          continue;
        }
        const std::string prev = at == 0 ? "" : tokens[at - 1].text;
        const bool arrow = prev == ">" && at >= 2 && tokens[at - 2].text == "-";
        if (
          prev == "." || prev == "=" || prev == "(" || prev == "," || prev == "return" || prev == "!" ||
          prev == "?" || arrow || (prev == ":" && !(at >= 2 && tokens[at - 2].text == ":"))
        ) {
          continue;
        }
        std::size_t body = MatchPair(tokens, at + 1, "(", ")") + 1;
        while (
          body < tokens.size() && tokens[body].text != "{" && tokens[body].text != ";" && tokens[body].text != "="
        ) {
          ++body;
        }
        if (body < tokens.size() && tokens[body].text == "{") {
          return {file, body, MatchPair(tokens, body, "{", "}"), true};
        }
      }
    }
    return {};
  }

  /** The body of the lambda whose `[` stands at `at`. */
  BodyRange LambdaBody(
    const FileTokens& all,
    const std::string& file,
    const std::size_t at
  )
  {
    const auto& tokens = all.at(file);
    std::size_t cursor = MatchPair(tokens, at, "[", "]") + 1;
    if (cursor < tokens.size() && tokens[cursor].text == "(") {
      cursor = MatchPair(tokens, cursor, "(", ")") + 1;
    }
    while (cursor < tokens.size() && tokens[cursor].text != "{" && tokens[cursor].text != ";") {
      ++cursor;
    }
    if (cursor >= tokens.size() || tokens[cursor].text != "{") {
      return {};
    }
    return {file, cursor, MatchPair(tokens, cursor, "{", "}"), true};
  }

  /** The last name of the qualified name at `at`, and where it stands. */
  std::pair<std::string, std::size_t> QualifiedName(
    const std::vector<Token>& tokens,
    std::size_t at
  )
  {
    if (at < tokens.size() && tokens[at].text == "&") {
      ++at;
    }
    while (at + 2 < tokens.size() && tokens[at + 1].text == ":" && tokens[at + 2].text == ":") {
      at += 2;
    }
    return {at < tokens.size() ? tokens[at].text : "", at};
  }

  /**
   * The body of the callable at `arg`: a lambda, a named function, one held in a variable, or one a factory
   * returns.
   */
  BodyRange ResolveCallable(
    const FileTokens& all,
    const std::string& file,
    const std::size_t arg
  )
  {
    const auto& tokens = all.at(file);
    if (arg >= tokens.size()) {
      return {};
    }
    if (tokens[arg].text == "[") {
      return LambdaBody(all, file, arg);
    }
    const auto [name, nameAt] = QualifiedName(tokens, arg);
    if (!IsWord(name)) {
      return {};
    }
    if (nameAt + 1 < tokens.size() && tokens[nameAt + 1].text == "(") {
      const BodyRange made = FindDefinition(all, name, file);
      if (!made.found) {
        return {};
      }
      const auto& madeTokens = all.at(made.file);
      for (std::size_t at = made.begin; at + 1 < made.end && at + 1 < madeTokens.size(); ++at) {
        if (madeTokens[at].text == "return" && madeTokens[at + 1].text == "[") {
          return LambdaBody(all, made.file, at + 1);
        }
      }
      return {};
    }
    if (const BodyRange named = FindDefinition(all, name, file); named.found) {
      return named;
    }
    for (std::size_t at = 0; at + 2 < tokens.size(); ++at) {
      if (tokens[at].text != name || tokens[at + 1].text != "=") {
        continue;
      }
      std::size_t value = at + 2;
      if (tokens[value].text == "[") {
        return LambdaBody(all, file, value);
      }
      const auto [alias, aliasAt] = QualifiedName(tokens, value);
      (void)aliasAt;
      if (IsWord(alias)) {
        if (const BodyRange named = FindDefinition(all, alias, file); named.found) {
          return named;
        }
      }
    }
    return {};
  }

  /** The names of the vectors and arrays of threads in src, whose `emplace_back` starts a thread. */
  std::set<std::string> ThreadContainers(
    const FileTokens& all
  )
  {
    std::set<std::string> containers;
    for (const auto& [file, tokens] : all) {
      (void)file;
      for (std::size_t at = 0; at + 6 < tokens.size(); ++at) {
        const bool container = (tokens[at].text == "vector" || tokens[at].text == "array") &&
          tokens[at + 1].text == "<" && tokens[at + 2].text == "std" && tokens[at + 3].text == ":" &&
          tokens[at + 4].text == ":" && tokens[at + 5].text == "thread";
        if (!container) {
          continue;
        }
        std::size_t name = at + 6;
        while (name < tokens.size() && tokens[name].text != ">") {
          ++name;
        }
        for (++name; name < tokens.size() && tokens[name].text != ";" && tokens[name].text != "="; ++name) {
          if (IsWord(tokens[name].text) && tokens[name].text != "const" && tokens[name].text != "static") {
            containers.insert(tokens[name].text);
            break;
          }
        }
      }
    }
    return containers;
  }

  struct StartSite
  {
    int line = 0;
    std::size_t token = 0; ///< the first token of the start
    std::size_t openParen = 0;
    std::string snippet;
    BodyRange body;
  };

  /** The token ranges of the arguments of the call whose `(` stands at `openParen`. */
  std::vector<std::pair<std::size_t, std::size_t>> ArgRanges(
    const std::vector<Token>& tokens,
    const std::size_t openParen
  )
  {
    std::vector<std::pair<std::size_t, std::size_t>> ranges;
    int depth = 1;
    std::size_t begin = openParen + 1;
    for (std::size_t at = openParen + 1; at < tokens.size(); ++at) {
      if (tokens[at].text == "(") {
        ++depth;
      } else if (tokens[at].text == ")") {
        if (--depth == 0) {
          ranges.emplace_back(begin, at);
          break;
        }
      } else if (depth == 1 && tokens[at].text == ",") {
        ranges.emplace_back(begin, at);
        begin = at + 1;
      }
    }
    return ranges;
  }

  /** Every thread start in one file, in the order it stands there. */
  std::vector<StartSite> StartsIn(
    const FileTokens& all,
    const std::string& file,
    const std::set<std::string>& containers
  )
  {
    const auto& tokens = all.at(file);
    const auto textAt = [&](const std::size_t at) -> const std::string& {
      static const std::string empty;
      return at < tokens.size() ? tokens[at].text : empty;
    };
    std::vector<StartSite> starts;
    for (std::size_t at = 0; at < tokens.size(); ++at) {
      bool isStart = false;
      std::size_t openParen = 0;
      std::size_t arg = 0;
      int routine = -1;
      if (
        textAt(at) == "std" && textAt(at + 1) == ":" && textAt(at + 2) == ":" &&
        (textAt(at + 3) == "thread" || textAt(at + 3) == "jthread" || textAt(at + 3) == "async")
      ) {
        if (textAt(at + 4) == "(") {
          openParen = at + 4;
          arg = at + 5;
          isStart = true;
          if (textAt(at + 3) == "async") {
            int depth = 1;
            for (std::size_t atArg = arg; atArg < tokens.size(); ++atArg) {
              if (tokens[atArg].text == "(") {
                ++depth;
              } else if (tokens[atArg].text == ")") {
                if (--depth == 0) {
                  break;
                }
              } else if (depth == 1 && tokens[atArg].text == "[") {
                arg = atArg;
                break;
              }
            }
          }
        } else if (textAt(at + 3) != "async" && IsWord(textAt(at + 4)) && textAt(at + 5) == "(") {
          openParen = at + 5;
          arg = at + 6;
          isStart = true;
        }
      } else if (
        textAt(at) == "fa" && textAt(at + 1) == ":" && textAt(at + 2) == ":" && textAt(at + 3) == "thread" &&
        textAt(at + 4) == "("
      ) {
        openParen = at + 4;
        arg = at + 5;
        isStart = true;
      } else if (
        (textAt(at) == "pthread_create" || textAt(at) == "__real_pthread_create") && textAt(at + 1) == "(" &&
        (at == 0 || tokens[at - 1].text != "int")
      ) {
        openParen = at + 1;
        routine = 2;
        isStart = true;
      } else if ((textAt(at) == "CreateThread" || textAt(at) == "_beginthreadex") && textAt(at + 1) == "(") {
        openParen = at + 1;
        routine = 2;
        isStart = true;
      } else if (textAt(at) == "SDL_CreateThread" && textAt(at + 1) == "(") {
        openParen = at + 1;
        routine = 1;
        isStart = true;
      } else if (textAt(at) == "emplace_back" && at > 0 && tokens[at - 1].text == "." && textAt(at + 1) == "(") {
        std::string receiver;
        for (std::size_t back = at - 1; back > 0; --back) {
          const std::string& before = tokens[back - 1].text;
          if (before == "." || before == ":") {
            continue;
          }
          if (!IsWord(before)) {
            break;
          }
          if (receiver.empty()) {
            receiver = before;
          }
        }
        if (containers.contains(receiver)) {
          openParen = at + 1;
          arg = at + 2;
          isStart = true;
        }
      }
      if (!isStart) {
        continue;
      }
      StartSite start;
      start.line = tokens[at].line;
      start.token = at;
      start.openParen = openParen;
      std::size_t lineBegin = at;
      while (lineBegin > 0 && tokens[lineBegin - 1].line == start.line) {
        --lineBegin;
      }
      start.snippet = Joined(tokens, lineBegin, openParen + 1);
      start.snippet.erase(start.snippet.begin());
      if (!start.snippet.empty() && start.snippet.back() == ' ') {
        start.snippet.pop_back();
      }
      if (routine >= 0) {
        const auto ranges = ArgRanges(tokens, openParen);
        if (static_cast<std::size_t>(routine) < ranges.size()) {
          const auto [begin, end] = ranges[static_cast<std::size_t>(routine)];
          if (begin < end && tokens[begin].text == "[") {
            start.body = LambdaBody(all, file, begin);
          } else {
            std::string name;
            for (std::size_t inArg = begin; inArg < end; ++inArg) {
              if (IsWord(tokens[inArg].text)) {
                name = tokens[inArg].text;
              }
            }
            if (!name.empty()) {
              start.body = FindDefinition(all, name, file);
            }
          }
        }
      } else {
        start.body = ResolveCallable(all, file, arg);
      }
      starts.push_back(std::move(start));
    }
    return starts;
  }

  /**
   * Whether the token sequence of `needle` stands in `body` at its start: in its first 200 tokens, before its
   * first loop.
   */
  bool AskedInBody(
    const FileTokens& all,
    const BodyRange& body,
    const std::vector<std::string>& needle
  )
  {
    if (!body.found || needle.empty()) {
      return false;
    }
    const auto& tokens = all.at(body.file);
    std::size_t loop = body.end;
    for (std::size_t at = body.begin; at < body.end && at < body.begin + 400; ++at) {
      if (tokens[at].text == "for" || tokens[at].text == "while") {
        loop = at;
        break;
      }
    }
    for (std::size_t at = body.begin; at + needle.size() <= body.end && at + needle.size() <= tokens.size(); ++at) {
      if (at - body.begin > 200 || at >= loop) {
        break;
      }
      bool matches = true;
      for (std::size_t part = 0; part < needle.size(); ++part) {
        matches &= tokens[at + part].text == needle[part];
      }
      if (matches) {
        return true;
      }
    }
    return false;
  }

  /** Whether `needle` is asked for at the start of `body`, following one call the body begins with. */
  bool AskedAtStart(
    const FileTokens& all,
    const BodyRange& body,
    const std::string& needleText
  )
  {
    std::vector<std::string> needle;
    {
      std::istringstream stream(needleText);
      for (std::string word; stream >> word;) {
        needle.push_back(word);
      }
    }
    if (AskedInBody(all, body, needle)) {
      return true;
    }
    if (!body.found) {
      return false;
    }
    static const std::set<std::string> keywords = {
      "for", "while", "if", "switch", "return", "catch", "sizeof", "static_cast", "reinterpret_cast",
      "const_cast", "new", "delete", "throw"
    };
    const auto& tokens = all.at(body.file);
    for (std::size_t at = body.begin + 1; at < body.end && at < body.begin + 40 && at + 1 < tokens.size(); ++at) {
      if (IsWord(tokens[at].text) && !keywords.contains(tokens[at].text) && tokens[at + 1].text == "(") {
        const BodyRange followed = FindDefinition(all, tokens[at].text, body.file);
        return followed.found && AskedInBody(all, followed, needle);
      }
    }
    return false;
  }

  /**
   * Every thread start in src has its row in kThreadStarts, and a row that asks for a place really asks at its
   * start.
   */
  Breaches ThreadStartsPlaced(
    const Texts& texts
  )
  {
    FileTokens all;
    for (const auto& [file, text] : texts) {
      if (file.starts_with("src/")) {
        all[file] = Tokens(text);
      }
    }
    const std::set<std::string> containers = ThreadContainers(all);
    std::map<std::string, std::vector<StartSite>> startsByFile;
    for (const auto& [file, tokens] : all) {
      (void)tokens;
      startsByFile[file] = StartsIn(all, file, containers);
    }
    std::map<std::string, std::vector<const ThreadStartRow*>> rowsByFile;
    std::set<std::string> files;
    for (const ThreadStartRow& row : kThreadStarts) {
      rowsByFile[row.file].push_back(&row);
      files.insert(row.file);
    }
    for (const auto& [file, starts] : startsByFile) {
      if (!starts.empty()) {
        files.insert(file);
      }
    }
    static const std::vector<std::string> placements = {
      "PlaceCurrentThread", "SetThreadWork", "PlaceNetworkThread", "SetThreadPriority", "PlaceThisThreadOnce"
    };
    Breaches breaches;
    for (const std::string& file : files) {
      const auto& starts = startsByFile[file];
      const auto& rows = rowsByFile[file];
      const std::size_t count = std::max(starts.size(), rows.size());
      for (std::size_t ordinal = 0; ordinal < count; ++ordinal) {
        if (ordinal >= starts.size()) {
          breaches.push_back(
            {file,
             0,
             "row " + std::to_string(ordinal + 1) + " of kThreadStarts names no start any more: `" +
               rows[ordinal]->snippet + "`",
             "a row without its place cannot be told from a start that was never listed",
             "Remove the row, or put the start back"}
          );
          continue;
        }
        const StartSite& start = starts[ordinal];
        if (ordinal >= rows.size()) {
          breaches.push_back(
            {file,
             start.line,
             "the thread started here has no row in kThreadStarts (`" + start.snippet + "`)",
             "a thread nobody listed asks for no place, and its work is decided where it starts",
             "Add a row to kThreadStarts in tests/launch/ThreadRules.cpp with this file and snippet, its work, "
             "the placement its thread's function asks for at its start, or why it asks for nothing"}
          );
          continue;
        }
        const ThreadStartRow* row = rows[ordinal];
        if (row->snippet != start.snippet) {
          breaches.push_back(
            {file,
             start.line,
             "row " + std::to_string(ordinal + 1) + " of kThreadStarts names `" + row->snippet +
               "` but the start here is `" + start.snippet + "`",
             "the only table of thread starts and the sources must name the same starts in the same order",
             "Put the rows of this file back in the order of their starts, with each start's snippet"}
          );
          continue;
        }
        if (row->asks[0] == '\0' && row->why[0] == '\0') {
          breaches.push_back(
            {file,
             start.line,
             "row for `" + std::string(row->snippet) + "` asks for nothing and says no why",
             "a thread whose row is silent may have been left unplaced by chance",
             "Write in why why this thread asks for no place"}
          );
          continue;
        }
        std::istringstream asks(row->asks);
        for (std::string part; std::getline(asks, part, ';');) {
          while (!part.empty() && part.front() == ' ') {
            part.erase(part.begin());
          }
          while (!part.empty() && part.back() == ' ') {
            part.pop_back();
          }
          if (part.empty()) {
            continue;
          }
          const bool placement = std::ranges::any_of(placements, [&](const std::string& name) {
            return part.starts_with(name);
          });
          bool asked = false;
          if (placement) {
            asked = AskedAtStart(all, start.body, part);
          } else {
            const auto& tokens = all.at(file);
            const std::size_t contextBegin = start.token > 400 ? start.token - 400 : 0;
            asked = Joined(tokens, contextBegin, start.openParen + 1).contains(part);
            if (!asked && start.body.found) {
              asked = Joined(all.at(start.body.file), start.body.begin, start.body.end).contains(part);
            }
          }
          if (!asked) {
            breaches.push_back(
              {file,
               start.line,
               "row for `" + std::string(row->snippet) + "` asks for `" + part +
                 "` at the start of its thread's function, but no such call stands there",
               "a place written in the table that the thread does not ask for leaves the thread at its creator's class",
               "Call `" + part + ";` at the start of the thread's function, before its work, or change the row"}
            );
          }
        }
      }
    }
    return breaches;
  }

  /** Whether `body` begins with PlaceThisThreadOnce: within its first three statements and its first 80 tokens. */
  bool PlacedAtFirstCallback(
    const FileTokens& all,
    const BodyRange& body
  )
  {
    if (!body.found) {
      return false;
    }
    const auto& tokens = all.at(body.file);
    int depth = 0;
    int statements = 0;
    for (std::size_t at = body.begin + 1; at < body.end && at < tokens.size(); ++at) {
      if (at - body.begin > 80) {
        return false;
      }
      if (tokens[at].text == "{") {
        ++depth;
      } else if (tokens[at].text == "}") {
        --depth;
      } else if (tokens[at].text == ";" && depth == 0) {
        ++statements;
      } else if (
        tokens[at].text == "PlaceThisThreadOnce" && at + 1 < tokens.size() && tokens[at + 1].text == "(" &&
        statements <= 3
      ) {
        return true;
      }
    }
    return false;
  }

  /**
   * Every callback src/netlink hands to libjuice or libdatachannel places its thread first.
   *
   * A libjuice callback is a `cb_...` field of the juice config; a libdatachannel one is an `on...(...)`
   * registration on a peer connection or a data channel (`pc->onStateChange(...)`). Each one's function must call
   * `PlaceThisThreadOnce` at its start, so the library's own threads take the frame's class at their first packet.
   */
  Breaches NetlinkCallbacksPlaced(
    const Texts& texts
  )
  {
    FileTokens all;
    for (const auto& [file, text] : texts) {
      if (file.starts_with("src/netlink/")) {
        all[file] = Tokens(text);
      }
    }
    Breaches breaches;
    const auto breach = [&](const std::string& file, const int line, const std::string& name) {
      breaches.push_back(
        {file,
         line,
         "callback " + name + " is handed to libjuice or libdatachannel without placing its thread first",
         "the library's thread then runs the packet work at its creator's class, below the simulation",
         "Call PlaceThisThreadOnce(...) first in " + name}
      );
    };
    for (const auto& [file, tokens] : all) {
      for (std::size_t at = 0; at < tokens.size(); ++at) {
        const std::string& text = tokens[at].text;
        const bool juice = text.starts_with("cb_") && at + 1 < tokens.size() && tokens[at + 1].text == "=";
        const bool datachannel = text.size() > 2 && text.starts_with("on") &&
          std::isupper(static_cast<unsigned char>(text[2])) != 0 && at >= 2 && tokens[at - 2].text == "-" &&
          tokens[at - 1].text == ">" && at + 1 < tokens.size() && tokens[at + 1].text == "(";
        if (!juice && !datachannel) {
          continue;
        }
        BodyRange body;
        std::string name = text;
        if (juice) {
          std::size_t cursor = at + 2;
          while (cursor < tokens.size() && tokens[cursor].text != ";") {
            if (IsWord(tokens[cursor].text)) {
              name = tokens[cursor].text;
            }
            ++cursor;
          }
          body = FindDefinition(all, name, file);
        } else if (at + 2 < tokens.size() && tokens[at + 2].text == "[") {
          body = LambdaBody(all, file, at + 2);
        } else {
          const auto [called, calledAt] = QualifiedName(tokens, at + 2);
          (void)calledAt;
          if (IsWord(called)) {
            name = called;
            body = FindDefinition(all, called, file);
          }
        }
        if (!PlacedAtFirstCallback(all, body)) {
          breach(file, tokens[at].line, name);
        }
      }
    }
    return breaches;
  }

  /**
   * The frame and the simulation take one class on every system, and loaders a lower one.
   *
   * The table is `kThreadWorkUrgency` in SystemPosix.h, by ThreadWork: `static_assert` there holds it at compile
   * time, and ThreadWorkTests reads the real classes back from fresh threads. This rule reads the same table in the
   * sources, so a change to it is seen failing here too.
   */
  Breaches ThreadWorkClasses(
    const Texts& texts
  )
  {
    const std::string file = "src/platform/posix/SystemPosix.h";
    const auto found = texts.find(file);
    if (found == texts.end()) {
      return {{file, 0, "the table of thread work classes is not there", "no class can be checked", "Restore it"}};
    }
    const std::vector<Token> tokens = Tokens(found->second);
    std::vector<std::string> works;
    std::vector<int> urgencies;
    int urgencyLine = 0;
    for (std::size_t at = 0; at < tokens.size(); ++at) {
      if (
        tokens[at].text == "enum" && at + 1 < tokens.size() && tokens[at + 1].text == "class" &&
        at + 2 < tokens.size() && tokens[at + 2].text == "ThreadWork"
      ) {
        std::size_t cursor = at + 3;
        while (cursor < tokens.size() && tokens[cursor].text != "{") {
          ++cursor;
        }
        for (++cursor; cursor < tokens.size() && tokens[cursor].text != "}"; ++cursor) {
          if (IsWord(tokens[cursor].text)) {
            works.push_back(tokens[cursor].text);
          }
        }
      }
      if (tokens[at].text == "kThreadWorkUrgency") {
        urgencyLine = tokens[at].line;
        std::size_t cursor = at + 1;
        while (cursor < tokens.size() && tokens[cursor].text != "{") {
          ++cursor;
        }
        for (++cursor; cursor < tokens.size() && tokens[cursor].text != "}"; ++cursor) {
          if (tokens[cursor].text == "-" && cursor + 1 < tokens.size()) {
            urgencies.push_back(-std::stoi(tokens[++cursor].text));
          } else if (!tokens[cursor].text.empty() && std::isdigit(static_cast<unsigned char>(tokens[cursor].text[0]))) {
            urgencies.push_back(std::stoi(tokens[cursor].text));
          }
        }
        break;
      }
    }
    const auto indexOf = [&](const char* work) {
      for (std::size_t at = 0; at < works.size(); ++at) {
        if (works[at] == work) {
          return at;
        }
      }
      return works.size();
    };
    const std::size_t frame = indexOf("Frame");
    const std::size_t sim = indexOf("Sim");
    const std::size_t loader = indexOf("Loader");
    if (urgencies.size() != works.size() || frame >= works.size() || sim >= works.size() || loader >= works.size()) {
      return {
        {file,
         urgencyLine,
         "kThreadWorkUrgency does not name one urgency for each of Frame, Sim and Loader",
         "the frame, the simulation and the loaders cannot be held to one class each",
         "Write one urgency per ThreadWork, in the enum's order"}
      };
    }
    if (urgencies[frame] != urgencies[sim] || urgencies[loader] >= urgencies[sim]) {
      return {
        {file,
         urgencyLine,
         "the simulation's class (" + std::to_string(urgencies[sim]) + ") is not the frame's (" +
           std::to_string(urgencies[frame]) + "), or a loader's (" + std::to_string(urgencies[loader]) +
           ") is not below it",
         "on macOS the frame would outrank the simulation, or loaders would hold both up",
         "Give Frame and Sim the same urgency in kThreadWorkUrgency, and Loader a lower one"}
      };
    }
    return {};
  }

  const Texts& Engine()
  {
    static const Texts texts = [] {
      Texts all;
      Read(all, "src", std::regex(R"(.*\.(cpp|h|inl))"));
      return all;
    }();
    return texts;
  }

  TEST(
    ThreadRules,
    NoStaticObjectWaitsForItsThreadAtTheEnd
  )
  {
    const Breaches breaches = ThreadsJoinedAtTheEnd(Engine());
    EXPECT_TRUE(breaches.empty()) << Tell(breaches);
  }

  TEST(
    ThreadRules,
    NoStaticObjectWaitsForItsThreadAtTheEnd_FindsEachMistake
  )
  {
    Texts planted = Engine(); // the real sources are read, not only the texts below
    planted["src/moho/sim/SimWorkerPool.cpp"] += "\nstatic std::thread sPlanted;\n";
    ExpectFound(ThreadsJoinedAtTheEnd, planted, "src/moho/sim/SimWorkerPool.cpp", "sPlanted owns a thread");

    const auto finds = [](const std::string& text, const int line, const std::string& name) {
      const Texts texts = {
        {"src/a/One.cpp", text},
        {"src/a/Pool.h", R"(
class Pool
{
public:
  ~Pool();
  int Count() const { return 1'000; }

private:
  struct Impl;
  std::unique_ptr<Impl> mImpl;
};
)"},
        {"src/a/Pool.cpp", "#include \"Pool.h\"\nstruct Pool::Impl\n{\n  std::vector<std::thread> threads;\n};\n"}
      };
      ExpectFound(ThreadsJoinedAtTheEnd, texts, "src/a/One.cpp", name + " owns a thread");
      const Breaches breaches = ThreadsJoinedAtTheEnd(texts);
      ASSERT_EQ(breaches.size(), 1U) << text << Tell(breaches);
      EXPECT_EQ(breaches[0].line, line) << text;
    };
    finds("std::thread gOne;\n", 1, "gOne");
    finds("namespace a\n{\n  std::jthread gOne;\n}\n", 3, "gOne");
    finds("#include \"a/Pool.h\"\nPool& Get()\n{\n  static Pool sPool;\n  return sPool;\n}\n", 4, "sPool");
    finds("Pool& Get()\n{\n  static Pool sPool(true);\n  return sPool;\n}\n", 3, "sPool");
    finds("Pool& Get()\n{\n  static Pool sPool{true};\n  return sPool;\n}\n", 3, "sPool");
    finds("std::unique_ptr<a::Pool> gPool = nullptr;\n", 1, "gPool");
    finds("struct Task\n{\n  int number = 0;\n  std::thread thread{};\n};\nTask gTask;\n", 6, "gTask");
    finds("struct Task\n{\n  std::thread thread;\n} gTask;\n", 4, "gTask");
    finds("struct\n{\n  std::vector<std::thread> threads;\n} gTasks;\n", 4, "gTasks");
    finds("std::future<void> gClosing;\n", 1, "gClosing");
    finds("static std::shared_future<void> sClosing;\n", 1, "sClosing");
    finds("void Go()\n{\n  static struct\n  {\n    std::jthread thread;\n  } sTask;\n}\n", 6, "sTask");
    finds("struct Task { std::optional<Pool> pool; };\nstatic std::map<int, Task> sTasks;\n", 2, "sTasks");
    finds("// Stopped before the end by `Stop`.\nstd::thread gOne;\nvoid Stop();\n", 2, "gOne");
    finds("// Stopped before the end by `Stop`.\nstd::thread gOne;\nint x = (Stop(), std::atexit(Stop));\n", 2, "gOne");
    finds("// Stopped before the end.\nstd::thread gOne;\n", 2, "gOne");
    const std::string given = "// On Windows its threads build no static object: `PlacementFor(role)`, "
                              "`Place(placement);`.\nstd::thread gOne;\n";
    finds(given + "void Start() { auto placement = PlacementFor(role); }\n// Place(placement);\n", 2, "gOne");
    finds(given + "void Main() { Place(placement); }\n", 2, "gOne");
    finds("// On Windows its threads build no static object.\nstd::thread gOne;\n", 2, "gOne");
    finds("// On Windows its threads build no static object: `\"a\"`, `\"b\"`.\nstd::thread gOne;\n", 2, "gOne");

    const auto passes = [](const std::string& text) {
      const Breaches breaches = ThreadsJoinedAtTheEnd({{"src/a/One.cpp", text}});
      EXPECT_TRUE(breaches.empty()) << text << Tell(breaches);
    };
    passes("[[clang::no_destroy]] std::thread gOne;\n");
    passes("void Run()\n{\n  [[clang::no_destroy]] static std::thread sOne;\n  std::thread two;\n}\n");
    passes("// Stopped before the end by `Stop`.\nstd::thread gOne;\nvoid End()\n{\n  Stop();\n}\n");
    passes("// It has work to do: https://github.com/Draiget/scfa-re/issues/1\nstd::thread gOne;\n");
    passes("struct Loader\n{\n  std::unique_ptr<fa::thread> thread;\n};\nLoader gLoader;\n");
    passes(given + "void Main() { Place(placement); }\nauto placement = PlacementFor( role );\n");
    passes("std::thread* gOne = nullptr;\nstd::thread Make(int number);\nvoid Take(std::thread one);\n");
    passes("// std::thread gOne;\nconst char* const gText = \"std::thread gOne;\";\n");
    passes("std::atomic<std::thread::id> gMain;\n");
    passes(
      "struct Task\n{\n  struct State\n  {\n    int step;\n  };\n  std::thread thread;\n};\nTask::State gState;\n"
    );
    passes("struct Task\n{\n  std::thread thread;\n};\nvoid Run()\n{\n  Task task;\n}\n");
  }

  TEST(
    ThreadRules,
    EachThreadStartHasItsRowAndPlace
  )
  {
    const Breaches breaches = ThreadStartsPlaced(Engine());
    EXPECT_TRUE(breaches.empty()) << Tell(breaches);
  }

  TEST(
    ThreadRules,
    EachThreadStartHasItsRowAndPlace_FindsEachMistake
  )
  {
    Texts planted = Engine(); // the real sources are read, not only the texts below
    planted["src/moho/sim/SimWorkerPool.cpp"] += "\nvoid PlantedStart() { std::thread planted([] {}); }\n";
    ExpectFound(ThreadStartsPlaced, planted, "src/moho/sim/SimWorkerPool.cpp", "no row in kThreadStarts");

    ExpectFound(
      ThreadStartsPlaced,
      Planted(Engine(), "src/moho/sim/SimWorkerPool.cpp", "PlaceCurrentThread(placement);", ""),
      "src/moho/sim/SimWorkerPool.cpp",
      "asks for `PlaceCurrentThread ( placement )`"
    );
    ExpectFound(
      ThreadStartsPlaced,
      Planted(
        Engine(), "src/scfa/core/utils/BackgroundLogFile.cpp", "mWriter = std::thread([this] {", "mWriter = [this] {"
      ),
      "src/scfa/core/utils/BackgroundLogFile.cpp",
      "names no start any more"
    );
  }

  TEST(
    ThreadRules,
    EveryNetlinkCallbackPlacesItsThreadFirst
  )
  {
    const Breaches breaches = NetlinkCallbacksPlaced(Engine());
    EXPECT_TRUE(breaches.empty()) << Tell(breaches);
  }

  TEST(
    ThreadRules,
    EveryNetlinkCallbackPlacesItsThreadFirst_FindsEachMistake
  )
  {
    ExpectFound(
      NetlinkCallbacksPlaced,
      Planted(
        Engine(),
        "src/netlink/WebRtc.cpp",
        "PlaceThisThreadOnce(raw->placeThisThread); // libdatachannel's thread, placed at its first callback",
        ""
      ),
      "src/netlink/WebRtc.cpp",
      "without placing its thread first"
    );

    Texts planted = Engine();
    planted["src/netlink/WebRtc.cpp"] += "\npc->onClosed([raw] { raw->Log(\"planted\"); });\n";
    ExpectFound(NetlinkCallbacksPlaced, planted, "src/netlink/WebRtc.cpp", "without placing its thread first");

    planted = Engine();
    planted["src/netlink/Link.cpp"] +=
      "\nvoid PlantedJuiceCallback(void*) {}\nstruct PlantedConfig { void* cb_planted; };\n"
      "void PlantedAssign() { PlantedConfig config{}; config.cb_planted = &PlantedJuiceCallback; }\n";
    ExpectFound(NetlinkCallbacksPlaced, planted, "src/netlink/Link.cpp", "without placing its thread first");
  }

  TEST(
    ThreadRules,
    TheSimulationTakesTheFramesClassAndLoadersALowerOne
  )
  {
    const Breaches breaches = ThreadWorkClasses(Engine());
    EXPECT_TRUE(breaches.empty()) << Tell(breaches);
  }

  TEST(
    ThreadRules,
    TheSimulationTakesTheFramesClassAndLoadersALowerOne_FindsEachMistake
  )
  {
    ExpectFound(
      ThreadWorkClasses,
      Planted(
        Engine(),
        "src/platform/posix/SystemPosix.h",
        "kThreadWorkUrgency[] = {1, 1, 0}",
        "kThreadWorkUrgency[] = {1, 0, 0}"
      ),
      "src/platform/posix/SystemPosix.h",
      "is not the frame's"
    );
    ExpectFound(
      ThreadWorkClasses,
      Planted(
        Engine(),
        "src/platform/posix/SystemPosix.h",
        "kThreadWorkUrgency[] = {1, 1, 0}",
        "kThreadWorkUrgency[] = {1, 1, 1}"
      ),
      "src/platform/posix/SystemPosix.h",
      "is not below it"
    );
  }
} // namespace
