// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#include "gpg/core/reflection/RStringType.h"

#include <cstring>
#include <typeinfo>
#include "gpg/core/reflection/StaticInitPhase.h"

namespace gpg
{
  class ReadArchive;
  class WriteArchive;
} // namespace gpg

namespace
{
  [[nodiscard]] stringTypeInfo& Acquire()
  {
    static stringTypeInfo sInstance;
    return sInstance;
  }

  struct Bootstrap
  {
    Bootstrap()
    {
      register_stringTypeInfoStartup();
    }
  };
  Bootstrap gBootstrap;
} // namespace

/**
 * Returns a copy of the string referenced by ref.mObj.
 */
fa::string RStringType::GetLexical(
  const gpg::RRef& ref
) const
{
  const auto* const value = static_cast<const fa::string*>(ref.mObj);
  return *value;
}

/**
 * Assigns null-terminated `str` into the fa::string at *ref.mObj.
 */
bool RStringType::SetLexical(
  const gpg::RRef& ref,
  const char* const str
) const
{
  auto* const out = static_cast<fa::string*>(ref.mObj);
  *out = fa::string{str, std::strlen(str)};
  return true;
}

RStringType::~RStringType() = default;

stringTypeInfo::stringTypeInfo()
  : RStringType()
{
  gpg::PreRegisterRType(typeid(fa::string), this);
}

stringTypeInfo::~stringTypeInfo() = default;

const char* stringTypeInfo::GetName() const
{
  return "string";
}

/**
 * Sets size = 28 (fa::string layout) and finalizes.
 */
void stringTypeInfo::Init()
{
  SCFA_LAYOUT_ASSERT(sizeof(fa::string) == 28, "fa::string is 28 bytes on x86");
  size_ = sizeof(fa::string);
  Finish();
}

void register_stringTypeInfoStartup()
{
  (void)Acquire();
}

// Phase-1 pre-registration: run these descriptor registrations ahead of
// every consumer that calls gpg::LookupRType. See StaticInitPhase.h.
GPG_PREREGISTER_INIT(
  register_stringTypeInfoStartup_3f2685,
  register_stringTypeInfoStartup
)
