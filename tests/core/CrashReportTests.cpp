// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
// The crash report writer without a crash: Windows (src/scfa/core/diagnostics/CrashReport.cpp) writes a report from
// a made-up access violation beside this test program (<exe dir>\scfa_crash_<time>.txt, mirrored to
// scfa_crash_latest.txt), with one registered section before the thread stacks and one after, then the minidump;
// POSIX (scfa/core/diagnostics/posix/DiagnosticsPosix.cpp) writes its text report. On both, that fatal report comes
// from another thread while a failed assertion's report is being written: it waits for it, and the assertion's
// report keeps a name of its own (scfa_crash_<time>_assert.txt), as the game goes on after one. Once a fatal report
// is written the writer refuses every later one for the rest of the process, so everything is one test.

#include "platform/PlatformDefines.h"

#include <atomic>
#include <chrono>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <print>
#include <sstream>
#include <string>
#include <thread>
#include <gtest/gtest.h>

#include "scfa/core/diagnostics/CrashReport.h"
#include "scfa/core/utils/Global.h"

#if SCFA_PLATFORM_WINDOWS
#include <Windows.h>
#endif

namespace
{
  /// What the die handler saw, from both threads: a report is written for every assertion that fails while none is
  /// being written.
  struct DieHandlerLog
  {
    std::atomic<int> calls = 0;
    std::atomic<int> written = 0;
    std::atomic<int> nestedWritten = 0; // assertions inside a report being written whose report was written

    void Reset()
    {
      calls = 0;
      written = 0;
      nestedWritten = 0;
    }
  };
  DieHandlerLog gDieLog{};
  thread_local bool tInSection = false;

  /// The fatal report the asserting section starts on another thread, and its result (read after the join).
  const scfa::diag::CrashReportContext* gFatalCrash = nullptr;
  std::thread gFatalThread;
  bool gFatalWritten = false;
  std::string gFatalReportPath;
  std::string gAssertReportPath; // seen inside the assertion's report, while it holds the writer

  /// The game's die handler, minus the dialog: the report for the message.
  void WriteReportForDie(
    const char* const message
  )
  {
    ++gDieLog.calls;
    scfa::diag::CrashReportContext context{};
    context.reason = message;
    if (scfa::diag::WriteCrashReport(context)) {
      ++gDieLog.written;
      if (tInSection) {
        ++gDieLog.nestedWritten;
      }
    }
  }

  /// A section whose writer fails an assertion, as engine code reached from a section can: that report is refused.
  /// In the first report (the assertion's) it also starts the fatal report on another thread, which must wait.
  void AssertingSection(
    std::FILE* sink,
    const scfa::diag::CrashSectionInfo&
  )
  {
    std::println(sink, "asserting section");
    tInSection = true;
    scfa::HandleAssertFailure("inside a report", 1, "CrashReportTests.cpp");
    tInSection = false;

    if (gFatalCrash != nullptr && !gFatalThread.joinable()) {
      gAssertReportPath = scfa::diag::CrashReportPath();
      gFatalThread = std::thread([] {
        gFatalWritten = scfa::diag::WriteCrashReport(*gFatalCrash);
        gFatalReportPath = scfa::diag::CrashReportPath();
      });
      std::this_thread::sleep_for(std::chrono::milliseconds(200)); // the fatal report waits meanwhile
    }
  }

  std::string ReadAll(
    const char* path
  )
  {
    std::ifstream in(path, std::ios::binary);
    std::ostringstream text;
    text << in.rdbuf();
    return text.str();
  }

  /// A failed assertion, a fatal report from another thread while the assertion's is written, then the paths:
  /// returns the assertion's report path.
  std::string ReportAnAssertionAndACrash(
    const scfa::diag::CrashReportContext& crash
  )
  {
    gFatalCrash = &crash;
    const scfa::die_handler_t previous = scfa::SetDieHandler(&WriteReportForDie);
    scfa::HandleAssertFailure("x == y", 42, "CrashReportTests.cpp");
    if (gFatalThread.joinable()) {
      gFatalThread.join();
    }
    (void)scfa::SetDieHandler(previous);
    gFatalCrash = nullptr;
    const std::string assertPath = gAssertReportPath;

    // The assertion, the one inside its report, and the one inside the fatal report: only the first one's written.
    EXPECT_EQ(gDieLog.calls, 3);
    EXPECT_EQ(gDieLog.written, 1);
    EXPECT_EQ(gDieLog.nestedWritten, 0);
    EXPECT_FALSE(scfa::TakeAssertFailureReport());
    gDieLog.Reset();

    EXPECT_TRUE(gFatalWritten) << "the fatal report after a failed assertion's report was refused";
    EXPECT_NE(assertPath.find("_assert.txt"), std::string::npos) << assertPath;
    EXPECT_EQ(gFatalReportPath.find("_assert"), std::string::npos) << gFatalReportPath;
    EXPECT_NE(gFatalReportPath, assertPath);
    return assertPath;
  }

