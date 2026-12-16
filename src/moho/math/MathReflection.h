// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstddef>

#include <mutex>
#include "scfa/core/containers/String.h"
#include "scfa/core/reflection/Reflection.h"
#include "moho/math/VMatrix4.h"
#include "moho/math/Vector2f.h"
#include "moho/math/Vector3f.h"
#include "moho/math/Vector4f.h"
#include "moho/math/AxisAlignedBox3.h"
#include "moho/math/Quaternion.h"
#include "moho/math/Vector2.h"
#include "moho/math/Vector3.h"

namespace moho
{
  class CRandomStream;

  using Vector2i = moho::math::Vector2i;
  using Vector3i = moho::math::Vector3i;
  using Quaternionf = moho::math::Quaternionf;

  // Process-wide mutex used by math/random helper lanes.
  extern std::mutex math_GlobalRandomMutex;
  // Process-wide random stream used by math helper lanes.
  extern CRandomStream math_GlobalRandomStream;

  /**
   * Returns one process-global random sample in `[0, scale)` under
   * `math_GlobalRandomMutex`.
   */
  [[nodiscard]] double MathGlobalRandomUnitScaled(float scale);

  /**
   * Returns one process-global random sample in `[0, 1)` under
   * `math_GlobalRandomMutex`.
   */
  [[nodiscard]] double MathGlobalRandomUnitSafe();

  /**
   * Returns one process-global random sample in `[minValue, maxValue)` under
   * `math_GlobalRandomMutex`.
   */
  [[nodiscard]] double MathGlobalRandomRange(float minValue, float maxValue);

  struct VEulers3
  {
    /**
     * Reads `r`, `p`, `y`. Inlined into
     * `scfa::SerSaveLoadHelper<VEulers3>::Deserialize`.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    /**
     * Writes `r`, `p`, `y`. Inlined into
     * `scfa::SerSaveLoadHelper<VEulers3>::Serialize`.
     */
    void MemberSerialize(scfa::WriteArchive* archive) const;

    float r; // +0x00
    float p; // +0x04
    float y; // +0x08
  };

  /**
   * Converts Euler roll/pitch/yaw lanes into one quaternion orientation.
   */
  [[nodiscard]] moho::math::Quaternionf EulerToQuaternion(const VEulers3& orientation);

  struct VAxes3
  {
    /**
     * Saves this object's members.
     */
    void MemberSerialize(scfa::WriteArchive* archive);

    /**
     * Loads this object's members.
     */
    void MemberDeserialize(scfa::ReadArchive* archive);

    VAxes3() = default;

    /**
     * Builds one orthonormal basis matrix from quaternion lanes.
     */
    explicit VAxes3(const moho::math::Quaternionf& orientation);

    /**
     * Converts roll/pitch/yaw Euler lanes to quaternion and then expands that
     * quaternion into one orthonormal basis matrix.
     */
    explicit VAxes3(const VEulers3& orientation);

    /**
     * Rebuilds one orthonormal basis by deriving `vX` from `vY x vZ`, then
     * deriving `vZ` from `vX x vY`, and finally deriving `vY` from `vZ x vX`.
     */
    void OrthoNormalize();

    moho::math::Vector3f vX; // +0x00
    moho::math::Vector3f vY; // +0x0C
    moho::math::Vector3f vZ; // +0x18
  };

  /**
   * Returns a reference to the lazy-initialized identity `VAxes3` basis `(1,0,0)/(0,1,0)/(0,0,1)`. The first call
   * latches an init-once guard so subsequent calls skip the matrix write.
   */
  template <typename T>
  [[nodiscard]] const T& Identity();

  template <>
  [[nodiscard]] const VAxes3& Identity<VAxes3>();

  /**
   * Formats one `VAxes3` basis as `X=(...) Y=(...) Z=(...)` by reusing the
   * vector-lane string formatter.
   */
  [[nodiscard]] fa::string ToString(const VAxes3& value);

  class AxisAlignedBox3fTypeInfo final : public scfa::RType
  {
  public:
    AxisAlignedBox3fTypeInfo();

    ~AxisAlignedBox3fTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;
  };

  class Vector2iTypeInfo final : public scfa::RType
  {
  public:
    Vector2iTypeInfo();

    ~Vector2iTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;
  };

  class Vector3iTypeInfo final : public scfa::RType
  {
  public:
    Vector3iTypeInfo();

    ~Vector3iTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;
  };

  class Vector2fTypeInfo final : public scfa::RType
  {
  public:
    Vector2fTypeInfo();

    ~Vector2fTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;
  };

  class Vector3fTypeInfo final : public scfa::RType
  {
  public:
    Vector3fTypeInfo();

