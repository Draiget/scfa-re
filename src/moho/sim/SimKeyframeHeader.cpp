// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.

// The header of a keyframe as bytes. It needs nothing of the running sim, so tests/sim/KeyframeFileTests.cpp compiles
// it without the engine.

#include "moho/sim/SimKeyframe.h"

#include "scfa/core/containers/WriteArchive.h"

namespace moho
{
  namespace
  {
    constexpr std::uint32_t kHeaderMagic = 0x4B465246u; // "FRFK"
    constexpr std::uint32_t kHeaderVersion = 6u;

    // A keyframe's header is read from a file; a length past this is not one.
    constexpr std::uint32_t kMaxListLength = 64u * 1024u * 1024u;

    template <typename T>
    [[nodiscard]] bool WriteValue(
      scfa::WriteArchiveSink& out,
      const T& value
    )
    {
      return out.Write(&value, sizeof(T));
    }

    template <typename T>
    [[nodiscard]] bool ReadValue(
      std::FILE* const file,
      T& value
    )
    {
      return std::fread(&value, sizeof(T), 1u, file) == 1u;
    }

    template <typename T>
    [[nodiscard]] bool WriteList(
      scfa::WriteArchiveSink& out,
      const std::vector<T>& list
    )
    {
      const auto count = static_cast<std::uint32_t>(list.size());
      return WriteValue(out, count) && (list.empty() || out.Write(list.data(), list.size() * sizeof(T)));
    }

    template <typename T>
    [[nodiscard]] bool ReadList(
      std::FILE* const file,
      std::vector<T>& list
    )
    {
      std::uint32_t count = 0;
      if (!ReadValue(file, count) || count > kMaxListLength) {
        return false;
      }
      list.resize(count);
      return list.empty() || std::fread(list.data(), sizeof(T), list.size(), file) == list.size();
    }

    class CFileSink final : public scfa::WriteArchiveSink
    {
    public:
      explicit CFileSink(
        std::FILE* const file
      )
        : mFile(file)
      {}

      [[nodiscard]] bool Write(
        const void* const bytes,
        const std::size_t byteCount
      ) override
      {
        return std::fwrite(bytes, 1u, byteCount, mFile) == byteCount;
      }

    private:
      std::FILE* mFile;
    };
  } // namespace

  bool SIM_WriteKeyframeHeader(
    scfa::WriteArchiveSink& out,
    const SSimKeyframeHeader& header
  )
  {
    const std::uint8_t flags[3] = {
      static_cast<std::uint8_t>(header.singleStep),
      static_cast<std::uint8_t>(header.gameEnded),
      static_cast<std::uint8_t>(header.gameOver),
    };
    return WriteValue(out, kHeaderMagic) && WriteValue(out, kHeaderVersion) && WriteValue(out, header.beat) &&
      WriteValue(out, header.tick) && WriteValue(out, header.pausedBy) && WriteValue(out, header.commandSource) &&
      WriteValue(out, flags) && WriteValue(out, header.context) && WriteValue(out, header.hashes) &&
      WriteList(out, header.timeouts) && WriteList(out, header.flattens) && WriteValue(out, header.luaBlocks) &&
      WriteValue(out, header.luaThreshold) && WriteList(out, header.laneBlocks) && WriteList(out, header.laneBytes) &&
      WriteList(out, header.heldBlocks) && WriteList(out, header.heldSizes) && WriteList(out, header.heldBytes);
  }

  bool SIM_WriteKeyframeHeader(
    std::FILE* const file,
    const SSimKeyframeHeader& header
  )
  {
    CFileSink out(file);
    return SIM_WriteKeyframeHeader(out, header);
  }

  bool SIM_ReadKeyframeHeader(
    std::FILE* const file,
    SSimKeyframeHeader& header
  )
  {
    std::uint32_t magic = 0;
    std::uint32_t version = 0;
    std::uint8_t flags[3]{};
    if (
      !ReadValue(file, magic) || magic != kHeaderMagic || !ReadValue(file, version) || version != kHeaderVersion ||
      !ReadValue(file, header.beat) || !ReadValue(file, header.tick) || !ReadValue(file, header.pausedBy) ||
      !ReadValue(file, header.commandSource) || !ReadValue(file, flags) || !ReadValue(file, header.context) ||
      !ReadValue(file, header.hashes) || !ReadList(file, header.timeouts) || !ReadList(file, header.flattens) ||
      !ReadValue(file, header.luaBlocks) || !ReadValue(file, header.luaThreshold) ||
      !ReadList(file, header.laneBlocks) || !ReadList(file, header.laneBytes) || !ReadList(file, header.heldBlocks) ||
      !ReadList(file, header.heldSizes) || !ReadList(file, header.heldBytes)
    ) {
      return false;
    }
    header.singleStep = flags[0] != 0u;
    header.gameEnded = flags[1] != 0u;
    header.gameOver = flags[2] != 0u;
    return header.beat > 0u;
  }
} // namespace moho
