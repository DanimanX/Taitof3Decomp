/* Bubble Bobble II (bublbob2) register-level routines. Same convention as
 * dariusg's src/auto (fn_auto.h) and elvactr's ea_auto.h: each Bb_<ADDR> takes
 * the 68k register file with A7 at the return address and leaves it as the
 * ROM does after its rts; a return < 0 means the call reached a path not
 * decompiled yet. Accepted only bit-exact against a MAME capture
 * (bublbob2/tests/fn_auto.inc, make test-bublbob2). */
#ifndef BB_AUTO_H
#define BB_AUTO_H
#include "../../src/common/f3mem.h"
#include "../../src/common/f3regs.h"
#include "../../src/auto/fn_call_frames.h"   /* push_long, push_word, set_word */
/* 0x0433CC air-current scan, also entered at 0x0433D8 (bb_04322E.c) */
void Bb_0433CC_scan(const f3mem_t *m, f3regs_t *r, int swap);
/* 0x01B434 text block copy (bb_04534A.c) */
void Bb_01B434_copy(const f3mem_t *m, f3regs_t *r);
/* bubble state handlers inside 0x042E30 (bb_042E30.c) */
int Bb_042E30_at(const f3mem_t *m, f3regs_t *r, uint32_t entry);
/* 0x0062D4 digit records (bb_00606A.c) */
void Bb_0062D4_draw(const f3mem_t *m, f3regs_t *r);
/* 0x0B67D0 name-entry letters (bb_0B6284.c) */
void Bb_0B67D0_draw(const f3mem_t *m, f3regs_t *r);
int Bb_0A9F54(const f3mem_t *m, f3regs_t *r);
/* 0x018554 walk script pick (bb_01B308.c); caller stores the movem frame */
void Bb_018554_walk(const f3mem_t *m, f3regs_t *r);
int Bb_0BD80A_at(const f3mem_t *m, f3regs_t *r, uint32_t entry); /* entries 0BD80A/0BD812 */
int Bb_0BD9E8_jump(const f3mem_t *m, f3regs_t *r); /* in bb_0BD71C.c */
int Bb_015C7A(const f3mem_t *m, f3regs_t *r); /* in bb_0150E4.c */
int Bb_0163C6(const f3mem_t *m, f3regs_t *r); /* in bb_0150E4.c */
int Bb_016510(const f3mem_t *m, f3regs_t *r); /* in bb_0150E4.c */
int Bb_015FD4(const f3mem_t *m, f3regs_t *r); /* in bb_0150E4.c */
int Bb_016152(const f3mem_t *m, f3regs_t *r); /* in bb_0150E4.c */
int Bb_015134(const f3mem_t *m, f3regs_t *r); /* in bb_0150E4.c */
/* BEGIN generated */
int Bb_0F4FB4(const f3mem_t *m, f3regs_t *r); /* ROM 0x0F4FB4 */
int Bb_0F4238(const f3mem_t *m, f3regs_t *r); /* ROM 0x0F4238 */
int Bb_015AD2(const f3mem_t *m, f3regs_t *r); /* ROM 0x015AD2 */
int Bb_015AE2(const f3mem_t *m, f3regs_t *r); /* ROM 0x015AE2 */
int Bb_0F4530(const f3mem_t *m, f3regs_t *r); /* ROM 0x0F4530 */
int Bb_0F44F8(const f3mem_t *m, f3regs_t *r); /* ROM 0x0F44F8 */
int Bb_0F4C1C(const f3mem_t *m, f3regs_t *r); /* ROM 0x0F4C1C */
int Bb_0F4F8A(const f3mem_t *m, f3regs_t *r); /* ROM 0x0F4F8A */
int Bb_0F449E(const f3mem_t *m, f3regs_t *r); /* ROM 0x0F449E */
int Bb_0F4EF6(const f3mem_t *m, f3regs_t *r); /* ROM 0x0F4EF6 */
int Bb_001A04(const f3mem_t *m, f3regs_t *r); /* ROM 0x001A04 */
int Bb_01B3FE(const f3mem_t *m, f3regs_t *r); /* ROM 0x01B3FE */
int Bb_01B40A(const f3mem_t *m, f3regs_t *r); /* ROM 0x01B40A */
int Bb_01B48C(const f3mem_t *m, f3regs_t *r); /* ROM 0x01B48C */
int Bb_01B496(const f3mem_t *m, f3regs_t *r); /* ROM 0x01B496 */
int Bb_049B0A(const f3mem_t *m, f3regs_t *r); /* ROM 0x049B0A */
int Bb_00D94A(const f3mem_t *m, f3regs_t *r); /* ROM 0x00D94A */
int Bb_0469E6(const f3mem_t *m, f3regs_t *r); /* ROM 0x0469E6 */
int Bb_0AD99C(const f3mem_t *m, f3regs_t *r); /* ROM 0x0AD99C */
int Bb_0BD762(const f3mem_t *m, f3regs_t *r); /* ROM 0x0BD762 */
int Bb_00606A(const f3mem_t *m, f3regs_t *r); /* ROM 0x00606A */
int Bb_045A9C(const f3mem_t *m, f3regs_t *r); /* ROM 0x045A9C */
int Bb_00D522(const f3mem_t *m, f3regs_t *r); /* ROM 0x00D522 */
int Bb_00D29C(const f3mem_t *m, f3regs_t *r); /* ROM 0x00D29C */
int Bb_0EECCC(const f3mem_t *m, f3regs_t *r); /* ROM 0x0EECCC */
int Bb_0E974C(const f3mem_t *m, f3regs_t *r); /* ROM 0x0E974C */
int Bb_0AD9AA(const f3mem_t *m, f3regs_t *r); /* ROM 0x0AD9AA */
int Bb_0C9392(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C9392 */
int Bb_016ADE(const f3mem_t *m, f3regs_t *r); /* ROM 0x016ADE */
int Bb_0E9B1E(const f3mem_t *m, f3regs_t *r); /* ROM 0x0E9B1E */
int Bb_0EF230(const f3mem_t *m, f3regs_t *r); /* ROM 0x0EF230 */
int Bb_0BD80A(const f3mem_t *m, f3regs_t *r); /* ROM 0x0BD80A */
int Bb_0F440E(const f3mem_t *m, f3regs_t *r); /* ROM 0x0F440E */
int Bb_0F42E6(const f3mem_t *m, f3regs_t *r); /* ROM 0x0F42E6 */
int Bb_0F44B6(const f3mem_t *m, f3regs_t *r); /* ROM 0x0F44B6 */
int Bb_045B74(const f3mem_t *m, f3regs_t *r); /* ROM 0x045B74 */
int Bb_045B5C(const f3mem_t *m, f3regs_t *r); /* ROM 0x045B5C */
int Bb_04534A(const f3mem_t *m, f3regs_t *r); /* ROM 0x04534A */
int Bb_045E74(const f3mem_t *m, f3regs_t *r); /* ROM 0x045E74 */
int Bb_0B2E60(const f3mem_t *m, f3regs_t *r); /* ROM 0x0B2E60 */
int Bb_0A7760(const f3mem_t *m, f3regs_t *r); /* ROM 0x0A7760 */
int Bb_0B6284(const f3mem_t *m, f3regs_t *r); /* ROM 0x0B6284 */
int Bb_0431AE(const f3mem_t *m, f3regs_t *r); /* ROM 0x0431AE */
int Bb_04322E(const f3mem_t *m, f3regs_t *r); /* ROM 0x04322E */
int Bb_042E30(const f3mem_t *m, f3regs_t *r); /* ROM 0x042E30 */
int Bb_0AFC24(const f3mem_t *m, f3regs_t *r); /* ROM 0x0AFC24 */
int Bb_0A4810(const f3mem_t *m, f3regs_t *r); /* ROM 0x0A4810 */
int Bb_01B34E(const f3mem_t *m, f3regs_t *r); /* ROM 0x01B34E */
int Bb_01B308(const f3mem_t *m, f3regs_t *r); /* ROM 0x01B308 */
int Bb_01BE54(const f3mem_t *m, f3regs_t *r); /* ROM 0x01BE54 */
int Bb_0457F4(const f3mem_t *m, f3regs_t *r); /* ROM 0x0457F4 */
int Bb_01BB92(const f3mem_t *m, f3regs_t *r); /* ROM 0x01BB92 */
int Bb_0A42A4(const f3mem_t *m, f3regs_t *r); /* ROM 0x0A42A4 */
int Bb_0180DE(const f3mem_t *m, f3regs_t *r); /* ROM 0x0180DE */
int Bb_045D60(const f3mem_t *m, f3regs_t *r); /* ROM 0x045D60 */
int Bb_0467E0(const f3mem_t *m, f3regs_t *r); /* ROM 0x0467E0 */
int Bb_0ED8F6(const f3mem_t *m, f3regs_t *r); /* ROM 0x0ED8F6 */
int Bb_0ACA3C(const f3mem_t *m, f3regs_t *r); /* ROM 0x0ACA3C */
int Bb_042E02(const f3mem_t *m, f3regs_t *r); /* ROM 0x042E02 */
int Bb_042ABE(const f3mem_t *m, f3regs_t *r); /* ROM 0x042ABE */
int Bb_0B6830(const f3mem_t *m, f3regs_t *r); /* ROM 0x0B6830 */
int Bb_0EF12A(const f3mem_t *m, f3regs_t *r); /* ROM 0x0EF12A */
int Bb_0A98E8(const f3mem_t *m, f3regs_t *r); /* ROM 0x0A98E8 */
int Bb_017AF8(const f3mem_t *m, f3regs_t *r); /* ROM 0x017AF8 */
int Bb_0ED85C(const f3mem_t *m, f3regs_t *r); /* ROM 0x0ED85C */
int Bb_018EB0(const f3mem_t *m, f3regs_t *r); /* ROM 0x018EB0 */
int Bb_0A9DA0(const f3mem_t *m, f3regs_t *r); /* ROM 0x0A9DA0 */
int Bb_0EE11C(const f3mem_t *m, f3regs_t *r); /* ROM 0x0EE11C */
int Bb_0EE180(const f3mem_t *m, f3regs_t *r); /* ROM 0x0EE180 */
int Bb_0C10DE(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C10DE */
int Bb_045754(const f3mem_t *m, f3regs_t *r); /* ROM 0x045754 */
int Bb_0BD770(const f3mem_t *m, f3regs_t *r); /* ROM 0x0BD770 */
int Bb_0BD78E(const f3mem_t *m, f3regs_t *r); /* ROM 0x0BD78E */
int Bb_0BD7DA(const f3mem_t *m, f3regs_t *r); /* ROM 0x0BD7DA */
int Bb_0BDD3E(const f3mem_t *m, f3regs_t *r); /* ROM 0x0BDD3E */
int Bb_0C101A(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C101A */
int Bb_0A41E0(const f3mem_t *m, f3regs_t *r); /* ROM 0x0A41E0 */
int Bb_00E824(const f3mem_t *m, f3regs_t *r); /* ROM 0x00E824 */
int Bb_00E86C(const f3mem_t *m, f3regs_t *r); /* ROM 0x00E86C */
int Bb_0B66D8(const f3mem_t *m, f3regs_t *r); /* ROM 0x0B66D8 */
int Bb_00D88E(const f3mem_t *m, f3regs_t *r); /* ROM 0x00D88E */
int Bb_00E596(const f3mem_t *m, f3regs_t *r); /* ROM 0x00E596 */
int Bb_01BA24(const f3mem_t *m, f3regs_t *r); /* ROM 0x01BA24 */
int Bb_0C960C(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C960C */
int Bb_00BC8E(const f3mem_t *m, f3regs_t *r); /* ROM 0x00BC8E */
int Bb_00C936(const f3mem_t *m, f3regs_t *r); /* ROM 0x00C936 */
int Bb_00D766(const f3mem_t *m, f3regs_t *r); /* ROM 0x00D766 */
int Bb_017578(const f3mem_t *m, f3regs_t *r); /* ROM 0x017578 */
int Bb_0E9AEC(const f3mem_t *m, f3regs_t *r); /* ROM 0x0E9AEC */
int Bb_0EEF92(const f3mem_t *m, f3regs_t *r); /* ROM 0x0EEF92 */
int Bb_0ED7EA(const f3mem_t *m, f3regs_t *r); /* ROM 0x0ED7EA */
int Bb_0015D0(const f3mem_t *m, f3regs_t *r); /* ROM 0x0015D0 */
int Bb_00E4CA(const f3mem_t *m, f3regs_t *r); /* ROM 0x00E4CA */
int Bb_01754C(const f3mem_t *m, f3regs_t *r); /* ROM 0x01754C */
int Bb_0AF058(const f3mem_t *m, f3regs_t *r); /* ROM 0x0AF058 */
int Bb_0AD974(const f3mem_t *m, f3regs_t *r); /* ROM 0x0AD974 */
int Bb_01BA8E(const f3mem_t *m, f3regs_t *r); /* ROM 0x01BA8E */
int Bb_0ED8DA(const f3mem_t *m, f3regs_t *r); /* ROM 0x0ED8DA */
int Bb_045AB2(const f3mem_t *m, f3regs_t *r); /* ROM 0x045AB2 */
int Bb_0ACB0E(const f3mem_t *m, f3regs_t *r); /* ROM 0x0ACB0E */
int Bb_00D92C(const f3mem_t *m, f3regs_t *r); /* ROM 0x00D92C */
int Bb_0ED81E(const f3mem_t *m, f3regs_t *r); /* ROM 0x0ED81E */
int Bb_01B7D2(const f3mem_t *m, f3regs_t *r); /* ROM 0x01B7D2 */
int Bb_01BEAC(const f3mem_t *m, f3regs_t *r); /* ROM 0x01BEAC */
int Bb_018D64(const f3mem_t *m, f3regs_t *r); /* ROM 0x018D64 */
int Bb_017A6E(const f3mem_t *m, f3regs_t *r); /* ROM 0x017A6E */
int Bb_0BD71C(const f3mem_t *m, f3regs_t *r); /* ROM 0x0BD71C */
int Bb_0BDA2A(const f3mem_t *m, f3regs_t *r); /* ROM 0x0BDA2A */
int Bb_01D332(const f3mem_t *m, f3regs_t *r); /* ROM 0x01D332 */
int Bb_00657A(const f3mem_t *m, f3regs_t *r); /* ROM 0x00657A */
int Bb_018F20(const f3mem_t *m, f3regs_t *r); /* ROM 0x018F20 */
int Bb_0ABD68(const f3mem_t *m, f3regs_t *r); /* ROM 0x0ABD68 */
int Bb_0EF10A(const f3mem_t *m, f3regs_t *r); /* ROM 0x0EF10A */
int Bb_0AF03A(const f3mem_t *m, f3regs_t *r); /* ROM 0x0AF03A */
int Bb_0ED5CC(const f3mem_t *m, f3regs_t *r); /* ROM 0x0ED5CC */
int Bb_00F01C(const f3mem_t *m, f3regs_t *r); /* ROM 0x00F01C */
int Bb_00E60A(const f3mem_t *m, f3regs_t *r); /* ROM 0x00E60A */
int Bb_01B6E0(const f3mem_t *m, f3regs_t *r); /* ROM 0x01B6E0 */
int Bb_01D484(const f3mem_t *m, f3regs_t *r); /* ROM 0x01D484 */
int Bb_0456D4(const f3mem_t *m, f3regs_t *r); /* ROM 0x0456D4 */
int Bb_0150E4(const f3mem_t *m, f3regs_t *r); /* ROM 0x0150E4 */
int Bb_014FEC(const f3mem_t *m, f3regs_t *r); /* ROM 0x014FEC */
int Bb_01B926(const f3mem_t *m, f3regs_t *r); /* ROM 0x01B926 */
int Bb_0AB9D8(const f3mem_t *m, f3regs_t *r); /* ROM 0x0AB9D8 */
int Bb_0AC7C8(const f3mem_t *m, f3regs_t *r); /* ROM 0x0AC7C8 */
int Bb_0B6244(const f3mem_t *m, f3regs_t *r); /* ROM 0x0B6244 */
int Bb_0D1D7A(const f3mem_t *m, f3regs_t *r); /* ROM 0x0D1D7A */
int Bb_00E648(const f3mem_t *m, f3regs_t *r); /* ROM 0x00E648 */
int Bb_0ABD60(const f3mem_t *m, f3regs_t *r); /* ROM 0x0ABD60 */
int Bb_01B3E0(const f3mem_t *m, f3regs_t *r); /* ROM 0x01B3E0 */
int Bb_01D31A(const f3mem_t *m, f3regs_t *r); /* ROM 0x01D31A */
int Bb_0C9380(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C9380 */
int Bb_0ED740(const f3mem_t *m, f3regs_t *r); /* ROM 0x0ED740 */
int Bb_00E284(const f3mem_t *m, f3regs_t *r); /* ROM 0x00E284 */
int Bb_0ABA22(const f3mem_t *m, f3regs_t *r); /* ROM 0x0ABA22 */
int Bb_0C0F16(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C0F16 */
int Bb_0EEC44(const f3mem_t *m, f3regs_t *r); /* ROM 0x0EEC44 */
int Bb_0BD5A8(const f3mem_t *m, f3regs_t *r); /* ROM 0x0BD5A8 */
int Bb_0BDAD0(const f3mem_t *m, f3regs_t *r); /* ROM 0x0BDAD0 */
int Bb_0BDC16(const f3mem_t *m, f3regs_t *r); /* ROM 0x0BDC16 */
int Bb_0BEA6C(const f3mem_t *m, f3regs_t *r); /* ROM 0x0BEA6C */
int Bb_0BEEE8(const f3mem_t *m, f3regs_t *r); /* ROM 0x0BEEE8 */
int Bb_0BF030(const f3mem_t *m, f3regs_t *r); /* ROM 0x0BF030 */
int Bb_0BF068(const f3mem_t *m, f3regs_t *r); /* ROM 0x0BF068 */
int Bb_0BF108(const f3mem_t *m, f3regs_t *r); /* ROM 0x0BF108 */
int Bb_0BF25C(const f3mem_t *m, f3regs_t *r); /* ROM 0x0BF25C */
int Bb_0BF4BC(const f3mem_t *m, f3regs_t *r); /* ROM 0x0BF4BC */
int Bb_0C4338(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C4338 */
int Bb_0C43E6(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C43E6 */
int Bb_0C451C(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C451C */
int Bb_0C4610(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C4610 */
int Bb_0C4666(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C4666 */
int Bb_0C4740(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C4740 */
int Bb_0C48C8(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C48C8 */
int Bb_0C4990(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C4990 */
int Bb_0C49C0(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C49C0 */
int Bb_0C4B7E(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C4B7E */
int Bb_0C4D26(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C4D26 */
int Bb_0C4ECE(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C4ECE */
int Bb_0BE5D8(const f3mem_t *m, f3regs_t *r); /* ROM 0x0BE5D8 */
int Bb_0BE918(const f3mem_t *m, f3regs_t *r); /* ROM 0x0BE918 */
int Bb_0BF4EC(const f3mem_t *m, f3regs_t *r); /* ROM 0x0BF4EC */
int Bb_0BFD14(const f3mem_t *m, f3regs_t *r); /* ROM 0x0BFD14 */
int Bb_0BFD56(const f3mem_t *m, f3regs_t *r); /* ROM 0x0BFD56 */
int Bb_0BFD7A(const f3mem_t *m, f3regs_t *r); /* ROM 0x0BFD7A */
int Bb_0BFDA0(const f3mem_t *m, f3regs_t *r); /* ROM 0x0BFDA0 */
int Bb_0BFDBE(const f3mem_t *m, f3regs_t *r); /* ROM 0x0BFDBE */
int Bb_0BFDEC(const f3mem_t *m, f3regs_t *r); /* ROM 0x0BFDEC */
int Bb_0BFEBA(const f3mem_t *m, f3regs_t *r); /* ROM 0x0BFEBA */
int Bb_0C00C0(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C00C0 */
int Bb_0C0212(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C0212 */
int Bb_0C0260(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C0260 */
int Bb_0C0282(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C0282 */
int Bb_0C0322(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C0322 */
int Bb_0C23B2(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C23B2 */
int Bb_0C242E(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C242E */
int Bb_0C269E(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C269E */
int Bb_0C2728(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C2728 */
int Bb_0C2900(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C2900 */
int Bb_0C2A76(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C2A76 */
int Bb_0C2AD2(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C2AD2 */
int Bb_0C2B08(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C2B08 */
int Bb_0C2B5C(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C2B5C */
int Bb_0C2BE6(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C2BE6 */
int Bb_0C2E26(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C2E26 */
int Bb_0C38E8(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C38E8 */
int Bb_0C3A0E(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C3A0E */
int Bb_0C3B0E(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C3B0E */
int Bb_0C3B6C(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C3B6C */
int Bb_0C684A(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C684A */
int Bb_0C6A88(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C6A88 */
int Bb_0C6BE4(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C6BE4 */
int Bb_0C6D50(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C6D50 */
int Bb_0C6E6A(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C6E6A */
int Bb_0C6EA8(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C6EA8 */
int Bb_0C6F9C(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C6F9C */
int Bb_0C6FF2(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C6FF2 */
int Bb_0C7116(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C7116 */
int Bb_0C722C(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C722C */
int Bb_0C7354(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C7354 */
int Bb_0C73A6(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C73A6 */
int Bb_0C73D2(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C73D2 */
int Bb_0C74DC(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C74DC */
int Bb_0C75EA(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C75EA */
int Bb_0C7614(const f3mem_t *m, f3regs_t *r); /* ROM 0x0C7614 */
/* END generated */
#endif