    ~Vector3fTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;
  };

  class Vector4fTypeInfo final : public scfa::RType
  {
  public:
    Vector4fTypeInfo();

    ~Vector4fTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;
  };

  class QuaternionfTypeInfo final : public scfa::RType
  {
  public:
    QuaternionfTypeInfo();

    ~QuaternionfTypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;
  };

  class VEulers3TypeInfo final : public scfa::RType
  {
  public:
    VEulers3TypeInfo();

    ~VEulers3TypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;
  };

  class VAxes3TypeInfo final : public scfa::RType
  {
  public:
    VAxes3TypeInfo();

    ~VAxes3TypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;
  };

  /**
   * Builds one orthonormal basis from a reference up vector and a forward
   * vector.
   */
  void VEC_LookAt(const moho::math::Vector3f& up, const moho::math::Vector3f& forward, VAxes3* axes);

  class VMatrix4TypeInfo final : public scfa::RType
  {
  public:
    VMatrix4TypeInfo();

    ~VMatrix4TypeInfo() override;

    [[nodiscard]] const char* GetName() const override;

    void Init() override;
  };

  void register_AxisAlignedBox3fTypeInfo();

  void register_Vector2iTypeInfo();

  void register_Vector3iTypeInfo();

  void register_Vector2fTypeInfo();

  void register_Vector3fTypeInfo();

  void register_Vector4fTypeInfo();

  void register_QuaternionfTypeInfo();

  void register_VEulers3TypeInfo();

  void register_VAxes3TypeInfo();

  void register_VMatrix4NaN();

  void register_VMatrix4TypeInfo();

  SCFA_LAYOUT_ASSERT(sizeof(AxisAlignedBox3fTypeInfo) == 0x64, "AxisAlignedBox3fTypeInfo size must be 0x64");
  SCFA_LAYOUT_ASSERT(sizeof(Vector2iTypeInfo) == 0x64, "Vector2iTypeInfo size must be 0x64");
  SCFA_LAYOUT_ASSERT(sizeof(Vector3iTypeInfo) == 0x64, "Vector3iTypeInfo size must be 0x64");
  SCFA_LAYOUT_ASSERT(sizeof(Vector2fTypeInfo) == 0x64, "Vector2fTypeInfo size must be 0x64");
  SCFA_LAYOUT_ASSERT(sizeof(Vector3fTypeInfo) == 0x64, "Vector3fTypeInfo size must be 0x64");
  SCFA_LAYOUT_ASSERT(sizeof(Vector4fTypeInfo) == 0x64, "Vector4fTypeInfo size must be 0x64");
  SCFA_LAYOUT_ASSERT(sizeof(QuaternionfTypeInfo) == 0x64, "QuaternionfTypeInfo size must be 0x64");
  SCFA_LAYOUT_ASSERT(sizeof(VEulers3TypeInfo) == 0x64, "VEulers3TypeInfo size must be 0x64");
  SCFA_LAYOUT_ASSERT(sizeof(VAxes3TypeInfo) == 0x64, "VAxes3TypeInfo size must be 0x64");
  SCFA_LAYOUT_ASSERT(sizeof(VMatrix4TypeInfo) == 0x64, "VMatrix4TypeInfo size must be 0x64");

  SCFA_LAYOUT_ASSERT(sizeof(VEulers3) == 0x0C, "VEulers3 size must be 0x0C");
  SCFA_LAYOUT_ASSERT(offsetof(VEulers3, r) == 0x00, "VEulers3::r offset must be 0x00");
  SCFA_LAYOUT_ASSERT(offsetof(VEulers3, p) == 0x04, "VEulers3::p offset must be 0x04");
  SCFA_LAYOUT_ASSERT(offsetof(VEulers3, y) == 0x08, "VEulers3::y offset must be 0x08");

  SCFA_LAYOUT_ASSERT(sizeof(VAxes3) == 0x24, "VAxes3 size must be 0x24");
  SCFA_LAYOUT_ASSERT(offsetof(VAxes3, vX) == 0x00, "VAxes3::vX offset must be 0x00");
  SCFA_LAYOUT_ASSERT(offsetof(VAxes3, vY) == 0x0C, "VAxes3::vY offset must be 0x0C");
  SCFA_LAYOUT_ASSERT(offsetof(VAxes3, vZ) == 0x18, "VAxes3::vZ offset must be 0x18");
} // namespace moho

/**
 * Enables/disables the SSE2 runtime lane by masking with the startup compatibility flag, then publishes and returns the
 * resulting mode value.
 */
extern "C" int __cdecl SetSse2Mode(int enableSse2);
