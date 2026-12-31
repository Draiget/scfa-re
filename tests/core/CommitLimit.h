// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// A real refusal of memory for a test: the system lets the test process commit only a little more than it has. On
// Windows by a job object, on Linux by the limit of a process's data, on Android by that of its address space; macOS
// has none that it keeps to.
#pragma once

#include "platform/PlatformDefines.h"

#include <array>
#include <cstddef>
#include <new>

#if SCFA_PLATFORM_WINDOWS
#include <windows.h>
#include <psapi.h>
#elif SCFA_PLATFORM_LINUX || SCFA_PLATFORM_ANDROID // RLIMIT_DATA counts every private page a program may write to
#include <fcntl.h>
#include <sys/resource.h>
#include <unistd.h>

#include <cstdlib>
#include <cstring>
#endif

#if SCFA_PLATFORM_WINDOWS

/**
 * While it lives, the process may commit <spare> bytes more than at its start.
 */
class CommitLimit
{
public:
  explicit CommitLimit(
    const std::size_t spare
  )
    : mJob(::CreateJobObjectW(nullptr, nullptr))
  {
    CommitStack();
    PROCESS_MEMORY_COUNTERS_EX counters{};
    mHolds = mJob != nullptr && ::AssignProcessToJobObject(mJob, ::GetCurrentProcess()) &&
      ::GetProcessMemoryInfo(
               ::GetCurrentProcess(), reinterpret_cast<PROCESS_MEMORY_COUNTERS*>(&counters), sizeof(counters)
      ) &&
      Set(JOB_OBJECT_LIMIT_PROCESS_MEMORY, counters.PrivateUsage + spare);
  }

  ~CommitLimit()
  {
    if (mJob != nullptr) {
      (void)Set(0, 0);
      ::CloseHandle(mJob);
    }
  }

  CommitLimit(const CommitLimit&) = delete;
  CommitLimit& operator=(const CommitLimit&) = delete;

  [[nodiscard]] bool Holds() const
  {
    return mHolds;
  }

private:
  [[nodiscard]] bool Set(
    const DWORD flags,
    const std::size_t bytes
  ) const
  {
    JOBOBJECT_EXTENDED_LIMIT_INFORMATION info{};
    info.BasicLimitInformation.LimitFlags = flags;
    info.ProcessMemoryLimit = bytes;
    return ::SetInformationJobObject(mJob, JobObjectExtendedLimitInformation, &info, sizeof(info)) != FALSE;
  }

  /**
   * A stack page is committed at its first use, and a C++ throw uses many: under the limit that would end the process.
   */
  [[gnu::noinline]] static void CommitStack()
  {
    char pages[256 * 1024];
    asm volatile("" : : "r"(pages) : "memory"); // or the compiler takes the array for as small as its use
  }

  HANDLE mJob;
  bool mHolds = false;
};

/**
 * The address space the process has reserved or committed. It allocates nothing.
 */
[[nodiscard]] inline std::size_t TakenAddressSpace()
{
  std::size_t taken = 0;
  const char* address = nullptr;
  MEMORY_BASIC_INFORMATION info{};
  while (::VirtualQuery(address, &info, sizeof(info)) == sizeof(info)) {
    if (info.State != MEM_FREE) {
      taken += info.RegionSize;
    }
    address = static_cast<const char*>(info.BaseAddress) + info.RegionSize;
  }
  return taken;
}
#else
class CommitLimit
{
public:
  explicit CommitLimit(
    [[maybe_unused]] const std::size_t spare
  )
  {
#if SCFA_PLATFORM_LINUX || SCFA_PLATFORM_ANDROID // RLIMIT_DATA counts every private page a program may write to
    std::array<char, 8192> status{};
    const int file = ::open("/proc/self/status", O_RDONLY | O_CLOEXEC);
    const bool read = file >= 0 && ::read(file, status.data(), status.size() - 1) > 0;
    if (file >= 0) {
      (void)::close(file);
    }
    const char* const taken = read ? std::strstr(status.data(), kTaken) : nullptr;
    if (taken == nullptr || ::getrlimit(kResource, &mBefore) != 0) {
      return;
    }
    rlimit limit = mBefore;
    limit.rlim_cur = std::strtoull(taken + std::strlen(kTaken), nullptr, 10) * 1024 + spare;
    mHolds = ::setrlimit(kResource, &limit) == 0;
#endif
  }

  ~CommitLimit()
  {
#if SCFA_PLATFORM_LINUX || SCFA_PLATFORM_ANDROID // RLIMIT_DATA counts every private page a program may write to
    if (mHolds) {
      (void)::setrlimit(kResource, &mBefore);
    }
#endif
  }

  CommitLimit(const CommitLimit&) = delete;
  CommitLimit& operator=(const CommitLimit&) = delete;

  [[nodiscard]] bool Holds() const
  {
    return mHolds;
  }

private:
#if SCFA_PLATFORM_LINUX || SCFA_PLATFORM_ANDROID // RLIMIT_DATA counts every private page a program may write to
  // Android's allocator answers with null when it cannot reserve addresses for a block, and ends the program when it
  // reserved them and may not use them.
  static constexpr auto kResource = SCFA_PLATFORM_ANDROID ? RLIMIT_AS : RLIMIT_DATA;
  static constexpr const char* kTaken = SCFA_PLATFORM_ANDROID ? "VmSize:" : "VmData:";
  rlimit mBefore{};
#endif
  bool mHolds = false;
};
#endif

/**
 * While it lives, the engine has no block of <smallest> bytes or more to give, to any thread. Smaller ones may still
 * be there.
 */
class NoMemoryLeft
{
public:
  explicit NoMemoryLeft(
    const std::size_t smallest
  )
    : mLimit(std::size_t{4} << 20)
  {
    if (!mLimit.Holds()) {
      return;
    }
    for (std::size_t bytes = std::size_t{1} << 20;; bytes = bytes / 2 > smallest ? bytes / 2 : smallest) {
      while (mCount < sBlocks.size() && (sBlocks[mCount] = ::operator new(bytes, std::nothrow)) != nullptr) {
        ++mCount;
      }
      if (bytes == smallest) {
        break;
      }
    }
    mHolds = mCount < sBlocks.size();
  }

  ~NoMemoryLeft()
  {
    while (GiveBackOne()) {}
  }

  NoMemoryLeft(const NoMemoryLeft&) = delete;
  NoMemoryLeft& operator=(const NoMemoryLeft&) = delete;

  /**
   * Whether the system took the limit and refused every size.
   */
  [[nodiscard]] bool Holds() const
  {
    return mHolds;
  }

  /**
   * The last block that was taken goes back, the smallest first. False: there is none left.
   */
  bool GiveBackOne()
  {
    if (mCount == 0) {
      return false;
    }
    ::operator delete(sBlocks[--mCount]);
    return true;
  }

private:
  static inline std::array<void*, std::size_t{1} << 19> sBlocks{};

  CommitLimit mLimit;
  std::size_t mCount = 0;
  bool mHolds = false;
};
