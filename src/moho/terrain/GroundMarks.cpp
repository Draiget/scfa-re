// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
#include "moho/terrain/GroundMarks.h"
#include "moho/terrain/GroundMarkFit.h"

#include <unordered_set>
#include <unordered_map>
#include <utility>

#include "lua/LuaTableIterator.h"

#include "moho/animation/CAniPose.h"
#include "moho/animation/CAniSkel.h"
#include "moho/console/CConCommand.h"
#include "moho/entity/UserEntity.h"
#include "moho/mesh/Mesh.h"
#include "moho/render/camera/GeomCamera3.h"
#include "moho/render/d3d/CD3DTextureBatcher.h"
#include "moho/render/textures/CD3DBatchTexture.h"
#include "moho/resource/RScmResource.h"
#include "moho/resource/blueprints/RUnitBlueprint.h"
#include "moho/sim/CWldSession.h"
#include "moho/sim/COGrid.h"
#include "moho/sim/STIMap.h"
#include "moho/unit/core/UserUnit.h"

namespace moho::groundmarks
{
  namespace
  {
    using Point = moho::math::Vector3f;
    using Texture = std::shared_ptr<CD3DBatchTexture>;
    int enabled = 0;
    TConVar<int> option(
      "ren_GroundMarks",
      "Fit movement marks to visible land units. 0 keeps the original splats, 1 replaces movement splats.",
      &enabled
    );

    constexpr std::size_t kModels = 512;
    constexpr std::size_t kUnits = 4096;
    constexpr int kMeshesPerTick = 6;
    constexpr int kQuadsPerTick = 1024;

    // Keep the FA tread pattern or print grain in the alpha plane. A dark
    // impression and a thin lighter lip stay legible on snow and basalt.
    // Build both into the same BC3 tile once, never read the screen back.
    template <int Height, int Width = kResolution, bool Reduced = false, typename Mask>
    Texture Relief(
      Mask sample,
      bool wheel = false
    )
    {
      constexpr int w = Width;
      std::array<std::uint8_t, w * Height> blocks{};
      for (int z = 0; z < Height; z += 4) {
        for (int x = 0; x < w; x += 4) {
          auto* block = &blocks[z * w + 4 * x];
          block[0] = 255;
          block[8] = static_cast<std::uint8_t>(kSoil);
          block[9] = static_cast<std::uint8_t>(kSoil >> 8);
          block[10] = static_cast<std::uint8_t>(kRim);
          block[11] = static_cast<std::uint8_t>(kRim >> 8);
          std::uint64_t alpha = 0;
          std::uint32_t colours = 0;
          for (int i = 0; i < 16; ++i) {
            const int u = x + i % 4, v = z + i / 4;
            int depth = sample(u, v);
            constexpr int offset = Height == Width && !Reduced ? 2 : 1;
            int lip = u >= offset && v >= offset ? std::max(0, sample(u - offset, v - offset) - depth) : 0;
            if constexpr (Width == Fracture::side) {
              // Thin chipped stone along one side, with no halo at the tip.
              lip = depth > 0 || u >= Width - 1 || v >= Height - 1 ? 0 : lip / 2;
            }
            if constexpr (Reduced)
              if (u == Width - 1 || v == Height - 1)
                lip = 0;
            if constexpr (Height != Width) {
              // Follow the grain at the outer shoulder. A constant bright
              // line here would turn a narrow track into a pair of rails.
              if (u >= 26 && u <= 30)
                lip = std::max(lip, Shoulder(sample(24, v), wheel));
              depth = StripCoverage(u, depth);
              lip = StripCoverage(u, lip);
            }
            lip = Reduced ? lip * 4 / 5 : lip * 3 / 4;
            const int coverage = std::max(depth, lip);
            const unsigned opacity = std::min(7, (coverage + 18) / 36);
            const unsigned code = opacity == 0 ? 1 : opacity == 7 ? 0 : 8 - opacity;
            alpha |= static_cast<std::uint64_t>(code) << (3 * i);
            if (lip > depth)
              colours |= 1U << (2 * i);
          }
          for (int j = 0; j < 6; ++j)
            block[j + 2] = static_cast<std::uint8_t>(alpha >> (8 * j));
          for (int j = 0; j < 4; ++j)
            block[j + 12] = static_cast<std::uint8_t>(colours >> (8 * j));
        }
      }
      return CD3DBatchTexture::FromDXT5(w, Height, blocks.data(), 4 * w);
    }

    Texture Footprint(
      const Texture& source,
      const Sole& sole
    )
    {
      if (!source || source->mWidth != 64 || source->mHeight != 64)
        return {};
      return Relief<32>([&](int u, int v) -> int {
        if (!sole[v][u] || u == 0 || v == 0 || u == 31 || v == 31)
          return 0;
        const int grain = 84 + source->GetAlphaAt(u + 16, v + 16) * 2 / 3;
        const int neighbours = sole[v][u - 1] + sole[v][u + 1] + sole[v - 1][u] + sole[v + 1][u];
        return grain * (4 + neighbours) / 8;
      });
    }

