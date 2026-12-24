// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// A thread's priority on Linux, macOS and Android, read back from the system
// (https://github.com/Draiget/scfa-re/issues/930): SetThreadPriority once reported success there and did nothing, so
// the loaders ran beside the simulation as its equals.
#include "platform/PlatformDefines.h"

#if SCFA_PLATFORM_POSIX

#include <atomic>
#include <chrono>
#include <fstream>
#include <map>
#include <functional>
#include <memory>
#include <string>
#include <thread>
#include <utility>

#include <Windows.h>

#include <gtest/gtest.h>
#include <sys/wait.h>
#if SCFA_PLATFORM_MACOS // quality-of-service classes
#include <mach/mach.h>
#include <pthread.h>
#include <pthread/qos.h>
#else
#include <sched.h>
#include <sys/resource.h>
#include <unistd.h>
#endif

#include "moho/core/ThreadPlacement.h"
#include "netlink/Link.h"
#include "netlink/WebRtc.h"
#include "platform/LoaderLift.h"
#include "platform/posix/SystemPosix.h"

namespace
{
  /** The urgency the system gives the calling thread; more is sooner. */
  int Urgency()
  {
#if SCFA_PLATFORM_MACOS // quality-of-service classes
    return static_cast<int>(::qos_class_self());
#else
    return ::sched_getscheduler(0) == SCHED_BATCH ? 0 : 1; // the batch policy never takes the processor from others
#endif
  }

  /** The urgency of a fresh thread after `prepare`; what is set on this one would stay for the next test. */
  int UrgencyAfter(
    const std::function<void()>& prepare
  )
  {
    int urgency = 0;
    std::thread([&] {
      prepare();
      urgency = Urgency();
    }).join();
    return urgency;
  }

  /** The urgency of a fresh thread after SetThreadPriority(priority), read back from the system. */
  int UrgencyOfPriority(
    const int priority
  )
  {
    return UrgencyAfter([priority] {
      EXPECT_TRUE(::SetThreadPriority(::GetCurrentThread(), priority));
    });
  }

  /** The urgency of a fresh thread placed as `role`, read back from the system. */
  int UrgencyOfRole(
    const moho::EThreadRole role
  )
  {
    return UrgencyAfter([role] {
      moho::PlaceCurrentThread(role);
    });
  }
} // namespace

// The exact values: an order alone would also hold on macOS when a role told the system nothing.
TEST(
  ThreadWork,
  EachWorkHasItsUrgency
)
{
  using enum moho::EThreadRole;
#if SCFA_PLATFORM_MACOS // quality-of-service classes
  constexpr int kFrame = QOS_CLASS_USER_INTERACTIVE;
  constexpr int kSim = QOS_CLASS_USER_INTERACTIVE; // as Windows, Linux and Android hold frame and sim equal
  constexpr int kLoader = QOS_CLASS_DEFAULT; // the classes below may be kept off the fast cores and slowed at the disk
#else
  constexpr int kFrame = 1;
  constexpr int kSim = 1; // as every new thread: ALoaderTakesTheProcessorFromNoOne shows that a role sets it
  constexpr int kLoader = 0;
#endif
  static_assert(kLoader < kSim && kSim == kFrame);
  EXPECT_EQ(UrgencyOfRole(Main), kFrame);
  EXPECT_EQ(UrgencyOfRole(Issue), kFrame);
  EXPECT_EQ(UrgencyOfPriority(THREAD_PRIORITY_HIGHEST), kFrame);
  EXPECT_EQ(UrgencyOfRole(Sim), kSim);
  EXPECT_EQ(UrgencyOfPriority(THREAD_PRIORITY_BELOW_NORMAL), kLoader);
  EXPECT_EQ(UrgencyOfPriority(THREAD_PRIORITY_IDLE), kLoader);
}

// The simulation waits for its workers and the frame for its own: a lower one would hold the higher one up.
TEST(
  ThreadWork,
  AHelperIsAsUrgentAsTheThreadThatWaitsForIt
)
{
  using enum moho::EThreadRole;
  EXPECT_EQ(UrgencyOfRole(SimWorker), UrgencyOfRole(Sim));
  EXPECT_EQ(UrgencyOfRole(SimCollector), UrgencyOfRole(Sim));
  EXPECT_EQ(UrgencyOfRole(UserWorker), UrgencyOfRole(Main));
}

