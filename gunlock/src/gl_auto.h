/* Rayforce / Gunlock (gunlock) register-level routines. Same convention as
 * bublbob2's bb_auto.h: each Gl_<ADDR> takes the 68k register file with A7 at
 * the return address and leaves it as the ROM does after its rts; a return
 * < 0 means the call reached a path not decompiled yet. Accepted only
 * bit-exact against a MAME capture, comparing D0-D7, A0-A6, SP, all memory
 * and the stack below the entry SP (gunlock/tests/fn_auto.inc,
 * make test-gunlock). */
#ifndef GL_AUTO_H
#define GL_AUTO_H
#include "../../src/common/f3mem.h"
#include "../../src/common/f3regs.h"
#include "../../src/auto/fn_call_frames.h"   /* push_long, push_word, set_word */
/* BEGIN generated */
int Gl_00252A(const f3mem_t *m, f3regs_t *r); /* ROM 0x00252A */
int Gl_0027DE(const f3mem_t *m, f3regs_t *r); /* ROM 0x0027DE */
int Gl_0008D6(const f3mem_t *m, f3regs_t *r); /* ROM 0x0008D6 */
int Gl_000DA6(const f3mem_t *m, f3regs_t *r); /* ROM 0x000DA6 */
int Gl_000ED4(const f3mem_t *m, f3regs_t *r); /* ROM 0x000ED4 */
int Gl_00142C(const f3mem_t *m, f3regs_t *r); /* ROM 0x00142C */
int Gl_00152C(const f3mem_t *m, f3regs_t *r); /* ROM 0x00152C */
int Gl_001576(const f3mem_t *m, f3regs_t *r); /* ROM 0x001576 */
int Gl_0015D4(const f3mem_t *m, f3regs_t *r); /* ROM 0x0015D4 */
int Gl_001638(const f3mem_t *m, f3regs_t *r); /* ROM 0x001638 */
int Gl_0016AA(const f3mem_t *m, f3regs_t *r); /* ROM 0x0016AA */
int Gl_0016DE(const f3mem_t *m, f3regs_t *r); /* ROM 0x0016DE */
int Gl_001ED0(const f3mem_t *m, f3regs_t *r); /* ROM 0x001ED0 */
int Gl_001F24(const f3mem_t *m, f3regs_t *r); /* ROM 0x001F24 */
int Gl_001F7C(const f3mem_t *m, f3regs_t *r); /* ROM 0x001F7C */
int Gl_002000(const f3mem_t *m, f3regs_t *r); /* ROM 0x002000 */
int Gl_00208C(const f3mem_t *m, f3regs_t *r); /* ROM 0x00208C */
int Gl_002116(const f3mem_t *m, f3regs_t *r); /* ROM 0x002116 */
int Gl_00288C(const f3mem_t *m, f3regs_t *r); /* ROM 0x00288C */
int Gl_002946(const f3mem_t *m, f3regs_t *r); /* ROM 0x002946 */
int Gl_002B32(const f3mem_t *m, f3regs_t *r); /* ROM 0x002B32 */
int Gl_002B6C(const f3mem_t *m, f3regs_t *r); /* ROM 0x002B6C */
int Gl_002BB4(const f3mem_t *m, f3regs_t *r); /* ROM 0x002BB4 */
int Gl_002C50(const f3mem_t *m, f3regs_t *r); /* ROM 0x002C50 */
int Gl_002CCA(const f3mem_t *m, f3regs_t *r); /* ROM 0x002CCA */
int Gl_002D44(const f3mem_t *m, f3regs_t *r); /* ROM 0x002D44 */
int Gl_002D74(const f3mem_t *m, f3regs_t *r); /* ROM 0x002D74 */
int Gl_002E0A(const f3mem_t *m, f3regs_t *r); /* ROM 0x002E0A */
int Gl_002F68(const f3mem_t *m, f3regs_t *r); /* ROM 0x002F68 */
int Gl_003088(const f3mem_t *m, f3regs_t *r); /* ROM 0x003088 */
int Gl_0057FC(const f3mem_t *m, f3regs_t *r); /* ROM 0x0057FC */
int Gl_005950(const f3mem_t *m, f3regs_t *r); /* ROM 0x005950 */
int Gl_003A50(const f3mem_t *m, f3regs_t *r); /* ROM 0x003A50 */
int Gl_003A6E(const f3mem_t *m, f3regs_t *r); /* ROM 0x003A6E */
int Gl_003BF6(const f3mem_t *m, f3regs_t *r); /* ROM 0x003BF6 */
int Gl_0030D0(const f3mem_t *m, f3regs_t *r); /* ROM 0x0030D0 */
int Gl_003118(const f3mem_t *m, f3regs_t *r); /* ROM 0x003118 */
int Gl_00313C(const f3mem_t *m, f3regs_t *r); /* ROM 0x00313C */
int Gl_003450(const f3mem_t *m, f3regs_t *r); /* ROM 0x003450 */
int Gl_00349A(const f3mem_t *m, f3regs_t *r); /* ROM 0x00349A */
int Gl_003662(const f3mem_t *m, f3regs_t *r); /* ROM 0x003662 */
int Gl_00369A(const f3mem_t *m, f3regs_t *r); /* ROM 0x00369A */
int Gl_003742(const f3mem_t *m, f3regs_t *r); /* ROM 0x003742 */
int Gl_0037E4(const f3mem_t *m, f3regs_t *r); /* ROM 0x0037E4 */
int Gl_003830(const f3mem_t *m, f3regs_t *r); /* ROM 0x003830 */
int Gl_0039D4(const f3mem_t *m, f3regs_t *r); /* ROM 0x0039D4 */
int Gl_003A36(const f3mem_t *m, f3regs_t *r); /* ROM 0x003A36 */
int Gl_007CC8(const f3mem_t *m, f3regs_t *r); /* ROM 0x007CC8 */
int Gl_007D7C(const f3mem_t *m, f3regs_t *r); /* ROM 0x007D7C */
int Gl_0092CE(const f3mem_t *m, f3regs_t *r); /* ROM 0x0092CE */
int Gl_00946E(const f3mem_t *m, f3regs_t *r); /* ROM 0x00946E */
int Gl_009560(const f3mem_t *m, f3regs_t *r); /* ROM 0x009560 */
int Gl_009A6C(const f3mem_t *m, f3regs_t *r); /* ROM 0x009A6C */
int Gl_00A6C2(const f3mem_t *m, f3regs_t *r); /* ROM 0x00A6C2 */
int Gl_00A3F6(const f3mem_t *m, f3regs_t *r); /* ROM 0x00A3F6 */
int Gl_00A454(const f3mem_t *m, f3regs_t *r); /* ROM 0x00A454 */
int Gl_00A6EA(const f3mem_t *m, f3regs_t *r); /* ROM 0x00A6EA */
int Gl_00A82C(const f3mem_t *m, f3regs_t *r); /* ROM 0x00A82C */
int Gl_00A848(const f3mem_t *m, f3regs_t *r); /* ROM 0x00A848 */
int Gl_00A868(const f3mem_t *m, f3regs_t *r); /* ROM 0x00A868 */
int Gl_00A88A(const f3mem_t *m, f3regs_t *r); /* ROM 0x00A88A */
int Gl_00A8A8(const f3mem_t *m, f3regs_t *r); /* ROM 0x00A8A8 */
int Gl_00A8CA(const f3mem_t *m, f3regs_t *r); /* ROM 0x00A8CA */
int Gl_00AA44(const f3mem_t *m, f3regs_t *r); /* ROM 0x00AA44 */
int Gl_00AA66(const f3mem_t *m, f3regs_t *r); /* ROM 0x00AA66 */
int Gl_00AA8C(const f3mem_t *m, f3regs_t *r); /* ROM 0x00AA8C */
int Gl_00AAB4(const f3mem_t *m, f3regs_t *r); /* ROM 0x00AAB4 */
int Gl_00AAD8(const f3mem_t *m, f3regs_t *r); /* ROM 0x00AAD8 */
int Gl_00AB00(const f3mem_t *m, f3regs_t *r); /* ROM 0x00AB00 */
int Gl_00AC8C(const f3mem_t *m, f3regs_t *r); /* ROM 0x00AC8C */
int Gl_00ACAC(const f3mem_t *m, f3regs_t *r); /* ROM 0x00ACAC */
int Gl_00ACD0(const f3mem_t *m, f3regs_t *r); /* ROM 0x00ACD0 */
int Gl_00AD3E(const f3mem_t *m, f3regs_t *r); /* ROM 0x00AD3E */
int Gl_00AEBA(const f3mem_t *m, f3regs_t *r); /* ROM 0x00AEBA */
int Gl_00AED8(const f3mem_t *m, f3regs_t *r); /* ROM 0x00AED8 */
int Gl_00AEFA(const f3mem_t *m, f3regs_t *r); /* ROM 0x00AEFA */
int Gl_00AFA4(const f3mem_t *m, f3regs_t *r); /* ROM 0x00AFA4 */
int Gl_00B120(const f3mem_t *m, f3regs_t *r); /* ROM 0x00B120 */
int Gl_00B2EE(const f3mem_t *m, f3regs_t *r); /* ROM 0x00B2EE */
int Gl_00B502(const f3mem_t *m, f3regs_t *r); /* ROM 0x00B502 */
int Gl_00B51C(const f3mem_t *m, f3regs_t *r); /* ROM 0x00B51C */
int Gl_00B538(const f3mem_t *m, f3regs_t *r); /* ROM 0x00B538 */
int Gl_00B714(const f3mem_t *m, f3regs_t *r); /* ROM 0x00B714 */
int Gl_00B7B6(const f3mem_t *m, f3regs_t *r); /* ROM 0x00B7B6 */
int Gl_00B7D2(const f3mem_t *m, f3regs_t *r); /* ROM 0x00B7D2 */
int Gl_00B92C(const f3mem_t *m, f3regs_t *r); /* ROM 0x00B92C */
int Gl_012844(const f3mem_t *m, f3regs_t *r); /* ROM 0x012844 */
int Gl_0128FC(const f3mem_t *m, f3regs_t *r); /* ROM 0x0128FC */
int Gl_012A46(const f3mem_t *m, f3regs_t *r); /* ROM 0x012A46 */
int Gl_012B24(const f3mem_t *m, f3regs_t *r); /* ROM 0x012B24 */
int Gl_0148D0(const f3mem_t *m, f3regs_t *r); /* ROM 0x0148D0 */
int Gl_014A2A(const f3mem_t *m, f3regs_t *r); /* ROM 0x014A2A */
int Gl_018DF4(const f3mem_t *m, f3regs_t *r); /* ROM 0x018DF4 */
int Gl_018F1C(const f3mem_t *m, f3regs_t *r); /* ROM 0x018F1C */
int Gl_01912E(const f3mem_t *m, f3regs_t *r); /* ROM 0x01912E */
int Gl_0256AA(const f3mem_t *m, f3regs_t *r); /* ROM 0x0256AA */
int Gl_025930(const f3mem_t *m, f3regs_t *r); /* ROM 0x025930 */
int Gl_0259C2(const f3mem_t *m, f3regs_t *r); /* ROM 0x0259C2 */
int Gl_025AF6(const f3mem_t *m, f3regs_t *r); /* ROM 0x025AF6 */
int Gl_025B6A(const f3mem_t *m, f3regs_t *r); /* ROM 0x025B6A */
int Gl_012C04(const f3mem_t *m, f3regs_t *r); /* ROM 0x012C04 */
int Gl_012D4C(const f3mem_t *m, f3regs_t *r); /* ROM 0x012D4C */
int Gl_012FCC(const f3mem_t *m, f3regs_t *r); /* ROM 0x012FCC */
int Gl_01311A(const f3mem_t *m, f3regs_t *r); /* ROM 0x01311A */
int Gl_01320E(const f3mem_t *m, f3regs_t *r); /* ROM 0x01320E */
int Gl_0132B6(const f3mem_t *m, f3regs_t *r); /* ROM 0x0132B6 */
int Gl_0133C2(const f3mem_t *m, f3regs_t *r); /* ROM 0x0133C2 */
int Gl_0133FC(const f3mem_t *m, f3regs_t *r); /* ROM 0x0133FC */
int Gl_014056(const f3mem_t *m, f3regs_t *r); /* ROM 0x014056 */
int Gl_014630(const f3mem_t *m, f3regs_t *r); /* ROM 0x014630 */
int Gl_014868(const f3mem_t *m, f3regs_t *r); /* ROM 0x014868 */
int Gl_014890(const f3mem_t *m, f3regs_t *r); /* ROM 0x014890 */
int Gl_0196AC(const f3mem_t *m, f3regs_t *r); /* ROM 0x0196AC */
int Gl_01995C(const f3mem_t *m, f3regs_t *r); /* ROM 0x01995C */
int Gl_019A9E(const f3mem_t *m, f3regs_t *r); /* ROM 0x019A9E */
int Gl_025632(const f3mem_t *m, f3regs_t *r); /* ROM 0x025632 */
int Gl_025656(const f3mem_t *m, f3regs_t *r); /* ROM 0x025656 */
int Gl_0258D8(const f3mem_t *m, f3regs_t *r); /* ROM 0x0258D8 */
int Gl_025DF0(const f3mem_t *m, f3regs_t *r); /* ROM 0x025DF0 */
int Gl_025F2C(const f3mem_t *m, f3regs_t *r); /* ROM 0x025F2C */
int Gl_02601E(const f3mem_t *m, f3regs_t *r); /* ROM 0x02601E */
int Gl_02606A(const f3mem_t *m, f3regs_t *r); /* ROM 0x02606A */
int Gl_026220(const f3mem_t *m, f3regs_t *r); /* ROM 0x026220 */
int Gl_026240(const f3mem_t *m, f3regs_t *r); /* ROM 0x026240 */
/* END generated */
#endif