    Texture Lane(
      Kind kind,
      Pattern pattern
    )
    {
      const bool wheel = kind == Kind::Wheel;
      const bool narrow = pattern == Pattern::ThinTyre || pattern == Pattern::ThinTrack;
      const bool wide = pattern == Pattern::WideTyre || pattern == Pattern::WideTrack;
      const auto source = CD3DBatchTexture::FromFile(
        wheel ? "/env/common/splats/tank_treads_albedo.dds" : "/env/common/splats/tank_treads002_albedo.dds", 0
      );
      if (!source || !source->mWidth || !source->mHeight)
        return {};
      // One strip of the paired FA texture. Preserve the thin tyre grooves
      // when bringing a 256 square texture down to a 32 by 64 atlas tile.
      std::array<std::uint8_t, 32 * 64> lane{};
      for (int z = 0; z < 64; ++z)
        for (int x = 1; x < 31; ++x) {
          const int u = (wheel ? 184 : 2) + x * 70 / 32;
          int sum = 0;
          for (int j = 0; j < 4; ++j)
            for (int i = 0; i < 2; ++i)
              sum += source->GetAlphaAt((u + i) * source->mWidth / 256, (4 * z + j) * source->mHeight / 256);
          const int floor = (x >= 3 && x <= 26) ? (wheel ? 95 : 72) : 0;
          // Keep narrow strips legible. Split the broader tread blocks or
          // leave a pair of recessed channels in a broad tyre.
          int depth = std::clamp(sum / (wheel ? 4 : 7), floor, 255);
          if (narrow && floor)
            depth = std::min(255, depth + 28);
          if (wide && (wheel ? (x == 10 || x == 11 || x == 20 || x == 21) : (x >= 14 && x <= 16)))
            depth /= 3;
          lane[z * 32 + x] = static_cast<std::uint8_t>(depth);
        }
      return Relief<64 * kLaneRepeats>([&](int u, int v) -> int {
        return lane[(v % 64) * 32 + u];
      }, wheel);
    }

    struct Brush
    {
      Texture texture;
      Kind kind;
      bool fractured = false;
      const scfa::Rect2f* rect = nullptr;
      unsigned view = 0;
    };

    struct SoleHash
    {
      std::size_t operator()(
        const Sole& sole
      ) const noexcept
      {
        std::size_t hash = 0;
        for (const auto& row : sole)
          hash = hash * 16777619u ^ row.to_ulong();
        return hash;
      }
    };

    // A batch belongs to one tick. The GPU transforms its world positions
    // with the current camera. Only the clipping, fade and width tests below
    // can make those positions or their colours change between two draws.
    struct Batch
    {
      std::vector<CWldSplat::SplatVertex> vertices;
      std::vector<std::pair<Brush*, scfa::Rect2f>> textures;
      MarkView view;
      float smallestPixel = 0;
      bool clipped = false;

      static MarkView Describe(
        const GeomCamera3& camera
      )
      {
        const auto& p = camera.tranform.pos_;
        const auto& r = camera.viewport.r[2];
        MarkView key{{p.x, p.y, p.z}, {r.x, r.y, r.z, r.w}};
        std::size_t i = 0;
        for (const auto& plane : camera.solid2.planes_)
          key.planes[i++] = {plane.Normal.x, plane.Normal.y, plane.Normal.z, -plane.Constant};
        return key;
      }

      bool SameAtlas(
        CD3DTextureBatcher& atlas
      ) const
      {
        // An atlas restart can move UVs even without a simulation tick.
        for (const auto& [brush, old] : textures) {
          const auto* r = atlas.AddTexture(brush->texture);
          if (!r || r->x0 != old.x0 || r->z0 != old.z0 || r->x1 != old.x1 || r->z1 != old.z1)
            return false;
        }
        return true;
      }
    };

    struct Pad
    {
      Kind kind;
      int bone;
      Point centre;
      Point forward;
      float width, length;
      Brush* brush;
    };

    struct Rig
    {
      std::weak_ptr<RScmResource> model;
      std::bitset<256> hidden;
      std::vector<Pad> pads;
      float span = 0, area = 0;
    };

    struct Sample
    {
      Point last{};
      Step step;
      bool onGround = false;
      std::uint8_t extensions = 0;
      std::uint16_t slot = 0;
      std::uint32_t epoch = 0;
    };

    struct Trail
    {
      const Rig* rig = nullptr;
      Point centre{};
      float scale = 0;
      int seen = -1;
      int life = 0;
      std::array<Sample, kContacts> samples{};
    };

    struct Stamp
    {
      std::array<Point, 4> corners;
      Brush* brush;
      int tick, life;
      float reach;
      float width;
      float filled = 1.f;
      float radius = 0;

      Point Centre() const
      {
        return (corners[0] + corners[2]) * .5f;
      }

