// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. Source-available; see LICENSE.
#pragma once

#include <cstdarg>
#include <array>
#include <functional>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>

#include "legacy/thread/Mutex.h"
#include <memory>
#include "scfa/core/utils/Logging.h"
#include "legacy/containers/String.h"
#include "legacy/containers/Vector.h"
#include "moho/effects/rendering/SEfxCurve.h"
#include "moho/math/Vector3f.h"
#include "moho/misc/WeakObject.h"
#include "moho/misc/WeakPtr.h"

#include "platform/shell/Shell.h"
#include "platform/sdl/ToolWindow.h"
#include "platform/shell/Shell.h"

/**
 * The game's main frame (RTTI `.?AVWSupComFrame@@`: WSupComFrame > wxFrame, 162
 * slots - the same count as wxFrame's, so it adds no virtuals of its own).
 * Three flag bytes follow the 0x178-byte wxFrame.
 *
 * The deleting destructor is the compiler's.
 */
class WSupComFrame : public ShellFrame
{
public:
  /**
   * Creates the native frame (`wxFrame(nullptr, -1, title, pos, size, style, wxFrameNameStr)`), clears the three flag
   * bytes, applies the wnd_MinDrag* size hints and puts the IDI_WIN_FAICON icon on it.
   */
  WSupComFrame(const char* title, const ShellPoint& position, const ShellSize& size, long style);

  /**
   * Returns the WM_ACTIVATEAPP-derived active flag MSWWindowProc records.
   */
  [[nodiscard]] bool IsApplicationActive() const
  {
    return mIsApplicationActive != 0;
  }

  /**
   * If the frame is iconized, exits the wx main loop; otherwise requests the
   * Moho escape dialog.
   */
  void OnCloseWindow(ShellCloseEvent& event);

  /**
   * Persists current top-level frame position lanes into user preferences
   * while the main frame is windowed and not device-locked.
   */
  void OnMove(ShellMoveEvent& event);

  void OnSize(ShellSizeEvent& event);

#if SCFA_PLATFORM_POSIX
  /**
   * Added in our engine implementation: OnSize on POSIX only marks the size as pending; the main loop calls this
   * between frames, and the device follows once the size has stopped changing for 150 ms.
   */
  static void ApplyPendingResize();
#endif

  /**
   * OnSize's work: follows the client size with the viewport and the device when it differs from the device's head, and
   * saves the size and maximized state. False when the device didn't take the size (only POSIX acts on it).
   */
  bool FollowClientSize();

  /**
   * WM_ACTIVATEAPP in WSupComFrame::MSWWindowProc: records the active flag and
   * clips the cursor to the window (lock_fullscreen_cursor_to_window) or frees it.
   */
  void OnActivate(ShellActivateEvent& event);

  /**
   * WM_SYSCOMMAND in WSupComFrame::MSWWindowProc: the system-menu items CScApp's AppendLuaDebuggerSystemMenu adds, 1
   * the log window and 2 the Lua debugger.
   */
  void OnSystemCommand(int command) override;

  std::uint8_t mUnknown178;
  std::uint8_t mPendingMaximizeSync;
  std::uint8_t mPersistedMaximizeSync;
  std::uint8_t mIsApplicationActive;

  DECLARE_EVENT_TABLE()
};

namespace moho
{
  class CWinLogTarget;
  class WWinLogWindow;
  class WWinLogTextBuilder;
  struct CWinLogLine;

  /**
   * Wide text-builder helper used by `WWinLogWindow` replay/message formatting.
   */
  class WWinLogTextBuilder
  {
  public:
    /**
     * Constructs one wide stream/buffer builder used by log-window formatting.
     */
    WWinLogTextBuilder();

    /**
     * Finalizes current stream state and returns the accumulated wide text.
     */
    [[nodiscard]] const std::wstring& Finalize() const noexcept;

    /**
     * Emits one wide code-point and clears transient field width.
     */
    void WriteCodePoint(wchar_t codePoint);

    /**
     * Emits one wide string and clears transient field width.
     */
    void WriteWideText(const std::wstring& text);

    /**
     * Emits one UTF-8/narrow text fragment as widened output.
     */
    void WriteUtf8Text(const fa::string& text);

    /**
     * Emits one decoded wide code-point and clears transient field width.
     */
    void WriteDecodedCodePoint(wchar_t codePoint);

    /**
     * Emits `count` space code-points.
     */
    void WriteSpaces(std::size_t count);

    void Clear() noexcept;

  private:
    std::wstring mText{};
    std::size_t mFieldWidth = 0;
    wchar_t mFillCodePoint = L' ';
    bool mLeftAlign = false;
  };

  /**
   * Runtime line-entry record used by `CWinLogTarget` vectors.
   */
  struct CWinLogLine
  {
    std::uint32_t isReplayEntry = 0;
    std::uint32_t sequenceIndex = 0;
    std::uint32_t categoryMask = 0;
    fa::string text;

