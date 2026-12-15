// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "moho/resource/CAniResourceSkel.h"

#include "moho/resource/SScmFile.h"
#include "gpg/core/containers/ArchiveSerialization.h"
#include "gpg/core/containers/ReadArchive.h"
#include "gpg/core/containers/WriteArchive.h"
#include "moho/resource/RScmResource.h"
#include "moho/misc/FileWaitHandleSet.h"

namespace moho
{
  gpg::RType* CAniResourceSkel::sType = nullptr;

  /**
   * Delegates to the `CAniSkel` base ctor to parse the SCM skeleton, then installs the derived vtable (implicit) and
   * copies the resource name into `mName`.
   */
  CAniResourceSkel::CAniResourceSkel(
    const fa::string& name,
    const std::shared_ptr<const SScmFile>& file
  )
    : CAniSkel(file)
  {
    mName.assign(name, 0, fa::string::npos);
  }

  CAniResourceSkel::~CAniResourceSkel()
  {
    mName.tidy(true, 0u);
  }
} // namespace moho

namespace moho
{
  void CAniResourceSkel::MemberConstruct(
    gpg::ReadArchive& archive,
    const int,
    const gpg::RRef&,
    gpg::SerConstructResult& result
  )
  {
    fa::string path;
    archive.ReadString(&path);
    std::shared_ptr<const CAniSkel> skeleton;
    if (const std::shared_ptr<RScmResource> model = GetModel(path.c_str(), nullptr)) {
      skeleton = model->GetSkeleton();
    }
    result.SetShared(skeleton, 1u);
  }

  void CAniResourceSkel::MemberSaveConstructArgs(
    gpg::WriteArchive& archive,
    const int,
    const gpg::RRef&,
    gpg::SerSaveConstructArgsResult& result
  )
  {
    fa::string mountedPath;
    (void)FILE_ToMountedPath(&mountedPath, mName.c_str());
    archive.WriteString(&mountedPath);
    result.SetShared(1u);
  }

  struct CAniResourceSkelSaveConstruct : gpg::SerSaveConstructHelper<CAniResourceSkel>
  {};

  struct CAniResourceSkelConstruct : gpg::SerConstructHelper<CAniResourceSkel>
  {};
} // namespace moho

namespace
{
  moho::CAniResourceSkelSaveConstruct gCAniResourceSkelSaveConstruct;

  moho::CAniResourceSkelConstruct gCAniResourceSkelConstruct;
} // namespace