#if !SCFA_PLATFORM_MACOS // scheduling policies and nice values
// A lowered nice value cannot be taken back, and a frame may wait for the loader: it keeps its share and only never
// takes the processor from a running thread.
TEST(
  ThreadWork,
  ALoaderTakesTheProcessorFromNoOne
)
{
  const auto policyAfter = [](const std::function<void()>& prepare) {
    int policy = 0;
    (void)UrgencyAfter([&] {
      prepare();
      policy = ::sched_getscheduler(0);
    });
    return policy;
  };
  EXPECT_EQ(
    policyAfter([] {
    ::SetThreadPriority(::GetCurrentThread(), THREAD_PRIORITY_IDLE);
  }),
    SCHED_BATCH
  );
  using enum moho::EThreadRole;
  for (const moho::EThreadRole role : {Main, Sim, Issue, SimWorker, SimCollector, UserWorker}) {
    EXPECT_EQ(
      policyAfter([role] {
      ::SetThreadPriority(::GetCurrentThread(), THREAD_PRIORITY_IDLE);
      moho::PlaceCurrentThread(role);
    }),
      SCHED_OTHER
    );
  }
}

// A loader that wakes, as from a read, takes the processor again until the last frame that waits for it goes on.
TEST(
  ThreadWork,
  ALoaderIsOrdinaryWhileAFrameWaitsForIt
)
{
  platform::LoaderId ended;
  std::thread([&] {
    const auto own = [] {
      return std::pair(::sched_getscheduler(0), ::getpriority(PRIO_PROCESS, static_cast<id_t>(::gettid())));
    };
    ASSERT_TRUE(platform::posix::SetThreadWork(platform::posix::ThreadWork::Loader));
    EXPECT_EQ(own(), std::pair(SCHED_BATCH, 0)); // a lowered nice value could not be taken back
    ended = platform::LoaderId::Current();
    {
      auto first = std::make_unique<platform::LoaderLift>(ended);
      const platform::LoaderLift second(ended);
      EXPECT_EQ(own(), std::pair(SCHED_OTHER, 0));
      first.reset();
      EXPECT_EQ(own(), std::pair(SCHED_OTHER, 0));
    }
    EXPECT_EQ(own(), std::pair(SCHED_BATCH, 0));
  }).join();
  const platform::LoaderLift nothing(ended); // its thread id may be another thread's by now
}

// `ps` and `pidof` find a program by its first thread's name.
TEST(
  ThreadWork,
  AThreadGetsItsNameAndTheProgramKeepsIts
)
{
  const auto nameOf = [](const pid_t thread) {
    std::string name;
    std::getline(std::ifstream("/proc/self/task/" + std::to_string(thread) + "/comm"), name);
    return name;
  };
  const std::string program = nameOf(::getpid());
  platform::posix::SetThreadName("Main");
  EXPECT_EQ(nameOf(::getpid()), program);
  std::string worker;
  std::thread([&] {
    platform::posix::SetThreadName("A name of more than 15 characters");
    worker = nameOf(::gettid());
  }).join();
  EXPECT_EQ(worker, "A name of more ");
}
#endif

#if SCFA_PLATFORM_MACOS // quality-of-service overrides
namespace
{
  /** The scheduler's base priority of a fresh thread after `prepare`, alone and while a frame waits for it. */
  struct SPriorities
  {
    int alone = 0;
    int waitedFor = 0;
    int after = 0;
  };

  SPriorities PrioritiesOf(
    const std::function<void()>& prepare,
    const platform::posix::ThreadWork waiterWork = platform::posix::ThreadWork::Frame
  )
  {
    std::atomic<bool> ready = false;
    std::atomic<bool> stop = false;
    platform::LoaderId loader;
    std::thread thread([&] {
      loader = platform::LoaderId::Current();
      prepare();
      ready = true;
      ready.notify_one();
      stop.wait(false);
    });
    ready.wait(false);
    // Read before the join, which lifts the joined thread itself.
    const auto priority = [port = ::pthread_mach_thread_np(thread.native_handle())] {
      thread_extended_info_data_t info{};
      mach_msg_type_number_t count = THREAD_EXTENDED_INFO_COUNT;
      EXPECT_EQ(
        ::thread_info(port, THREAD_EXTENDED_INFO, reinterpret_cast<thread_info_t>(&info), &count), KERN_SUCCESS
      );
      return info.pth_priority;
    };
    SPriorities seen;
    seen.alone = priority();
    std::thread([&] {
      EXPECT_TRUE(platform::posix::SetThreadWork(waiterWork));
      const platform::LoaderLift lift(loader);
      seen.waitedFor = priority();
    }).join();
    seen.after = priority();
    stop = true;
    stop.notify_one();
    thread.join();
    return seen;
  }
} // namespace