      // The width floor expands a lane only across its width. A sphere
      // several times the full length submits too many off-screen strips.
      void Bound()
      {
        const Point centre = Centre();
        const int opposite = brush->kind == Kind::Foot ? 2 : 1;
        const float scale = (WidthLimit(brush->kind, brush->fractured) - 1.f) * .5f;
        float squared = 0;
        for (int j = 0; j < 4; ++j) {
          const Point p = corners[j] - centre;
          const Point expanded = p + (corners[j] - corners[j ^ opposite]) * scale;
          squared = std::max(
            squared,
            std::max(
              p.x * p.x + p.y * p.y + p.z * p.z,
              expanded.x * expanded.x + expanded.y * expanded.y + expanded.z * expanded.z
            )
          );
        }
        radius = std::sqrt(squared) + .001f;
      }
    };

    float Distance(
      const Point& a,
      const Point& b
    )
    {
      const float x = a.x - b.x, z = a.z - b.z;
      return std::sqrt(x * x + z * z);
    }

    bool Visible(
      UserEntity& entity
    )
    {
      const auto& data = entity.mVariableData;
      return !data.mIsDead && !data.mIsBeingBuilt && data.mVisibilityMode != EUserEntityVisibilityMode::Hidden &&
        entity.mMeshInstance && !entity.mMeshInstance->isHidden && !entity.mMeshInstance->isLocked &&
        !entity.GetAttachmentParent();
    }

    bool Eligible(
      const UserUnit& unit,
      const RUnitBlueprint& bp
    )
    {
      const auto type = bp.Physics.MotionType;
      return (type == RULEUMT_Land || type == RULEUMT_Amphibious || type == RULEUMT_AmphibiousFloating ||
              type == RULEUMT_Biped) &&
        bp.Physics.MaxSpeed > 0 && bp.IsMobile() && unit.IsInCategory("MOBILE") && !unit.IsInCategory("AIR") &&
        !unit.IsInCategory("STRUCTURE") && !unit.IsInCategory("NAVAL") && !unit.IsInCategory("INSIGNIFICANTUNIT");
    }

    // Only the UI copy of the final blueprint. Some mod walkers call all
    // their bones ObjectNN. A parked artillery support can be named Foot.
    Motion Locomotion(
      const UserUnit& unit,
      CWldSession& session
    )
    {
      if (session.mState) {
        auto blueprint = unit.GetBlueprint()->GetLuaBlueprint(session.mState);
        if (blueprint.IsTable()) {
          auto display = blueprint["Display"];
          if (display.IsTable()) {
            if (display["AnimationWalk"].IsString())
              return Motion::Walk;
            auto effects = display["MovementEffects"];
            if (effects.IsTable()) {
              auto land = effects["Land"];
              if (land.IsTable() && land["Treads"].IsTable())
                return Motion::Roll;
            }
          }
        }
      }
      return unit.IsInCategory("BOT") ? Motion::Walk : Motion::Unknown;
    }

    // The UI blueprint copy includes mod-supplied paths that have no
    // recognisable name. Read it once per history, never from the sim.
    using Names = std::unordered_set<std::string>;
    std::string TextureKey(
      std::string_view name
    )
    {
      std::string key(name);
      for (char& c : key) {
        if (c >= 'A' && c <= 'Z')
          c = static_cast<char>(c + 'a' - 'A');
        if (c == '\\')
          c = '/';
      }
      if (key.find('/') == std::string::npos)
        key = "/env/common/splats/" + key;
      if (!key.ends_with(".dds"))
        key += ".dds";
      return key;
    }

    void ReadMovementNames(
      CWldSession& session,
      Names& names
    )
    {
      if (!session.mState)
        return;
      auto blueprints = session.mState->GetGlobal("__blueprints");
      if (!blueprints.IsTable())
        return;
      for (LuaPlus::LuaTableIterator it(&blueprints, 1); !it.m_isDone; it.Next()) {
        LuaPlus::LuaObject bp(it.GetValue());
        if (!bp.IsTable())
          continue;
        auto d = bp["Display"];
        if (!d.IsTable())
          continue;
        auto effects = d["MovementEffects"];
        if (!effects.IsTable())
          continue;
        for (LuaPlus::LuaTableIterator layer(&effects, 1); !layer.m_isDone; layer.Next()) {
          LuaPlus::LuaObject entry(layer.GetValue());
          if (!entry.IsTable())
            continue;
          auto collect = [&](LuaPlus::LuaObject table, bool walking) {
            if (!table.IsTable())
              return;
            auto rows = table[walking ? "Bones" : "TreadMarks"];
            if (!rows.IsTable())
              return;
            for (LuaPlus::LuaTableIterator part(&rows, 1); !part.m_isDone; part.Next()) {
              LuaPlus::LuaObject row(part.GetValue());
              if (!row.IsTable())
                continue;
              auto tread = walking ? row["Tread"] : row;
              if (!tread.IsTable())
                continue;
              auto mark = tread["TreadMarks"];
              if (mark.IsString() && *mark.GetString() && !MovementTexture(mark.GetString()))
                names.insert(TextureKey(mark.GetString()));
            }
          };
          collect(entry["Treads"], false);
          collect(entry["Footfall"], true);
        }
      }
    }
  } // namespace

