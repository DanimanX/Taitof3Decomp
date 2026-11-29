/* ROM 0x1355D2: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x1355D2: an empty state handler -- a bare rts and nothing else.
 *
 *   1355D2  4e75  rts            (maincpu.bin bytes 4E 75, work/functions.tsv
 *                                 gives it size 2)
 *
 * It is the "no entry action" handler of record 12 of the 15-record state
 * table at 0x134D88..0x134DFF (two longs each: <entry handler>, <chain>):
 *   rec 0-7  0x134D88..0x134DC4   134EC8 134FC6 135198 1351AE 1351F6
 *                                 13520C 1352F8 135376 / 135A06
 *   rec 8-12 0x134DC8..0x134DE8   13538C 13546E 135484 1355B6 1355D2
 *                                 / 135A3C
 *   rec 13-14 0x134DF0,0x134DF8   1355D4 1356D0 / 135A06
 * Rec 12 is 0x134DE8: entry 0x001355D2 (this routine), chain 0x00135A3C.
 * 0x135A3C is the shared 13-call per-frame body (bsr 0x1357FC .. 0x13660E,
 * rts at 0x135A70), so entering record 12 only skips the entry action; the
 * tick chain that follows is the one records 8-12 share.
 *
 * Reachability: the only 32-bit word in the 2 MiB ROM equal to 0x001355D2 is
 * the table slot at 0x134DE8. Sweeping every one of the 1600 Ghidra functions
 * in work/functions.tsv (capstone, 68000 BE / 68020) finds no jsr/bsr/jmp with
 * that target, and no instruction whose operand lies in 0x134D80-0x134E00
 * (the table base 0x134DC8 also appears nowhere in the ROM as a long), so
 * nothing in the image statically selects record 4. An entry-breakpoint
 * capture in three states (P_play5000, P_play9000, A_attract4000, 60 frames
 * each) logs 0 hits at 0x1355D2; the routine only runs when injected.
 *
 * The rts only pops the return address (SP += 4); it touches no register the
 * caller keeps and no memory byte. */
#include "ea_auto.h"

int Ea_1355D2(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;                                 /* 0x1355D2 rts */
    return 0;
}