  /// After the fatal report, nothing writes another: a second fatal one, or an assertion.
  void ExpectWriterClosed(
    const scfa::diag::CrashReportContext& crash
  )
  {
    EXPECT_FALSE(scfa::diag::WriteCrashReport(crash));
    const scfa::die_handler_t previous = scfa::SetDieHandler(&WriteReportForDie);
    scfa::HandleAssertFailure("after the crash", 7, "CrashReportTests.cpp");
    (void)scfa::SetDieHandler(previous);
    EXPECT_EQ(gDieLog.calls, 1);
    EXPECT_EQ(gDieLog.written, 0);
  }

#if SCFA_PLATFORM_WINDOWS
  void EarlySection(
    std::FILE* sink,
    const scfa::diag::CrashSectionInfo& info
  )
  {
    std::println(sink, "early section, access target {}", info.accessTarget);
  }

  void LateSection(
    std::FILE* sink,
    const scfa::diag::CrashSectionInfo&
  )
  {
    std::println(sink, "late section text");
  }
#endif
} // namespace

#if SCFA_PLATFORM_WINDOWS
TEST(
  CrashReport,
  WritesEverySectionForAnAccessViolation
)
{
  scfa::diag::AddCrashSection("Test early", &EarlySection, 10);
  scfa::diag::AddCrashSection("Test asserting", &AssertingSection, 20);
  scfa::diag::AddCrashSection("Test late", &LateSection, scfa::diag::kAfterModulesPriority + 10);

  CONTEXT context{};
  ::RtlCaptureContext(&context);
  EXCEPTION_RECORD record{};
  record.ExceptionCode = EXCEPTION_ACCESS_VIOLATION;
  record.ExceptionAddress = reinterpret_cast<void*>(&ReadAll);
  record.NumberParameters = 2;
  record.ExceptionInformation[0] = 0; // a read
  record.ExceptionInformation[1] = 0x10;
  EXCEPTION_POINTERS pointers{&record, &context};
  scfa::diag::CrashReportContext crash{};
  crash.exceptionInfo = &pointers;

  const std::string assertPath = ReportAnAssertionAndACrash(crash);
  ASSERT_TRUE(gFatalWritten);
  const std::string assertReport = ReadAll(assertPath.c_str());
  EXPECT_NE(assertReport.find("Assertion broken: x == y"), std::string::npos);
  EXPECT_NE(assertReport.find("--- Test asserting ---"), std::string::npos);

  const std::string report = ReadAll(scfa::diag::CrashReportPath());
  ASSERT_FALSE(report.empty()) << scfa::diag::CrashReportPath();
  for (const char* part :
       {"=== FAF crash report ===",
        "--- Exception ---",
        "EXCEPTION_ACCESS_VIOLATION",
        "--- Test early ---",
        "early section, access target",
        "--- Test late ---",
        "late section text",
        "--- Log (recent) ---",
        "--- Game ---", // moho/sim/CrashUpload.cpp: the game the crash happened in
        "game id   : "}) {
    EXPECT_NE(report.find(part), std::string::npos) << "no \"" << part << "\" in the report";
  }
  // Game sections come before the thread stacks, later ones after the module list.
  EXPECT_LT(report.find("--- Test early ---"), report.find("--- Test late ---"));
  EXPECT_EQ(ReadAll(scfa::diag::CrashLatestReportPath()), report);

  ExpectWriterClosed(crash);

  ASSERT_TRUE(scfa::diag::WriteCrashMinidump(&pointers));
  std::error_code ignored;
  EXPECT_GT(std::filesystem::file_size(scfa::diag::CrashDumpPath(), ignored), 0u);

  for (const char* path :
       {assertPath.c_str(),
        scfa::diag::CrashReportPath(),
        scfa::diag::CrashLatestReportPath(),
        scfa::diag::CrashDumpPath()}) {
    std::filesystem::remove(path, ignored);
  }
  std::filesystem::path latestDump = scfa::diag::CrashLatestReportPath();
  latestDump.replace_extension(".dmp");
  std::filesystem::remove(latestDump, ignored);
}
#else
TEST(
  CrashReport,
  WritesTheFatalReportAfterAFailedAssertion
)
{
  scfa::diag::AddCrashSection("Test asserting", &AssertingSection, 20);

  scfa::diag::CrashReportContext crash{};
  crash.reason = "SIGSEGV (segmentation fault) at address 0x10";
  const std::string assertPath = ReportAnAssertionAndACrash(crash);
  ASSERT_TRUE(gFatalWritten);
  const std::string assertReport = ReadAll(assertPath.c_str());
  EXPECT_NE(assertReport.find("reason: Assertion broken: x == y"), std::string::npos) << assertReport;

  const std::string report = ReadAll(scfa::diag::CrashReportPath());
  EXPECT_NE(report.find("reason: SIGSEGV"), std::string::npos) << report;
  EXPECT_NE(report.find("== Test asserting =="), std::string::npos) << report;
  EXPECT_NE(report.find("== Game ==\ngame id   : "), std::string::npos) << report; // moho/sim/CrashUpload.cpp
  EXPECT_NE(report.find("\nCommit    : "), std::string::npos) << report; // the build, as the Windows report names it
  EXPECT_NE(report.find("\ncmdline   : "), std::string::npos) << report;
  EXPECT_EQ(ReadAll(scfa::diag::CrashLatestReportPath()), report);

  ExpectWriterClosed(crash);

  std::error_code ignored;
  for (const char* path : {assertPath.c_str(), scfa::diag::CrashReportPath(), scfa::diag::CrashLatestReportPath()}) {
    std::filesystem::remove(path, ignored);
  }
}
#endif