  struct History
  {
    CWldSession* owner = nullptr;
    const STIMap* map = nullptr;
    const UserArmy* focus = nullptr;
    int tick = -1, remaining = 0, models = 0;
    unsigned view = 0;
    std::uint64_t revision = 0;
    std::vector<const GeomCamera3*> cameras;
    scfa::fastvector<UserEntity*> visible;
    // Stamps hold pointers into these non-moving entries for their lifetime.
    std::array<Brush, static_cast<unsigned>(Pattern::Block)> lanes{};
    Brush spike{}, smallSpike{};
    std::unordered_map<Sole, Brush, SoleHash> soles;
    Texture print;
    Names authored;
    std::unordered_multimap<const RScmResource*, Rig> rigs;
    std::unordered_map<std::uint32_t, Trail> trails;
    std::vector<Stamp> marks;
    Batch batch;
    // Open strip handles are indices, so vector growth is safe. Compaction
    // invalidates all of them. The next segment still starts at sample.last.
    std::uint32_t epoch = 1;
    int lastPrune = -1;
    std::size_t historyLimit = kBaseHistory;

    void TrimHistory(
      bool inserting
    )
    {
      const auto drop = HistoryDrop(marks.size(), historyLimit, inserting);
      if (!drop)
        return;
      marks.erase(marks.begin(), marks.begin() + drop);
      ++epoch;
      batch.vertices.clear();
    }

    Brush* SelectBrush(
      const Contact& pad,
      Pattern pattern
    )
    {
      if (pad.kind != Kind::Foot) {
        auto& lane = lanes[static_cast<unsigned>(pattern)];
        if (!lane.texture)
          lane = {Lane(pad.kind, pattern), pad.kind};
        return &lane;
      }
      if (pattern == Pattern::Spike) {
        if (!spike.texture) {
          const auto stone = Puncture();
          const auto full = [&](int u, int v) -> int {
            return stone.depth[v][u];
          };
          const auto small = [&](int u, int v) {
            return stone.Reduced(u, v);
          };
          spike = {Relief<Fracture::side, Fracture::side>(full), Kind::Foot, true};
          smallSpike = {Relief<kResolution, kResolution, true>(small), Kind::Foot, true};
        }
        return &spike;
      }
      const auto& shape = pattern == Pattern::Fitted ? pad.sole : TemplateSole(pattern);
      auto [it, inserted] = soles.try_emplace(shape);
      if (inserted) {
        if (!print)
          print = CD3DBatchTexture::FromFile("/env/common/splats/CommanderPrint_albedo.dds", 0);
        it->second = {Footprint(print, shape), Kind::Foot};
      }
      return &it->second;
    }

    Rig* Resolve(
      UserUnit& unit,
      MeshInstance& mesh
    )
    {
      const auto resource = mesh.mesh->GetResource(0);
      if (!resource || !resource->mFile)
        return nullptr;
      const auto& file = *resource->mFile;
      // Upgrade meshes can contain several mutually exclusive chassis.
      // The hardware palette hides these vertices. Ignore the same bones
      // in the bounds, area and contact fit, including on a live upgrade.
      std::bitset<256> hidden;
      if (mesh.curPose) {
        const auto& bones = mesh.curPose->mBones;
        const auto count = std::min<std::size_t>(file.mSkinBoneCount, hidden.size());
        for (std::size_t i = 0; i < count; ++i)
          if (i >= bones.size() || !bones[i].mVisible)
            hidden.set(i);
      }
      const auto [first, end] = rigs.equal_range(resource.get());
      for (auto it = first; it != end; ++it)
        if (it->second.hidden == hidden && !it->second.model.expired())
          return &it->second;
      if (!models || rigs.size() >= kModels)
        return nullptr;
      --models;
      auto& rig = rigs.emplace(resource.get(), Rig{})->second;
      rig.model = resource;
      rig.hidden = hidden;
      const auto skeleton = resource->GetSkeleton();
      if (!skeleton || !file.mVertexCount || !file.mIndexCount || file.mVertexCount > 65536)
        return nullptr;
      // Some exporters leave the mesh Z-up and put the conversion on the
      // skeleton root. Fit in unit space, undo that basis before skinning.
      const auto* root = skeleton->GetBone(0);
      if (!root)
        return nullptr;
      const auto basis = VTransform::Compose(root->mBoneTransform, root->mLocalTransform);
      const auto inverse = basis.Inverse();
      std::span<const SScmVertex> vertices(scm_file::GetVertices(file), file.mVertexCount);
      std::vector<SScmVertex> upright;
      if (std::abs(basis.orient_.w) < .99999f) {
        upright.assign(vertices.begin(), vertices.end());
        for (auto& v : upright) {
          Point p;
          basis.Apply({v.mLocalPositionX, v.mLocalPositionY, v.mLocalPositionZ}, &p);
          v.mLocalPositionX = p.x;
          v.mLocalPositionY = p.y;
          v.mLocalPositionZ = p.z;
        }
        vertices = upright;
      }
      const auto layout =
        Measure(vertices, {scm_file::GetIndices(file), file.mIndexCount}, [&](int i) -> std::string_view {
        const auto* b = skeleton->GetBone(i);
        return b && b->mBoneName ? b->mBoneName : "";
      }, Locomotion(unit, *owner), hidden);
      rig.span = layout.span;
      for (const auto& contact : layout.contacts) {
        Point centre(contact.x, contact.y, contact.z), forward(0, 0, 1);
        if (contact.kind == Kind::Foot) {
          const auto* bone = skeleton->GetBone(contact.bone);
          if (!bone)
            continue;
          // Ignore the lower leg when a descendant actually carries the sole.
          const bool parent = std::ranges::any_of(layout.contacts, [&](const auto& other) {
            auto* b = skeleton->GetBone(other.bone);
            for (unsigned depth = 0; b && b->mParentBoneIndex >= 0 && depth < file.mSkinBoneCount; ++depth) {
              if (b->mParentBoneIndex == contact.bone)
                return true;
              b = skeleton->GetBone(b->mParentBoneIndex);
            }
            return false;
          });
          if (parent)
            continue;
          if (!upright.empty()) {
            Point bind;
            inverse.Apply(centre, &bind);
            centre = bind;
            forward = inverse.orient_.Rotate(forward);
          }
          Point local;
          (void)bone->mBoneTransform.Apply(centre, &local);
          centre = local;
          forward = bone->mBoneTransform.orient_.Rotate(forward);
        }
        const auto pattern = Classify(contact, rig.span);
        auto* brush = SelectBrush(contact, pattern);
        const float diameter = pattern == Pattern::Spike ? FractureDiameter(contact, rig.span) : 0;
        if (!brush->texture)
          continue;
        rig.pads.push_back(
          {contact.kind,
           contact.bone,
           centre,
           forward,
           diameter > 0 ? diameter : contact.width,
           diameter > 0 ? diameter : contact.length,
           brush}
        );
        rig.area += contact.area;
      }
      return &rig;
    }