// The classes read back above are only what was asked for. The kernel takes the two highest for the default one in a
// process without an application's role, as this one is when a terminal starts it.
TEST(
  ThreadWork,
  TheSchedulerPutsFrameAndSimFirstAndLiftsAWaitedForLoader
)
{
  using enum platform::posix::ThreadWork;
  ASSERT_TRUE(platform::posix::TakeApplicationRole());
  const auto prioritiesOf = [](const platform::posix::ThreadWork work) {
    return PrioritiesOf([work] {
      EXPECT_TRUE(platform::posix::SetThreadWork(work));
    });
  };
  const SPriorities frame = prioritiesOf(Frame);
  const SPriorities utility = PrioritiesOf([] {
    (void)::pthread_set_qos_class_self_np(QOS_CLASS_UTILITY, 0);
  });
  if (frame.alone == utility.alone) {
    GTEST_SKIP() << "this process was started with every class capped, as by `taskpolicy -c utility`";
  }
  const SPriorities sim = prioritiesOf(Sim);
  const SPriorities loader = prioritiesOf(Loader);
  EXPECT_EQ(frame.alone, sim.alone);
  EXPECT_GT(sim.alone, loader.alone);
  EXPECT_EQ(loader.waitedFor, frame.alone);
  // A simulation thread waiting for a loader lifts it to the simulation's own class (LoaderLift.cpp:84).
  const SPriorities loaderForSim = PrioritiesOf(
    [work = Loader] {
      EXPECT_TRUE(platform::posix::SetThreadWork(work));
    },
    Sim
  );
  EXPECT_EQ(loaderForSim.waitedFor, sim.alone);
  EXPECT_EQ(loaderForSim.after, loaderForSim.alone);
  EXPECT_EQ(loader.after, loader.alone);
}
#endif

// The process that prepares a replay's keyframes must not hold the viewer up, whatever its threads ask for.
TEST(
  ThreadWork,
  AProgramStartedBehindGivesWayAndWorksInItsFolder
)
{
#if SCFA_PLATFORM_MACOS // the priority of "utility"
  constexpr const char* kIsBehind = "[ $(ps -o pri= -p $$) -le 20 ]";
#else
  constexpr const char* kIsBehind = "[ $(nice) -ge 10 ]";
#endif
  const auto exitOf = [](const std::string& condition) {
    const auto child = platform::posix::StartBehind("/bin/sh", {"named", "-c", condition}, "/");
    EXPECT_TRUE(child) << child.error_or("");
    int status = -1;
    EXPECT_EQ(::waitpid(child.value_or(0), &status, 0), child.value_or(0));
    return WEXITSTATUS(status);
  };
  EXPECT_EQ(exitOf(kIsBehind), 0);
  EXPECT_EQ(exitOf("[ \"$PWD\" = / ]"), 0);
  EXPECT_EQ(exitOf("[ \"$0\" = named ]"), 0);
  EXPECT_EQ(exitOf("exit 3"), 3);
#if SCFA_PLATFORM_MACOS // posix_spawn says so itself; after a fork only the exit code 127 does
  EXPECT_FALSE(platform::posix::StartBehind("/no such program", {"named"}, "").has_value());
#endif
}

// The threads the packet paths run on ask for the frame's class through the one placer (PlaceNetworkThread):
// the ticker and the launcher link call it at their entry, and netlink hands it to the links (LinkCallbacks::
// placeThisThread, WebRtcChannel's placer), which call it once on each libjuice/libdatachannel thread at its first
// callback there. A fresh thread set to Loader first, so the placement has something to undo: on Linux that is
// SCHED_BATCH, on macOS the default class libjuice's threads are created with.
namespace
{
  /** The frame's urgency, read back from the system the same way EachWorkHasItsUrgency reads it. */
  int FrameUrgency()
  {
#if SCFA_PLATFORM_MACOS
    return QOS_CLASS_USER_INTERACTIVE;
#else
    return 1;
#endif
  }

