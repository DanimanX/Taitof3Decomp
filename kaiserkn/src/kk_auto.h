/* Kaiser Knuckle (kaiserkn) register-level routines. Same convention as
 * gunlock's gl_auto.h: each Kk_<ADDR> takes the 68k register file with A7 at
 * the return address and leaves it as the ROM does after its rts; a return
 * < 0 means the call reached a path not decompiled yet. Accepted only
 * bit-exact against a MAME capture, comparing D0-D7, A0-A6, SP, all memory
 * and the stack below the entry SP (kaiserkn/tests/fn_auto.inc,
 * make test-kaiserkn). A5 = 0x410000 in this game. */
#ifndef KK_AUTO_H
#define KK_AUTO_H
#include "../../src/common/f3mem.h"
#include "../../src/common/f3regs.h"
#include "../../src/auto/fn_call_frames.h"   /* push_long, push_word, set_word */
/* BEGIN generated */
int Kk_000B98(const f3mem_t *m, f3regs_t *r); /* ROM 0x000B98 */
int Kk_000BEA(const f3mem_t *m, f3regs_t *r); /* ROM 0x000BEA */
int Kk_000C56(const f3mem_t *m, f3regs_t *r); /* ROM 0x000C56 */
int Kk_000CDC(const f3mem_t *m, f3regs_t *r); /* ROM 0x000CDC */
int Kk_001472(const f3mem_t *m, f3regs_t *r); /* ROM 0x001472 */
int Kk_00163A(const f3mem_t *m, f3regs_t *r); /* ROM 0x00163A */
int Kk_001672(const f3mem_t *m, f3regs_t *r); /* ROM 0x001672 */
int Kk_0027B4(const f3mem_t *m, f3regs_t *r); /* ROM 0x0027B4 */
int Kk_0027FA(const f3mem_t *m, f3regs_t *r); /* ROM 0x0027FA */
int Kk_002812(const f3mem_t *m, f3regs_t *r); /* ROM 0x002812 */
int Kk_0028AA(const f3mem_t *m, f3regs_t *r); /* ROM 0x0028AA */
int Kk_002938(const f3mem_t *m, f3regs_t *r); /* ROM 0x002938 */
int Kk_002964(const f3mem_t *m, f3regs_t *r); /* ROM 0x002964 */
int Kk_0029FA(const f3mem_t *m, f3regs_t *r); /* ROM 0x0029FA */
int Kk_00054E(const f3mem_t *m, f3regs_t *r); /* ROM 0x00054E */
int Kk_0005E4(const f3mem_t *m, f3regs_t *r); /* ROM 0x0005E4 */
int Kk_0007E0(const f3mem_t *m, f3regs_t *r); /* ROM 0x0007E0 */
int Kk_000B56(const f3mem_t *m, f3regs_t *r); /* ROM 0x000B56 */
int Kk_002A1C(const f3mem_t *m, f3regs_t *r); /* ROM 0x002A1C */
int Kk_002A7A(const f3mem_t *m, f3regs_t *r); /* ROM 0x002A7A */
int Kk_002A9A(const f3mem_t *m, f3regs_t *r); /* ROM 0x002A9A */
int Kk_002C34(const f3mem_t *m, f3regs_t *r); /* ROM 0x002C34 */
int Kk_002E3A(const f3mem_t *m, f3regs_t *r); /* ROM 0x002E3A */
int Kk_002E84(const f3mem_t *m, f3regs_t *r); /* ROM 0x002E84 */
int Kk_003E34(const f3mem_t *m, f3regs_t *r); /* ROM 0x003E34 */
int Kk_003E3C(const f3mem_t *m, f3regs_t *r); /* ROM 0x003E3C */
int Kk_00171A(const f3mem_t *m, f3regs_t *r); /* ROM 0x00171A */
int Kk_0017BC(const f3mem_t *m, f3regs_t *r); /* ROM 0x0017BC */
int Kk_001A22(const f3mem_t *m, f3regs_t *r); /* ROM 0x001A22 */
int Kk_001A3C(const f3mem_t *m, f3regs_t *r); /* ROM 0x001A3C */
int Kk_001A5A(const f3mem_t *m, f3regs_t *r); /* ROM 0x001A5A */
int Kk_001BBA(const f3mem_t *m, f3regs_t *r); /* ROM 0x001BBA */
int Kk_0026FA(const f3mem_t *m, f3regs_t *r); /* ROM 0x0026FA */
int Kk_00BF2E(const f3mem_t *m, f3regs_t *r); /* ROM 0x00BF2E */
int Kk_00C7B0(const f3mem_t *m, f3regs_t *r); /* ROM 0x00C7B0 */
int Kk_0075CC(const f3mem_t *m, f3regs_t *r); /* ROM 0x0075CC */
int Kk_0075F8(const f3mem_t *m, f3regs_t *r); /* ROM 0x0075F8 */
int Kk_00765C(const f3mem_t *m, f3regs_t *r); /* ROM 0x00765C */
int Kk_0076F6(const f3mem_t *m, f3regs_t *r); /* ROM 0x0076F6 */
int Kk_007722(const f3mem_t *m, f3regs_t *r); /* ROM 0x007722 */
int Kk_00774E(const f3mem_t *m, f3regs_t *r); /* ROM 0x00774E */
int Kk_00786A(const f3mem_t *m, f3regs_t *r); /* ROM 0x00786A */
int Kk_007A12(const f3mem_t *m, f3regs_t *r); /* ROM 0x007A12 */
int Kk_003F5A(const f3mem_t *m, f3regs_t *r); /* ROM 0x003F5A */
int Kk_003FBE(const f3mem_t *m, f3regs_t *r); /* ROM 0x003FBE */
int Kk_00407A(const f3mem_t *m, f3regs_t *r); /* ROM 0x00407A */
int Kk_004098(const f3mem_t *m, f3regs_t *r); /* ROM 0x004098 */
int Kk_0066DE(const f3mem_t *m, f3regs_t *r); /* ROM 0x0066DE */
int Kk_006A32(const f3mem_t *m, f3regs_t *r); /* ROM 0x006A32 */
int Kk_006BBC(const f3mem_t *m, f3regs_t *r); /* ROM 0x006BBC */
int Kk_006CA2(const f3mem_t *m, f3regs_t *r); /* ROM 0x006CA2 */
int Kk_00E6A0(const f3mem_t *m, f3regs_t *r); /* ROM 0x00E6A0 */
int Kk_007B8A(const f3mem_t *m, f3regs_t *r); /* ROM 0x007B8A */
int Kk_007C16(const f3mem_t *m, f3regs_t *r); /* ROM 0x007C16 */
int Kk_007C2E(const f3mem_t *m, f3regs_t *r); /* ROM 0x007C2E */
int Kk_00A878(const f3mem_t *m, f3regs_t *r); /* ROM 0x00A878 */
int Kk_00B496(const f3mem_t *m, f3regs_t *r); /* ROM 0x00B496 */
int Kk_00B568(const f3mem_t *m, f3regs_t *r); /* ROM 0x00B568 */
int Kk_00BED0(const f3mem_t *m, f3regs_t *r); /* ROM 0x00BED0 */
int Kk_0025DA(const f3mem_t *m, f3regs_t *r); /* ROM 0x0025DA */
int Kk_002BC8(const f3mem_t *m, f3regs_t *r); /* ROM 0x002BC8 */
int Kk_00942A(const f3mem_t *m, f3regs_t *r); /* ROM 0x00942A */
int Kk_00C0FE(const f3mem_t *m, f3regs_t *r); /* ROM 0x00C0FE */
int Kk_00C2F4(const f3mem_t *m, f3regs_t *r); /* ROM 0x00C2F4 */
int Kk_00E78E(const f3mem_t *m, f3regs_t *r); /* ROM 0x00E78E */
int Kk_02046A(const f3mem_t *m, f3regs_t *r); /* ROM 0x02046A */
int Kk_02557E(const f3mem_t *m, f3regs_t *r); /* ROM 0x02557E */
int Kk_025596(const f3mem_t *m, f3regs_t *r); /* ROM 0x025596 */
int Kk_02A1E0(const f3mem_t *m, f3regs_t *r); /* ROM 0x02A1E0 */
int Kk_02AC20(const f3mem_t *m, f3regs_t *r); /* ROM 0x02AC20 */
int Kk_03D0BC(const f3mem_t *m, f3regs_t *r); /* ROM 0x03D0BC */
int Kk_04419A(const f3mem_t *m, f3regs_t *r); /* ROM 0x04419A */
int Kk_047D2C(const f3mem_t *m, f3regs_t *r); /* ROM 0x047D2C */
int Kk_02553C(const f3mem_t *m, f3regs_t *r); /* ROM 0x02553C */
int Kk_02555E(const f3mem_t *m, f3regs_t *r); /* ROM 0x02555E */
int Kk_02594C(const f3mem_t *m, f3regs_t *r); /* ROM 0x02594C */
int Kk_044304(const f3mem_t *m, f3regs_t *r); /* ROM 0x044304 */
int Kk_04DD5E(const f3mem_t *m, f3regs_t *r); /* ROM 0x04DD5E */
int Kk_04DEAC(const f3mem_t *m, f3regs_t *r); /* ROM 0x04DEAC */
int Kk_04EB6E(const f3mem_t *m, f3regs_t *r); /* ROM 0x04EB6E */
int Kk_03CF1A(const f3mem_t *m, f3regs_t *r); /* ROM 0x03CF1A */
int Kk_04DCAA(const f3mem_t *m, f3regs_t *r); /* ROM 0x04DCAA */
int Kk_04DD8A(const f3mem_t *m, f3regs_t *r); /* ROM 0x04DD8A */
int Kk_04EB26(const f3mem_t *m, f3regs_t *r); /* ROM 0x04EB26 */
int Kk_04EB4C(const f3mem_t *m, f3regs_t *r); /* ROM 0x04EB4C */
int Kk_04EC00(const f3mem_t *m, f3regs_t *r); /* ROM 0x04EC00 */
int Kk_04F858(const f3mem_t *m, f3regs_t *r); /* ROM 0x04F858 */
int Kk_022156(const f3mem_t *m, f3regs_t *r); /* ROM 0x022156 */
int Kk_02AE04(const f3mem_t *m, f3regs_t *r); /* ROM 0x02AE04 */
int Kk_03CCB8(const f3mem_t *m, f3regs_t *r); /* ROM 0x03CCB8 */
int Kk_047FDE(const f3mem_t *m, f3regs_t *r); /* ROM 0x047FDE */
int Kk_04DC7C(const f3mem_t *m, f3regs_t *r); /* ROM 0x04DC7C */
int Kk_04DED8(const f3mem_t *m, f3regs_t *r); /* ROM 0x04DED8 */
int Kk_04DF3E(const f3mem_t *m, f3regs_t *r); /* ROM 0x04DF3E */
int Kk_02ACB4(const f3mem_t *m, f3regs_t *r); /* ROM 0x02ACB4 */
int Kk_03CD7A(const f3mem_t *m, f3regs_t *r); /* ROM 0x03CD7A */
int Kk_044324(const f3mem_t *m, f3regs_t *r); /* ROM 0x044324 */
int Kk_047EF2(const f3mem_t *m, f3regs_t *r); /* ROM 0x047EF2 */
int Kk_04D2A8(const f3mem_t *m, f3regs_t *r); /* ROM 0x04D2A8 */
int Kk_04E3EE(const f3mem_t *m, f3regs_t *r); /* ROM 0x04E3EE */
int Kk_04EB98(const f3mem_t *m, f3regs_t *r); /* ROM 0x04EB98 */
int Kk_02A770(const f3mem_t *m, f3regs_t *r); /* ROM 0x02A770 */
int Kk_042774(const f3mem_t *m, f3regs_t *r); /* ROM 0x042774 */
int Kk_048690(const f3mem_t *m, f3regs_t *r); /* ROM 0x048690 */
int Kk_04D51E(const f3mem_t *m, f3regs_t *r); /* ROM 0x04D51E */
int Kk_04EAA2(const f3mem_t *m, f3regs_t *r); /* ROM 0x04EAA2 */
int Kk_096F4E(const f3mem_t *m, f3regs_t *r); /* ROM 0x096F4E */
int Kk_0976F2(const f3mem_t *m, f3regs_t *r); /* ROM 0x0976F2 */
int Kk_027A74(const f3mem_t *m, f3regs_t *r); /* ROM 0x027A74 */
int Kk_027ABA(const f3mem_t *m, f3regs_t *r); /* ROM 0x027ABA */
int Kk_029E20(const f3mem_t *m, f3regs_t *r); /* ROM 0x029E20 */
int Kk_04D264(const f3mem_t *m, f3regs_t *r); /* ROM 0x04D264 */
int Kk_04EAE6(const f3mem_t *m, f3regs_t *r); /* ROM 0x04EAE6 */
int Kk_050D48(const f3mem_t *m, f3regs_t *r); /* ROM 0x050D48 */
int Kk_027FDE(const f3mem_t *m, f3regs_t *r); /* ROM 0x027FDE */
int Kk_02A182(const f3mem_t *m, f3regs_t *r); /* ROM 0x02A182 */
int Kk_02C5A8(const f3mem_t *m, f3regs_t *r); /* ROM 0x02C5A8 */
int Kk_03CD12(const f3mem_t *m, f3regs_t *r); /* ROM 0x03CD12 */
int Kk_041FB6(const f3mem_t *m, f3regs_t *r); /* ROM 0x041FB6 */
int Kk_047E42(const f3mem_t *m, f3regs_t *r); /* ROM 0x047E42 */
int Kk_048A9C(const f3mem_t *m, f3regs_t *r); /* ROM 0x048A9C */
int Kk_0267B2(const f3mem_t *m, f3regs_t *r); /* ROM 0x0267B2 */
int Kk_041E7E(const f3mem_t *m, f3regs_t *r); /* ROM 0x041E7E */
int Kk_042DEA(const f3mem_t *m, f3regs_t *r); /* ROM 0x042DEA */
int Kk_06FC8E(const f3mem_t *m, f3regs_t *r); /* ROM 0x06FC8E */
int Kk_002992(const f3mem_t *m, f3regs_t *r); /* ROM 0x002992 */
int Kk_027818(const f3mem_t *m, f3regs_t *r); /* ROM 0x027818 */
int Kk_02C74C(const f3mem_t *m, f3regs_t *r); /* ROM 0x02C74C */
/* END generated */
#endif