    bool Dry(
      const Point& p,
      float& ground
    ) const
    {
      const auto& field = *map->GetHeightField();
      if (!(p.x >= 0 && p.z >= 0 && p.x < field.width - 1 && p.z < field.height - 1 && std::isfinite(p.y)))
        return false;
      ground = field.GetElevation(p.x, p.z);
      return ground >= map->GetWaterElevationAt(p.x, p.z);
    }

    bool Replaced(
      CWldSplat& splat
    ) const
    {
      using Class = CWldSplat::Contact;
      if (splat.mContact == Class::Unchecked) {
        const std::string_view path = splat.mNames[0].c_str();
        const bool movement = MovementTexture(path) || (!authored.empty() && authored.contains(TextureKey(path)));
        splat.mContact = movement ? Class::Movement : Class::Ordinary;
      }
      return splat.mContact == Class::Movement;
    }

    // A conservative upper bound for the distance check in Append. Include
    // terrain elevation, and tighten it when expired stamps are removed.
    float ceiling = std::numeric_limits<float>::lowest();

    void Include(
      const Stamp& mark
    )
    {
      ceiling = std::max(ceiling, mark.corners.front().y + ViewRange(mark.reach));
    }

    bool Project(
      Stamp& mark
    )
    {
      for (auto& p : mark.corners)
        if (!Dry(p, p.y))
          return false;
      mark.Bound();
      Include(mark);
      return true;
    }

    void Place(
      const Point& p,
      float fx,
      float fz,
      float width,
      float length,
      Brush* brush,
      int life,
      Sample* lane = nullptr,
      float filled = 1.f
    )
    {
      if (remaining <= 0)
        return;
      const float dx = fz * width * .5f, dz = -fx * width * .5f;
      fx *= length * .5f;
      fz *= length * .5f;
      Stamp mark{
        {Point(p.x - dx - fx, 0, p.z - dz - fz),
         Point(p.x + dx - fx, 0, p.z + dz - fz),
         Point(p.x + dx + fx, 0, p.z + dz + fz),
         Point(p.x - dx + fx, 0, p.z - dz + fz)},
        brush,
        tick,
        life,
        std::max(width, length),
        brush->kind == Kind::Foot ? std::min(width, length) : width,
        filled
      };
      if (!Project(mark))
        return;
      --remaining;
      if (marks.size() >= historyLimit)
        TrimHistory(true);
      if (lane) {
        static_assert(kMaxHistory - 1 <= std::numeric_limits<decltype(lane->slot)>::max());
        lane->slot = static_cast<std::uint16_t>(marks.size());
        lane->epoch = epoch;
        lane->extensions = 0;
      }
      marks.push_back(mark);
    }

