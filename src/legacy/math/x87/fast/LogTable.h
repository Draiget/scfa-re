// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
// Engine addition (#262): the table of the fast logarithm.
// Computed at 300 bits; every entry is the real value rounded to the nearest double, and a pair's
// second member the remainder rounded to the nearest double. A changed digit changes the bound the
// rounding decision relies on: run tools/x87-oracle/X87FastProof.cpp over every routine.
#pragma once

#include "legacy/math/x87/fast/Constants.h"

#include <cstdint>
#include <iterator>

#pragma clang fp contract(off)

namespace fa::x87::fast
{
  /**
   * @brief One subinterval of log2's table.
   *
   * `invc` is the double nearest 1/c, c the subinterval's midpoint, and `logcHi + logcLo` = -log2(`invc`)
   * of that double itself. The entry around 1 holds exactly 1 and 0, which keeps the relative error
   * bounded as x approaches 1. The padding to 32 bytes keeps an entry within one cache line.
   */
  struct alignas(
    32
  ) LogEntry
  {
    double invc;
    double logcHi;
    double logcLo;
  };

  /// The bits of the double the 128 subintervals of one octave start at (about 0.705).
  constexpr std::uint64_t kLogOff = 0x3FE6900000000000ull;

  alignas(kTableAlignment) constexpr LogEntry kLog[128] = {
    {0x1.6a13cd1537290p+0, -0x1.0014332be0032p-1, -0x1.89a1406e32848p-57}, // 0
    {0x1.6816816816817p+0, -0x1.f804ae8d0cd04p-2, 0x1.7f26898edf303p-56},  // 1
    {0x1.661ec6a5122f9p+0, -0x1.efec61b011f85p-2, -0x1.5610d7b2285dbp-56}, // 2
    {0x1.642c8590b2164p+0, -0x1.e7df5fe538ab3p-2, 0x1.a6bba73a4b72bp-56},  // 3
    {0x1.623fa77016240p+0, -0x1.dfdd89d586e2cp-2, -0x1.ec6aebd763585p-56}, // 4
    {0x1.6058160581606p+0, -0x1.d7e6c0abc357bp-2, 0x1.4a0f01ebcfde3p-57},  // 5
    {0x1.5e75bb8d015e7p+0, -0x1.cffae611ad12ap-2, 0x1.00b1f6c60bc47p-57},  // 6
    {0x1.5c9882b931057p+0, -0x1.c819dc2d45fe4p-2, 0x1.a3fc6c5fa8c00p-56},  // 7
    {0x1.5ac056b015ac0p+0, -0x1.c043859e2fdb2p-2, -0x1.4519e3dae8c73p-59}, // 8
    {0x1.58ed2308158edp+0, -0x1.b877c57b1b06fp-2, -0x1.67605cac48719p-56}, // 9
    {0x1.571ed3c506b3ap+0, -0x1.b0b67f4f46812p-2, 0x1.dbf0f15d37a39p-56},  // 10
    {0x1.5555555555555p+0, -0x1.a8ff971810a5dp-2, 0x1.64f1e45ceac62p-56},  // 11
    {0x1.5390948f40febp+0, -0x1.a152f142981b5p-2, 0x1.8152d119fb2fcp-57},  // 12
    {0x1.51d07eae2f815p+0, -0x1.99b072a96c6b2p-2, 0x1.f985970c7a96cp-59},  // 13
    {0x1.5015015015015p+0, -0x1.921800924dd3bp-2, -0x1.e6af239046163p-56}, // 14
    {0x1.4e5e0a72f0539p+0, -0x1.8a8980abfbd30p-2, -0x1.4e04c59d14c4dp-56}, // 15
    {0x1.4cab88725af6ep+0, -0x1.8304d90c11fd1p-2, -0x1.16df520312b8cp-57}, // 16
    {0x1.4afd6a052bf5bp+0, -0x1.7b89f02cf2aafp-2, -0x1.9dea463052c2cp-56}, // 17
    {0x1.49539e3b2d067p+0, -0x1.7418acebbf18fp-2, -0x1.86a6fadac06e2p-58}, // 18
    {0x1.47ae147ae147bp+0, -0x1.6cb0f6865c8ebp-2, 0x1.c84aae3be625bp-56},  // 19
    {0x1.460cbc7f5cf9ap+0, -0x1.6552b49986277p-2, 0x1.3d0e89fa03861p-58},  // 20
    {0x1.446f86562d9fbp+0, -0x1.5dfdcf1eeae0fp-2, 0x1.ac206233f7e96p-56},  // 21
    {0x1.42d6625d51f87p+0, -0x1.56b22e6b578e5p-2, 0x1.85c6cbe880ccep-58},  // 22
    {0x1.4141414141414p+0, -0x1.4f6fbb2cec598p-2, -0x1.c8fcac637214fp-58}, // 23
    {0x1.3fb013fb013fbp+0, -0x1.48365e695d797p-2, 0x1.6e6f3f6e3c95dp-56},  // 24
    {0x1.3e22cbce4a902p+0, -0x1.4106017c3eca0p-2, -0x1.355746781a69ap-56}, // 25
    {0x1.3c995a47babe7p+0, -0x1.39de8e1559f6ep-2, -0x1.071ad88ab7bb6p-56}, // 26
    {0x1.3b13b13b13b14p+0, -0x1.32bfee370ee6ap-2, 0x1.484a01a34cd41p-57},  // 27
    {0x1.3991c2c187f63p+0, -0x1.2baa0c34be1ebp-2, 0x1.3c28e180d9979p-58},  // 28
    {0x1.3813813813814p+0, -0x1.249cd2b13cd6fp-2, 0x1.6b4a82d7fe1a1p-56},  // 29
    {0x1.3698df3de0748p+0, -0x1.1d982c9d5270ap-2, -0x1.8d3919b168d76p-57}, // 30
    {0x1.3521cfb2b78c1p+0, -0x1.169c05363f157p-2, -0x1.d12bf89dfaf60p-56}, // 31
    {0x1.33ae45b57bcb2p+0, -0x1.0fa848044b352p-2, 0x1.861ab04c8a075p-56},  // 32
    {0x1.323e34a2b10bfp+0, -0x1.08bce0d95fa36p-2, 0x1.07bb7f5aae567p-60},  // 33
    {0x1.30d190130d190p+0, -0x1.01d9bbcfa61d4p-2, -0x1.4d477b551c301p-62}, // 34
    {0x1.2f684bda12f68p+0, -0x1.f5fd8a9063e32p-3, 0x1.4863f501fda67p-57},  // 35
    {0x1.2e025c04b8097p+0, -0x1.e857d3d361368p-3, 0x1.369a5d50a1255p-57},  // 36
    {0x1.2c9fb4d812ca0p+0, -0x1.dac22d3e441d6p-3, 0x1.f119e79f40af4p-59},  // 37
    {0x1.2b404ad012b40p+0, -0x1.cd3c712d31106p-3, -0x1.3ed3a50a8ce52p-57}, // 38
    {0x1.29e4129e4129ep+0, -0x1.bfc67a7fff4cap-3, 0x1.fd8e8cc786676p-57},  // 39
    {0x1.288b01288b013p+0, -0x1.b2602497d534ap-3, -0x1.8d32305665191p-58}, // 40
    {0x1.27350b8812735p+0, -0x1.a5094b54d2828p-3, 0x1.98dc4a74f5539p-58},  // 41
    {0x1.25e22708092f1p+0, -0x1.97c1cb13c7ec0p-3, 0x1.f455603734c50p-58},  // 42
    {0x1.2492492492492p+0, -0x1.8a8980abfbd30p-3, 0x1.f0f9449d09a6fp-57},  // 43
    {0x1.23456789abcdfp+0, -0x1.7d60496cfbb4cp-3, -0x1.6ec2857d8c04dp-57}, // 44
    {0x1.21fb78121fb78p+0, -0x1.7046031c79f84p-3, -0x1.5be41b06e36f6p-61}, // 45
    {0x1.20b470c67c0d9p+0, -0x1.633a8bf437ce6p-3, 0x1.132dead902125p-58},  // 46
    {0x1.1f7047dc11f70p+0, -0x1.563dc29ffacafp-3, -0x1.4ef1a1c718c01p-58}, // 47
    {0x1.1e2ef3b3fb874p+0, -0x1.494f863b8df32p-3, -0x1.8a3b278a35951p-61}, // 48
    {0x1.1cf06ada2811dp+0, -0x1.3c6fb650cde51p-3, -0x1.0be4fa2f11c07p-57}, // 49
    {0x1.1bb4a4046ed29p+0, -0x1.2f9e32d5bfdd1p-3, 0x1.c5b627c235e59p-57},  // 50
    {0x1.1a7b9611a7b96p+0, -0x1.22dadc2ab3496p-3, -0x1.a27ffc9cb04f3p-59}, // 51
    {0x1.19453808ca29cp+0, -0x1.162593186da70p-3, 0x1.a832290aa700cp-57},  // 52
    {0x1.1811811811812p+0, -0x1.097e38ce6064ep-3, -0x1.99dad32e3848cp-57}, // 53
    {0x1.16e0689427379p+0, -0x1.f9c95dc1d1167p-4, 0x1.80e402a2a3a87p-58},  // 54
    {0x1.15b1e5f75270dp+0, -0x1.e0b1ae8f2fd56p-4, -0x1.0bd0ff2086d0cp-61}, // 55
    {0x1.1485f0e0acd3bp+0, -0x1.c7b528b70f1bcp-4, -0x1.d858cf3109badp-59}, // 56
    {0x1.135c81135c811p+0, -0x1.aed391ab6674ap-4, 0x1.90f87244276f2p-59},  // 57
    {0x1.12358e75d3033p+0, -0x1.960caf9abb7c1p-4, -0x1.537eaf0c6453ep-65}, // 58
    {0x1.1111111111111p+0, -0x1.7d60496cfbb4bp-4, 0x1.43262817eda5bp-61},  // 59
    {0x1.0fef010fef011p+0, -0x1.64ce26c067157p-4, 0x1.a563b043cf4bap-59},  // 60
    {0x1.0ecf56be69c90p+0, -0x1.4c560fe68af8bp-4, 0x1.e9a084e2495d3p-61},  // 61
    {0x1.0db20a88f4696p+0, -0x1.33f7cde14cf63p-4, 0x1.1feb8a7e27ee4p-58},  // 62
    {0x1.0c9714fbcda3bp+0, -0x1.1bb32a60054a2p-4, -0x1.d70b977e426afp-58}, // 63
    {0x1.0b7e6ec259dc8p+0, -0x1.0387efbca86a7p-4, -0x1.2abf3667d8905p-64}, // 64
    {0x1.0a6810a6810a7p+0, -0x1.d6ebd1f1fec14p-5, -0x1.27597bcf45294p-63}, // 65
    {0x1.0953f39010954p+0, -0x1.a6f9c377dd31dp-5, 0x1.bc9348fcc0f79p-60},  // 66
    {0x1.0842108421084p+0, -0x1.77394c9d958d0p-5, 0x1.9db057278adc6p-59},  // 67
    {0x1.073260a47f7c6p+0, -0x1.47aa07357703cp-5, -0x1.b56338878f8cfp-62}, // 68
    {0x1.0624dd2f1a9fcp+0, -0x1.184b8e4c56afcp-5, -0x1.f4850f40e51c9p-59}, // 69
    {0x1.05197f7d73404p+0, -0x1.d23afc49139f1p-6, -0x1.949d7b78ec8c6p-60}, // 70
    {0x1.0410410410410p+0, -0x1.743ee861f353fp-6, -0x1.0868f1ace3ee3p-61}, // 71
    {0x1.03091b51f5e1ap+0, -0x1.16a21e20a0a29p-6, 0x1.625cf39794701p-62},  // 72
    {0x1.0204081020408p+0, -0x1.72c7ba20f731cp-7, 0x1.7a34d25ca8edbp-62},  // 73
    {0x1.0101010101010p+0, -0x1.720d9c06a8348p-8, 0x1.b96130c82c613p-62},  // 74
    {0x1.0000000000000p+0, 0x0.0p+0, 0x0.0p+0},                            // 75
    {0x1.fc07f01fc07f0p-1, 0x1.6fe50b6ef085dp-7, 0x1.463d48b85f0c2p-64},   // 76
    {0x1.f81f81f81f820p-1, 0x1.6e79685c2d212p-6, 0x1.d49b0ada3a0c8p-60},   // 77
    {0x1.f44659e4a4271p-1, 0x1.11cd1d513341bp-5, 0x1.5f8bd2c8d414ep-62},   // 78
    {0x1.f07c1f07c1f08p-1, 0x1.6bad3758efd81p-5, 0x1.af90b696d7e10p-59},   // 79
    {0x1.ecc07b301ecc0p-1, 0x1.c4dfab90aab6ap-5, 0x1.fe72abfe9eeabp-59},   // 80
    {0x1.e9131abf0b767p-1, 0x1.0eb389fa29f9dp-4, -0x1.4171a24e24942p-58},  // 81
    {0x1.e573ac901e574p-1, 0x1.3aa2fdd27f1bfp-4, -0x1.fa374515f3944p-60},  // 82
    {0x1.e1e1e1e1e1e1ep-1, 0x1.663f6fac91318p-4, -0x1.1df362ae68bc6p-60},  // 83
    {0x1.de5d6e3f8868ap-1, 0x1.918a16e46335ep-4, 0x1.b9acb4dc3255fp-60},   // 84
    {0x1.dae6076b981dbp-1, 0x1.bc84240adabb9p-4, 0x1.0446f0f41f7cbp-59},   // 85
    {0x1.d77b654b82c34p-1, 0x1.e72ec117fa5adp-4, -0x1.30fc17715a264p-58},  // 86
    {0x1.d41d41d41d41dp-1, 0x1.08c588cda79e5p-3, 0x1.ad360c66fed99p-58},   // 87
    {0x1.d0cb58f6ec074p-1, 0x1.1dcd197552b7dp-3, -0x1.78c7111c9a72ep-57},  // 88
    {0x1.cd85689039b0bp-1, 0x1.32ae9e278ae19p-3, -0x1.9855ac57fff35p-60},  // 89
    {0x1.ca4b3055ee191p-1, 0x1.476a9f983f74dp-3, 0x1.e61c679fd0076p-58},   // 90
    {0x1.c71c71c71c71cp-1, 0x1.5c01a39fbd68bp-3, -0x1.f6dc21221666bp-57},  // 91
    {0x1.c3f8f01c3f8f0p-1, 0x1.70742d4ef0280p-3, -0x1.d95a7dbcc6993p-59},  // 92
    {0x1.c0e070381c0e0p-1, 0x1.84c2bd02f03b6p-3, -0x1.f84eecba83c8ep-59},  // 93
    {0x1.bdd2b899406f7p-1, 0x1.98edd077e70e1p-3, -0x1.97764e85ed0f6p-60},  // 94
    {0x1.bacf914c1bad0p-1, 0x1.acf5e2db4ec91p-3, 0x1.a70644c9f70f2p-60},   // 95
    {0x1.b7d6c3dda338bp-1, 0x1.c0db6cdd94defp-3, 0x1.85b1a824e6d56p-57},   // 96
    {0x1.b4e81b4e81b4fp-1, 0x1.d49ee4c32596cp-3, 0x1.cb858f16e12d5p-57},   // 97
    {0x1.b2036406c80d9p-1, 0x1.e840be74e6a4dp-3, -0x1.655b43c26275fp-58},  // 98
    {0x1.af286bca1af28p-1, 0x1.fbc16b902680dp-3, 0x1.94718f85f92e0p-61},   // 99
    {0x1.ac5701ac5701bp-1, 0x1.0790adbb03009p-2, -0x1.6bdc592e7d975p-56},  // 100
    {0x1.a98ef606a63bep-1, 0x1.11307dad30b74p-2, 0x1.47523d83ea177p-58},   // 101
    {0x1.a6d01a6d01a6dp-1, 0x1.1ac05b291f070p-2, 0x1.61471580a9b58p-56},   // 102
    {0x1.a41a41a41a41ap-1, 0x1.24407ab0e073ap-2, 0x1.a46a0cfd5da7cp-56},   // 103
    {0x1.a16d3f97a4b02p-1, 0x1.2db10fc4d9aaep-2, 0x1.02f77814ac1edp-57},   // 104
    {0x1.9ec8e951033d9p-1, 0x1.37124cea4cdedp-2, 0x1.05c3d2cf67559p-56},   // 105
    {0x1.9c2d14ee4a102p-1, 0x1.406463b1b0448p-2, 0x1.fd241480569abp-59},   // 106
    {0x1.999999999999ap-1, 0x1.49a784bcd1b8ap-2, -0x1.cc2d296ee388cp-56},  // 107
    {0x1.970e4f80cb872p-1, 0x1.52dbdfc4c96b5p-2, 0x1.ff7288d78220ap-57},   // 108
    {0x1.948b0fcd6e9e0p-1, 0x1.5c01a39fbd689p-2, 0x1.0f48164c23670p-58},   // 109
    {0x1.920fb49d0e229p-1, 0x1.6518fe4677ba6p-2, 0x1.254b5c0b8ba99p-56},   // 110
    {0x1.8f9c18f9c18fap-1, 0x1.6e221cd9d0cddp-2, 0x1.c2e2205e47646p-56},   // 111
    {0x1.8d3018d3018d3p-1, 0x1.771d2ba7efb3cp-2, -0x1.5cac151a2fa98p-58},  // 112
    {0x1.8acb90f6bf3aap-1, 0x1.800a563161c53p-2, -0x1.3c83c71cbe6b3p-57},  // 113
    {0x1.886e5f0abb04ap-1, 0x1.88e9c72e0b224p-2, 0x1.0c2033a4f6641p-58},   // 114
    {0x1.8618618618618p-1, 0x1.91bba891f170ap-2, 0x1.30395ac11db40p-57},   // 115
    {0x1.83c977ab2beddp-1, 0x1.9a802391e2330p-2, -0x1.7ba78836b5b85p-57},  // 116
    {0x1.8181818181818p-1, 0x1.a33760a7f6051p-2, -0x1.8ba864ee95507p-60},  // 117
    {0x1.7f405fd017f40p-1, 0x1.abe18797f1f4ap-2, 0x1.4be3a2a043d68p-56},   // 118
    {0x1.7d05f417d05f4p-1, 0x1.b47ebf73882a1p-2, 0x1.a63236ae58807p-64},   // 119
    {0x1.7ad2208e0ecc3p-1, 0x1.bd0f2e9e79032p-2, -0x1.799337667c7d9p-59},  // 120
    {0x1.78a4c8178a4c8p-1, 0x1.c592fad295b57p-2, -0x1.295fe9031806bp-57},  // 121
    {0x1.767dce434a9b1p-1, 0x1.ce0a4923a587dp-2, -0x1.86ed1fbe6bf74p-57},  // 122
    {0x1.745d1745d1746p-1, 0x1.d6753e032ea0ep-2, 0x1.16520bc0d0f59p-56},   // 123
    {0x1.724287f46debcp-1, 0x1.ded3fd442364cp-2, 0x1.9741831905d00p-56},   // 124
    {0x1.702e05c0b8170p-1, 0x1.e726aa1e754d3p-2, -0x1.d821361d7bb7ep-57},  // 125
    {0x1.6e1f76b4337c7p-1, 0x1.ef6d67328e220p-2, -0x1.619b4afe65de7p-56},  // 126
    {0x1.6c16c16c16c17p-1, 0x1.f7a8568cb06cep-2, -0x1.7e86fec6d27fap-57},  // 127
  };

  static_assert(
    sizeof(LogEntry) == 32 && alignof(LogEntry) == 32,
    "An entry of kLog must lie within one cache line (docs/X87_MATH.md, Compiler settings)"
  );
  static_assert(std::size(kLog) == 128, "The kernel indexes this table without a check (LogKernel.h)");
} // namespace fa::x87::fast