    [[nodiscard]] bool IsReplayEntry() const noexcept;
    [[nodiscard]] const wchar_t* SeverityPrefix() const noexcept;
  };

  SCFA_LAYOUT_ASSERT(
    offsetof(CWinLogLine, isReplayEntry) == 0x0,
    "moho::CWinLogLine::isReplayEntry offset must be 0x0"
  );
  SCFA_LAYOUT_ASSERT(
    offsetof(CWinLogLine, sequenceIndex) == 0x4,
    "moho::CWinLogLine::sequenceIndex offset must be 0x4"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CWinLogLine, categoryMask) == 0x8, "moho::CWinLogLine::categoryMask offset must be 0x8");
  SCFA_LAYOUT_ASSERT(offsetof(CWinLogLine, text) == 0xC, "moho::CWinLogLine::text offset must be 0xC");
  SCFA_LAYOUT_ASSERT(sizeof(CWinLogLine) == 0x28, "moho::CWinLogLine size must be 0x28");

  /**
   * Runtime owner for the global log-window target (`sLogWindowTarget`).
   */
  class CWinLogTarget : public scfa::LogTarget
  {
  public:
    /**
     * Initializes the global log-target owner and auto-registers it with scfa logging.
     */
    CWinLogTarget();

    /**
     * Releases pending/committed vectors and tears down base log-target registration.
     */
    ~CWinLogTarget() override;

    /**
     * scfa::LogSeverity level, fa::string const &, fa::vector<fa::string> const &, int
     *
     * Queues replay/context lines plus the current line into the pending log queue.
     */
    void OnMessage(
      scfa::LogSeverity level,
      const fa::string& message,
      const fa::vector<fa::string>& context,
      int previousDepth
    ) override;

    /**
     * Merges pending lines into committed history and enforces the 10,000 line cap.
     */
    void MergePendingLines();

    /**
     * Returns committed line count.
     */
    [[nodiscard]] std::size_t CommittedLineCount() const;
    [[nodiscard]] const fa::vector<CWinLogLine>& CommittedLines() const;
    void ResetCommittedLinesFromReplayBuffer(const fa::vector<fa::string>& replayLines);

    WWinLogWindow* dialog = nullptr;
    fa::vector<CWinLogLine> mCommittedLines;
    fa::mutex lock{};
    fa::vector<CWinLogLine> mPendingLines;

  private:
    /**
     * Replaces committed-line storage with a copy of `nextCommittedLines`.
     */
    void ReplaceCommittedLines(const fa::vector<CWinLogLine>& nextCommittedLines);

    /**
     * Appends one line record into the pending queue.
     */
    void AppendPendingLine(const CWinLogLine& line);
  };

  SCFA_LAYOUT_ASSERT(offsetof(CWinLogTarget, dialog) == 0x8, "moho::CWinLogTarget::dialog offset must be 0x8");
  SCFA_LAYOUT_ASSERT(
    offsetof(CWinLogTarget, mCommittedLines) == 0xC,
    "moho::CWinLogTarget::mCommittedLines offset must be 0xC"
  );
  SCFA_LAYOUT_ASSERT(offsetof(CWinLogTarget, lock) == 0x1C, "moho::CWinLogTarget::lock offset must be 0x1C");
  SCFA_LAYOUT_ASSERT(
    offsetof(CWinLogTarget, mPendingLines) == 0x24,
    "moho::CWinLogTarget::mPendingLines offset must be 0x24"
  );
  SCFA_LAYOUT_ASSERT(sizeof(CWinLogTarget) == 0x34, "moho::CWinLogTarget size must be 0x34");

  /**
   * The log window, Info, Warn, Error and Custom check boxes and the custom filter, a Clear
   * button and the output, coloured by category. Dear ImGui in a window of its own since issue
   * #412 (platform/sdl/ToolWindow.h); its options (`Options.Log.*`) and geometry
   * (`Windows.Log.*`) are the same preferences, its history the target's 10,000 lines.
   */
  class WWinLogWindow final : public platform::tools::ToolWindow
  {
  public:
    /**
     * Creates the "Moho Log" window, reads the check boxes, the filter and the geometry from
     * the preferences and fills the output from the target's committed lines.
     */
    WWinLogWindow();

    /**
     * Detaches from the log target.
     */
    ~WWinLogWindow() override;

    /**
     * Clears `mOwnerTarget->dialog` under the target lock.
     */
    void DetachFromTarget();

    /**
     * Reads the category mask and the lower-cased filter, then refills the output from every
     * committed line and scrolls to the end.
     */
    void RebuildVisibleLinesFromControls();

    /**
     * Applies one committed line against the category and filter and appends it, after the
     * context lines it follows, to the output.
     */
    void AppendCommittedLine(const CWinLogLine& line);

    [[nodiscard]] bool ShouldDisplayCommittedLine(const CWinLogLine& line) const;
    [[nodiscard]] std::wstring BuildReplayFlushText(std::size_t startIndex) const;
    [[nodiscard]] std::wstring BuildFormattedCommittedLineText(const CWinLogLine& line) const;

    /**
     * Merges the target's pending lines and appends the ones the merge added.
     */
    void OnTargetPendingLinesChanged();

    // CWinLogTarget::OnMessage, under the target's lock: lines are waiting.
    void NotePendingLines() noexcept
    {
      mLinesPending = true;
    }

    /**
     * Clears the output and resets the target's committed lines to the buffered context.
     */
    void Clear();

  protected:
    void Tick() override;
    void Draw() override;

  private:
    struct OutputLine
    {
      std::uint32_t styleCategory;
      std::string utf8;
    };

    void AppendOutput(std::uint32_t styleCategory, const std::wstring& text);
    void SaveControls();
    void SaveGeometry();

    CWinLogTarget* mOwnerTarget = nullptr;
    std::uint32_t mEnabledCategoriesMask = 0;
    fa::string mFilterText;
    std::array<bool, 5> mCategoryChecks{};
    std::array<char, 256> mFilterEdit{};
    fa::vector<fa::string> mBufferedLines;
    std::uint32_t mFirstVisibleLine = 0;
    std::vector<OutputLine> mOutput;
    bool mScrollToEnd = true;
    bool mLinesPending = false;
    int mSavedX = -1;
    int mSavedY = -1;
    int mSavedWidth = -1;
    int mSavedHeight = -1;
  };

  /**
   * The input box (a wx dialog): a label, an edit box and OK / Cancel. Dear
   * ImGui since issue #412.
   */
  class WInputBox final : public platform::tools::ToolWindow
  {
  public:
    WInputBox(const char* dialogTitle, const char* defaultValue, const char* labelText);

    // Dialog::ShowModal: true for OK, with the text in `result`.
    [[nodiscard]] bool RunModal(fa::string* result);

  protected:
    void Draw() override;
    void OnCloseRequested() override;

  private:
    std::string mLabel;
    std::array<char, 1024> mText{};
    bool mDone = false;
    bool mAccepted = false;
    bool mFocusText = true;
  };

  /**
   * Runs one modal input box; true when the user pressed OK.
   */
  [[nodiscard]] bool
  InputBox(const char* dialogTitle, const char* defaultValue, const char* labelText, fa::string* resultString);

  /**
   * The `InputBox` console command: asks "What?" with the default "default" and
   * prints the answer or "Canceled".
   */
  void CON_InputBox(const fa::vector<fa::string>& args);

  // Added in our engine implementation (issue #412): runs the window system and the developer
  // windows until `done`.
  void WINX_RunModal(const std::function<bool()>& done);

  // The one log target: WWinLogWindow's constructor binds to it, and
  // WINX_PrecreateLogWindow publishes the window through its `dialog`.
  extern CWinLogTarget sLogWindowTarget;

  /**
   * The engine's application object. RTTI: MohoApp > wxApp > wxAppBase >
   * wxEvtHandler > wxObject.
   *
   * wx creates it: IMPLEMENT_APP_NO_MAIN(MohoApp) registers `wxCreateApp`
   * (checks wxBuildOptions, then `new MohoApp`) as the app initializer from a
   * static constructor, and `wxEntry` - which `WIN_AppExecute` calls with
   * enterLoop = false - runs it after `wxApp::Initialize`. MohoApp's
   * constructor and destructor are the compiler's; the argv release is
   * wxApp::~wxApp.
   *
   * WIN_AppExecute then pumps the loop itself, so the keep-going flag that
   * wxApp::MainLoop would own is driven through the two members below.
   */
  class MohoApp : public ShellApp
  {
  public:
    /**
     * Returns startup success for the app bootstrap lane.
     */
    bool OnInit() override;

    /**
     * Clears the loop-keepalive flag so wx main-loop pumping exits.
     */
    void ExitMainLoop() override;

    /**
     * Returns wxApp::m_keepGoing (+0x5C), the flag ExitMainLoop clears.
     */
    [[nodiscard]] bool KeepGoing() const
    {
      return m_keepGoing != 0;
    }

    /**
     * Sets wxApp::m_keepGoing, the flag KeepGoing reads.
     */
    void SetKeepGoing()
    {
      m_keepGoing = TRUE;
    }
  };

  // The main frame: WIN_OkBox parents its message box on it, and
  // CScApp::CreateAppFrame sets it to the WSupComFrame.
  extern ShellWindow* sMainWindow;
} // namespace moho

// GetApp(), from the IMPLEMENT_APP_NO_MAIN(moho::MohoApp) in WinApp.cpp.
DECLARE_APP(
  moho::MohoApp
)