    bool Extend(
      Sample& sample,
      const Point& p,
      float width,
      float pitch
    )
    {
      // Bound the time by which extending the tail can refresh its start.
      if (sample.epoch != epoch || sample.slot >= marks.size() || sample.extensions >= 6)
        return false;
      auto& mark = marks[sample.slot];
      if (mark.tick != tick - 1 || mark.life <= 0)
        return false;
      auto& c = mark.corners;
      const float x = (c[0].x + c[1].x) * .5f, z = (c[0].z + c[1].z) * .5f;
      if (!CanExtend(
            sample.last.x - x, sample.last.z - z, p.x - sample.last.x, p.z - sample.last.z, width, LaneRun(pitch)
          ))
        return false;
      const float dx = p.x - x, dz = p.z - z;
      const float run = std::sqrt(dx * dx + dz * dz);
      if (run > LaneRun(pitch))
        return false;
      const float s = width * .5f / run;
      Point right(p.x + dz * s, 0, p.z - dx * s), left(p.x - dz * s, 0, p.z + dx * s);
      if (!Dry(right, right.y) || !Dry(left, left.y))
        return false;
      const float fraction = ((sample.last.x - x) * dx + (sample.last.z - z) * dz) / (dx * dx + dz * dz);
      if (!FollowsGround(c[1].y, c[2].y, right.y, fraction) || !FollowsGround(c[0].y, c[3].y, left.y, fraction))
        return false;
      c[2] = right;
      c[3] = left;
      mark.reach = std::max(width, std::min(run, 1.5f * pitch));
      mark.filled = LaneV(run, pitch);
      mark.tick = tick;
      ++sample.extensions;
      mark.Bound();
      Include(mark);
      return true;
    }

    void Follow(
      UserUnit& unit,
      const Rig& rig,
      float speed
    )
    {
      auto& mesh = *unit.mMeshInstance;
      if (mesh.InterpolatedFieldsStale())
        mesh.UpdateInterpolatedFields();
      const auto centre = mesh.interpolatedPosition;
      const float scale = mesh.scale.x;
      const float size = scale * rig.span;
      if (!(size > .01f && size < 150.f))
        return;
      auto& trail = trails[unit.mParams.mEntityId];
      if (trail.seen == tick)
        return;
      const float travel = Distance(centre, trail.centre);
      const bool reset = trail.rig != &rig || scale != trail.scale || !Continuous(tick - trail.seen, travel, speed);
      if (reset) {
        trail.samples = {};
        trail.life = Lifetime(size, rig.area * scale * scale);
      }
      trail.rig = &rig;
      trail.centre = centre;
      trail.scale = scale;
      trail.seen = tick;
      if (!reset && travel < .0001f && !unit.IsUnitState(UNITSTATE_Moving))
        return;
      const int life = trail.life;
      for (std::size_t i = 0; i < rig.pads.size() && remaining > 0; ++i) {
        const auto& pad = rig.pads[i];
        auto& sample = trail.samples[i];
        const bool foot = pad.kind == Kind::Foot;
        Point p, forward;
        if (foot) {
          if (
            !mesh.curPose || static_cast<std::size_t>(pad.bone) >= mesh.curPose->mBones.size() ||
            !mesh.curPose->mBones[pad.bone].mVisible
          ) {
            sample = {};
            continue;
          }
          // Same bind-to-bone transform, scale and blended skin pose as HardwareMeshBatch.
          const auto& bone = mesh.curPose->mBones[pad.bone].GetCompositeTransform();
          (void)bone.Apply(pad.centre * scale, &p);
          forward = bone.orient_.Rotate(pad.forward);
        } else {
          p = centre + mesh.curOrientation.Rotate(pad.centre * scale);
          forward = mesh.curOrientation.Rotate(pad.forward);
        }
        float ground;
        const float width = pad.width * scale, length = pad.length * scale;
        const float tolerance = std::clamp(.03f * size, .018f, .32f);
        if (!Dry(p, ground) || std::abs(p.y - ground) > .4f * size + .16f) {
          sample = {};
          continue;
        }
        if (foot) {
          const float norm = std::sqrt(forward.x * forward.x + forward.z * forward.z);
          const float contact = StrikeTolerance(size);
          if (sample.step.Touch(p.y - ground, contact) && norm > .3f && p.y - ground > -.12f * size - .06f) {
            const float magnification = pad.brush->fractured ? 1.f : SoleScale(width, length, size);
            Place(
              p, forward.x / norm, forward.z / norm, width * magnification, length * magnification, pad.brush, life
            );
          }
          continue;
        }
        if (std::abs(p.y - ground) > tolerance * 3.f + .04f) {
          sample = {};
          continue;
        }
        if (!sample.onGround) {
          sample.last = p;
          sample.onGround = true;
          continue;
        }
        const float run = Distance(p, sample.last);
        if (run < .002f)
          continue;
        const float strip = LaneWidth(width, size);
        const float spacing = StripLength(strip, length);
        if (Extend(sample, p, strip, spacing)) {
          sample.last = p;
          continue;
        }
        sample.epoch = 0;
        const auto start = sample.last;
        sample.last = p;
        // Subdivide long steps at high speed so the path follows the ground.
        const auto count = std::clamp(static_cast<int>(std::ceil(run / (1.5f * spacing))), 1, 6);
        const float dx = p.x - start.x, dz = p.z - start.z;
        for (int j = 0; j < count; ++j) {
          const float t = (j + .5f) / count;
          Place(
            Point(start.x + dx * t, 0, start.z + dz * t),
            dx / run,
            dz / run,
            strip,
            run / count * 1.0125f,
            pad.brush,
            life,
            &sample,
            LaneV(run / count, spacing)
          );
        }
      }
    }

