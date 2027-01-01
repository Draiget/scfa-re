// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Added in our engine implementation: platform::RenameToFree on a rename that replaces nothing
// (src/platform/NewFile.h).

#include "platform/NewFile.h"
#include "platform/PlatformDefines.h"

#include <cerrno>
#include <cstdio>
#include <fcntl.h>
#include <unistd.h>
#if SCFA_PLATFORM_LINUX // the kernel's names: Android's library is built for a version without the call
#include <linux/fs.h>
#include <sys/syscall.h>
#endif

namespace
{
  /**
   * What a step of the system said, 0 for done.
   */
  [[nodiscard]] std::expected<bool, std::error_code> Answer(
    const int why
  )
  {
    if (why == 0) {
      return true;
    }
    if (why == EEXIST) {
      return false;
    }
    return std::unexpected(std::error_code(why, std::generic_category()));
  }

  /**
   * One step of the system. ENOSYS, EINVAL or ENOTSUP: this system, or the file system, has none.
   */
  [[nodiscard]] int RenameInOneStep(
    const char* const from,
    const char* const to
  )
  {
#if SCFA_PLATFORM_LINUX // the kernel's names: Android's library is built for a version without the call
    return ::syscall(SYS_renameat2, AT_FDCWD, from, AT_FDCWD, to, RENAME_NOREPLACE) == 0 ? 0 : errno;
#elif SCFA_PLATFORM_MACOS // Apple's own call for it
    return ::renamex_np(from, to, RENAME_EXCL) == 0 ? 0 : errno;
#endif
  }
} // namespace

std::expected<bool, std::error_code> platform::LinkToFree(
  const std::filesystem::path& from,
  const std::filesystem::path& to
)
{
  if (::link(from.c_str(), to.c_str()) != 0) {
    return Answer(errno);
  }
  if (::unlink(from.c_str()) != 0) {
    const int why = errno;
    ::unlink(to.c_str());
    return Answer(why);
  }
  return true;
}

std::expected<bool, std::error_code> platform::ReserveFree(
  const std::filesystem::path& from,
  const std::filesystem::path& to
)
{
  const int taken = ::open(to.c_str(), O_WRONLY | O_CREAT | O_EXCL | O_CLOEXEC, 0600);
  if (taken < 0) {
    return Answer(errno);
  }
  ::close(taken);
  if (std::rename(from.c_str(), to.c_str()) != 0) {
    const int why = errno;
    ::unlink(to.c_str());
    return Answer(why);
  }
  return true;
}

std::expected<bool, std::error_code> platform::RenameToFree(
  const std::filesystem::path& from,
  const std::filesystem::path& to
)
{
  const int why = RenameInOneStep(from.c_str(), to.c_str());
  if (why != ENOSYS && why != EINVAL && why != ENOTSUP) {
    return Answer(why);
  }
  const auto linked = LinkToFree(from, to);
  return linked ? linked : ReserveFree(from, to); // no links here either, or a reason that the last way meets too
}