  struct SPlacedThreads
  {
    std::mutex mutex;
    std::map<std::thread::id, int> placed; // thread -> urgency read back right after placing it
    std::thread::id dataThread;
    int dataUrgency = -1; // urgency read back inside onData, on the thread that delivered there
  };

  /** The placer a test hands to a link: places this thread, then records what the system gave it. */
  std::function<void()> RecordingPlacer(
    const std::shared_ptr<SPlacedThreads>& seen
  )
  {
    return [seen] {
      moho::PlaceNetworkThread();
      std::lock_guard lock(seen->mutex);
      seen->placed[std::this_thread::get_id()] = Urgency();
    };
  }

  /** Polls `ready` 20 ms at a time; the bound only ends a broken test, generous beside the links' own timeouts. */
  bool WaitFor(
    const std::function<bool()>& ready,
    const int tries = 1000
  )
  {
    for (int i = 0; i < tries && !ready(); ++i) {
      std::this_thread::sleep_for(std::chrono::milliseconds(20));
    }
    return ready();
  }
} // namespace

TEST(
  ThreadWork,
  ANetworkThreadStartsAsALoaderAndIsPlaced
)
{
  // The ticker (NetlinkPeers::TickLoop) and the launcher link's socket thread call PlaceNetworkThread at entry.
  EXPECT_EQ(FrameUrgency(), UrgencyOfRole(moho::EThreadRole::Main));
  EXPECT_EQ(
    UrgencyAfter([] {
      ASSERT_TRUE(platform::posix::SetThreadWork(platform::posix::ThreadWork::Loader));
      moho::PlaceNetworkThread();
    }),
    FrameUrgency()
  );
  // The network asks for the simulation's class, as the frame's: equal to both, above a loader's.
  EXPECT_EQ(
    UrgencyAfter([] {
      moho::PlaceNetworkThread();
    }),
    UrgencyOfRole(moho::EThreadRole::Sim)
  );
  EXPECT_GT(
    UrgencyOfRole(moho::EThreadRole::Sim),
    UrgencyOfPriority(THREAD_PRIORITY_BELOW_NORMAL)
  );
  // Placed once per thread: the placer is not asked again on a thread that already asked.
  const auto seen = std::make_shared<SPlacedThreads>();
  const scfa::netlink::ThreadPlacer placer = RecordingPlacer(seen);
  std::thread([placer] {
    scfa::netlink::PlaceThisThreadOnce(placer);
    scfa::netlink::PlaceThisThreadOnce(placer);
  }).join();
  EXPECT_EQ(seen->placed.size(), 1u);
}