    void Update(
      const GeomCamera3& camera
    )
    {
      if (tick != owner->mGameTick) {
        batch.vertices.clear();
        std::erase_if(trails, [&](const auto& entry) {
          return entry.second.seen != tick;
        });
        cameras.clear();
        remaining = kQuadsPerTick;
        models = kMeshesPerTick;
        tick = owner->mGameTick;
        if (tick - lastPrune >= 10) {
          ceiling = std::numeric_limits<float>::lowest();
          const auto removed = std::erase_if(marks, [&](const Stamp& mark) {
            if (tick - mark.tick >= mark.life)
              return true;
            Include(mark);
            return false;
          });
          if (removed)
            ++epoch;
          lastPrune = tick;
        }
      }
      if (
        camera.tranform.pos_.y > map->GetHeightField()->GetBounds3D().Max.y + 200.f ||
        std::ranges::find(cameras, &camera) != cameras.end() || !remaining
      )
        return;
      cameras.push_back(&camera);
      // A second view may add to the same history within a tick.
      batch.vertices.clear();
      auto* db = owner->GetEntitySpatialDbStorage();
      if (!db)
        return;
      visible.clear();
      CGeomSolid3 volume(camera.solid2);
      db->CollectInVolume(visible, ENTITYTYPE_Unit, &volume);
      for (auto* entity : visible) {
        if (!entity || !Visible(*entity))
          continue;
        auto* unit = entity->IsUserUnit();
        if (
          !unit ||
          (entity->mVariableData.mVisibilityMode == EUserEntityVisibilityMode::ReconGrid &&
           !(unit->mIntelStateFlags & 0x08u))
        )
          continue;
        const auto* bp = unit->GetBlueprint();
        auto& mesh = *entity->mMeshInstance;
        if (!bp || !mesh.mesh)
          continue;
        const auto offset = mesh.endTransform.pos_ - camera.tranform.pos_;
        if (offset.x * offset.x + offset.y * offset.y + offset.z * offset.z > 200.f * 200.f || !Eligible(*unit, *bp))
          continue;
        const auto* rig = Resolve(*unit, mesh);
        if (!rig || rig->pads.empty())
          continue;
        if (trails.size() >= kUnits && !trails.contains(unit->mParams.mEntityId))
          continue;
        Follow(*unit, *rig, bp->Physics.MaxSpeed);
        if (!remaining)
          break;
      }
    }
  };

  void Prepare(
    CDecalManager& manager,
    const GeomCamera3& camera,
    scfa::fastvector<CWldTerrainDecal*>& visible,
    std::size_t outputLimit
  )
  {
    auto& state = manager.mGroundMarks;
    auto* session = enabled == 1 ? WLD_GetSession() : nullptr;
    const auto* map = session ? session->GetSTIMap() : nullptr;
    if (
      state &&
      (!map || !map->GetHeightField() || state->owner != session || state->map != map ||
       state->focus != session->GetFocusArmy() || session->mGameTick < state->tick)
    ) {
      state.reset();
      for (auto* splat : manager.mSplats)
        if (splat)
          splat->mContact = CWldSplat::Contact::Unchecked;
    }
    if (!map || !map->GetHeightField())
      return;
    if (!state) {
      state = std::make_shared<History>();
      state->owner = session;
      state->map = map;
      state->focus = session->GetFocusArmy();
      ReadMovementNames(*session, state->authored);
    }
    const auto limit = HistoryLimit(outputLimit);
    if (state->historyLimit != limit) {
      state->historyLimit = limit;
      state->TrimHistory(false);
    }
    state->Update(camera);
    visible.erase(
      std::remove_if(
        visible.begin(),
        visible.end(),
        [&](auto* p) {
      return state->Replaced(*static_cast<CWldSplat*>(p));
    }
      ),
      visible.end()
    );
  }

  template <std::size_t N>
  void Append(
    CDecalManager& manager,
    const GeomCamera3& camera,
    CD3DTextureBatcher* atlas,
    scfa::core::FastVectorN<CWldSplat::SplatVertex, N>& output,
    SplatOutputBudget& budget
  )
  {
    if (!manager.mGroundMarks || !atlas)
      return;
    auto& h = *manager.mGroundMarks;
    if (h.marks.empty() || camera.tranform.pos_.y > h.map->GetHeightField()->GetBounds3D().Max.y + 200.f)
      return;
    const auto revision = HeightFieldRevision(h.map->GetHeightField());
    if (h.revision != revision) {
      h.batch.vertices.clear();
      h.revision = revision;
      h.ceiling = std::numeric_limits<float>::lowest();
      for (auto& mark : h.marks)
        if (!h.Project(mark))
          mark.life = 0;
    }
    if (camera.tranform.pos_.y > h.ceiling)
      return;
    auto& batch = h.batch;
    const auto start = output.Size();
    bool capture = h.marks.size() >= 256 && camera.solid2.planes_.Size() == 6;
    if (capture) {
      const auto view = Batch::Describe(camera);
      if (
        !batch.vertices.empty() &&
        BatchFits((start + batch.vertices.size()) / 4, budget.available, budget.limit, batch.clipped) &&
        batch.view.Covers(view, batch.smallestPixel) && batch.SameAtlas(*atlas)
      ) {
        output.InsertAt(output.end(), batch.vertices.data(), batch.vertices.data() + batch.vertices.size());
        return;
      }
      batch.view = view;
    }
    // The border must never displace a visible mark at a low budget.
    const bool pan = capture && start / 4 + h.marks.size() <= budget.limit;
    const float border = pan ? MarkView::border : 0.f;
    batch.smallestPixel = pan ? 1.f : 0.f;
    batch.clipped = false;
    batch.vertices.clear();
    batch.textures.clear();
    ++h.view;
    // GeomCamera3 already divides the view width by the viewport width.
    const auto& row = camera.viewport.r[2];
    for (auto it = h.marks.rbegin(); it != h.marks.rend(); ++it) {
      const auto& mark = *it;
      const int age = h.tick - mark.tick;
      if (age >= mark.life)
        continue;
      const auto& p = mark.corners.front();
      const auto diff = camera.tranform.pos_ - p;
      const float distance = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
      const float farDistance = ViewRange(mark.reach);
      if (distance >= (farDistance + border) * (farDistance + border))
        continue;
      moho::math::Sphere3f sphere{};
      sphere.Center = mark.Centre();
      sphere.Radius = mark.radius + border;
      if (!camera.solid2.Intersects(sphere))
        continue;
      // Fade starts at sqrt(2/3) of the radius. Leave room for the
      // whole pan, including a mark just beyond the distance cutoff.
      if (distance > .64f * farDistance * farDistance)
        batch.smallestPixel = 0;
      if (distance >= farDistance * farDistance)
        continue;
      if (output.Size() / 4 >= budget.available && !TryGrowSplatOutput(output, budget)) {
        // At a hard limit the exact same view can reuse the newest
        // records. Never cache an allocation failure or a partial atlas.
        batch.clipped = true;
        batch.smallestPixel = 0;
        capture = capture && budget.available == budget.limit;
        break;
      }
      const float pixel = p.x * row.x + p.y * row.y + p.z * row.z + row.w;
      batch.smallestPixel = std::min(batch.smallestPixel, pixel);
      // One quad at both resolutions. A pan can change the apparent width
      // by up to 0.5%, so never reuse a batch near the transition.
      const bool piercing = mark.brush->fractured && h.smallSpike.texture;
      if (piercing && std::abs(mark.width - 48.f * pixel) <= .5f * pixel)
        batch.smallestPixel = 0;
      auto& brush = piercing && mark.width < 48.f * pixel ? h.smallSpike : *mark.brush;
      if (brush.view != h.view) {
        brush.rect = atlas->AddTexture(brush.texture);
        brush.view = h.view;
        if (capture && brush.rect)
          batch.textures.emplace_back(&brush, *brush.rect);
      }
      if (!brush.rect) {
        capture = false;
        continue;
      }
      const auto& r = *brush.rect;
      const float fade = std::min(1.f, 3.f * (1 - distance / (farDistance * farDistance)));
      const float scale = DisplayScale(brush.kind, mark.width, pixel, brush.fractured);
      const float alpha = Opacity(age, mark.life) * fade * Ink(brush.kind, scale, brush.fractured);
      const float extra = (scale - 1.f) * .5f;
      const int opposite = brush.kind == Kind::Foot ? 2 : 1;
      const float endV = r.z0 + (r.z1 - r.z0) * mark.filled;
      for (int j = 0; j < 4; ++j) {
        CWldSplat::SplatVertex v{};
        v.mPosition = mark.corners[j];
        if (extra > 0)
          v.mPosition += (mark.corners[j] - mark.corners[j ^ opposite]) * extra;
        v.mTexCoord = {j == 1 || j == 2 ? r.x1 : r.x0, j < 2 ? r.z0 : endV};
        v.mAlpha = alpha;
        output.PushBack(v);
      }
    }
    if (capture && output.Size() != start)
      batch.vertices.assign(output.data() + start, output.data() + output.Size());
  }
  template void Append<1000>(
    CDecalManager&,
    const GeomCamera3&,
    CD3DTextureBatcher*,
    scfa::core::FastVectorN<CWldSplat::SplatVertex, 1000>&,
    SplatOutputBudget&
  );
  template void Append<10000>(
    CDecalManager&,
    const GeomCamera3&,
    CD3DTextureBatcher*,
    scfa::core::FastVectorN<CWldSplat::SplatVertex, 10000>&,
    SplatOutputBudget&
  );
} // namespace moho::groundmarks