TEST(
  ThreadWork,
  TheJuiceThreadAndTheDelayedSenderArePlaced
)
{
  using namespace scfa::netlink;
  const auto seen = std::make_shared<SPlacedThreads>();
  const auto onData = [seen](const std::uint8_t*, std::size_t) {
    std::lock_guard lock(seen->mutex);
    seen->dataThread = std::this_thread::get_id();
    seen->dataUrgency = Urgency();
  };
  struct Side
  {
    std::unique_ptr<Link> link;
  };
  Side a;
  Side b;
  const auto callbacksFor = [&seen, &onData](Side& self, Side& other) {
    LinkCallbacks cb;
    cb.onSignal = [&other](const CandidatesMessage& m) {
      // Through JSON, as the lobby server relays it.
      other.link->OnSignal(*CandidatesMessageFromJson(ToJson(m)));
    };
    cb.placeThisThread = RecordingPlacer(seen);
    cb.onData = onData;
    (void)self;
    return cb;
  };
  LinkOptions oa;
  oa.localId = 1;
  oa.remoteId = 2;
  oa.offerer = true;
  oa.duplicateGapMs = 1; // the sender's copies go through DelayedSender
  LinkOptions ob = oa;
  ob.localId = 2;
  ob.remoteId = 1;
  ob.offerer = false;
  ob.duplicateGapMs = -1;
  a.link = std::make_unique<Link>(oa, callbacksFor(a, b));
  b.link = std::make_unique<Link>(ob, callbacksFor(b, a));
  // The threads libjuice starts inherit their creator's class, so start the links from a loader.
  ASSERT_TRUE(platform::posix::SetThreadWork(platform::posix::ThreadWork::Loader));
  std::atomic<bool> stop{false};
  std::thread ticker([&] {
    (void)platform::posix::SetThreadWork(platform::posix::ThreadWork::Loader);
    while (!stop) {
      a.link->Tick();
      b.link->Tick();
      std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
  });
  a.link->Start();
  b.link->Start();
  (void)platform::posix::SetThreadWork(platform::posix::ThreadWork::Frame);
  ASSERT_TRUE(WaitFor([&] {
    return a.link->IsConnected() && b.link->IsConnected();
  })) << "the two links did not connect";
  const std::uint8_t buf[32] = {};
  ASSERT_TRUE(a.link->Send(buf, sizeof(buf)));
  ASSERT_TRUE(WaitFor([&] {
    std::lock_guard lock(seen->mutex);
    return seen->dataUrgency >= 0;
  }));
  {
    std::lock_guard lock(seen->mutex);
    EXPECT_EQ(seen->dataUrgency, FrameUrgency());
    EXPECT_EQ(seen->placed[seen->dataThread], FrameUrgency());
  }
  // DelayedSender: its own thread, placed when its loop starts. Nothing else is placed from here on.
  {
    std::lock_guard lock(seen->mutex);
    seen->placed.clear();
  }
  ASSERT_TRUE(a.link->Send(buf, sizeof(buf)));
  ASSERT_TRUE(WaitFor([&] {
    std::lock_guard lock(seen->mutex);
    return !seen->placed.empty();
  })) << "the delayed sender was never placed";
  {
    std::lock_guard lock(seen->mutex);
    for (const auto& [thread, urgency] : seen->placed) {
      EXPECT_EQ(urgency, FrameUrgency());
      EXPECT_NE(thread, seen->dataThread);
    }
  }
  stop = true;
  ticker.join();
  a.link->Close();
  b.link->Close();
}

TEST(
  ThreadWork,
  TheDataChannelThreadIsPlacedAtItsFirstCallback
)
{
  using namespace scfa::netlink;
  const auto seen = std::make_shared<SPlacedThreads>();
  const auto onData = [seen](const std::uint8_t*, std::size_t) {
    std::lock_guard lock(seen->mutex);
    seen->dataThread = std::this_thread::get_id();
    seen->dataUrgency = Urgency();
  };
  WebRtcOptions oa;
  oa.localId = 1;
  oa.remoteId = 2;
  oa.offerer = true;
  WebRtcOptions ob = oa;
  ob.localId = 2;
  ob.remoteId = 1;
  ob.offerer = false;
  // libdatachannel's poll thread is process-wide and starts with the first channel, inheriting its creator.
  ASSERT_TRUE(platform::posix::SetThreadWork(platform::posix::ThreadWork::Loader));
  WebRtcChannel a(oa, onData, nullptr, RecordingPlacer(seen));
  WebRtcChannel b(ob, onData, nullptr, RecordingPlacer(seen));
  a.Start();
  b.Start();
  (void)platform::posix::SetThreadWork(platform::posix::ThreadWork::Frame);
  ASSERT_TRUE(WaitFor([&] {
    for (const std::string& s : a.TakeSignals()) {
      b.OnSignal(s);
    }
    for (const std::string& s : b.TakeSignals()) {
      a.OnSignal(s);
    }
    return a.IsOpen() && b.IsOpen();
  })) << "the data channels did not open";
  const std::uint8_t buf[8] = {};
  ASSERT_TRUE(a.Send(buf, sizeof(buf)));
  ASSERT_TRUE(WaitFor([&] {
    std::lock_guard lock(seen->mutex);
    return seen->dataUrgency >= 0;
  }));
  {
    std::lock_guard lock(seen->mutex);
    EXPECT_EQ(seen->dataUrgency, FrameUrgency());
    EXPECT_EQ(seen->placed[seen->dataThread], FrameUrgency());
  }
  a.Close();
  b.Close();
}

#endif
