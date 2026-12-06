/* ROM 0x0D0658: per-object state dispatch. d0 = byte at A0+0x6C picks one of
 * the four entries of the long table at 0x0D0668 ([0D0A5A, 0D0A5A, 0D0A7C,
 * 0D0A96]); the dispatcher returns with its own rts (0x0D0666), so every
 * register is whatever the handler left:
 *
 *   0x0D0A5A (table[0], table[1]; separate function in functions.tsv) first
 *            installs the animation pointer 0x000CDF18 unless A6+0x26 already
 *            holds it (then just beq 0x0D0A7C), and falls into 0x0D0A7C.
 *   0x0D0A7C (also table[2]) A6+6  = (A0+6)   + A6+0x62
 *                            A6+0xA = (A0+0xA) + A6+0x64 ; d0 = that word.
 *   0x0D0A96 (table[3]) bare rts. An index past 3 runs off the table (the ROM
 *            would jump into 0x4E753D7C); no capture reaches one.
 * Fix (stack check): the dispatch jsr ([table]) pushes its return PC 0x0D0664
 * on every path; push it and pop both it and the entry rts (8 bytes).
 * Fixed (stack compare): the dispatch jsr ([table]) pushes its return PC 0x0D0664 on every path, including the bare-rts handler; push it and pop 8 (handler rts + dispatcher rts)
 */
#include "bb_auto.h"

int Bb_0D0658(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a6 = r->a[6];
    uint16_t idx, v;

    idx = rd8(m, a0 + 0x6Cu);                       /* 0x0D0658 moveq #0,d0 ; 0x0D065A move.b $6c(a0),d0 */
    r->d[0] = idx;                                  /* 0x0D065E jsr ([$d0668,pc,d0.w*4]) */
    push_long(m, r, 0x000D0664u);                   /* the jsr pushes its return PC */
    if (idx > 3)
        return -1;                                  /* no handler: the table ends at 0x0D0678 */
    if (idx != 2 && idx != 3) {                     /* 0x0D065E table[0]/[1] = 0x0D0A5A */
        /* ROM 0x0D0A5A: install the 0x000CDF18 animation pointer in the record. */
        if (rd32(m, a6 + 0x26u) == 0x000CDF18u)     /* 0x0D0A5A cmpi.l #$cdf18,$26(a6) */
            goto pos;                               /* 0x0D0A62 beq -> 0x0D0A7C */
        wr32(m, a6 + 0x26u, 0x000CDF18u);           /* 0x0D0A64 move.l #$cdf18,$26(a6) */
        wr32(m, a6 + 0x2Au, 0x000CDF18u);           /* 0x0D0A6C move.l $26(a6),$2a(a6) */
        wr16(m, a6 + 0x2Eu, 0u);                    /* 0x0D0A72 clr.w $2e(a6) */
        wr32(m, a6 + 0x66u, 0x000CDF18u);           /* 0x0D0A76 move.l $26(a6),$66(a6) */
    }
    if (idx == 3)                                   /* 0x0D065E table[3] = 0x0D0A96 */
        goto out;                                   /* 0x0D0A96 rts */
pos:                                                /* 0x0D0A7C, also table[2] (0x0D065E) */
    v = (uint16_t)(rd16(m, a0 + 6u) + rd16(m, a6 + 0x62u)); /* 0x0D0A7C move.w $6(a0),d0 ; 0x0D0A80 add.w $62(a6),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | v;
    wr16(m, a6 + 6u, v);                            /* 0x0D0A84 move.w d0,$6(a6) */
    v = (uint16_t)(rd16(m, a0 + 0xAu) + rd16(m, a6 + 0x64u)); /* 0x0D0A88 move.w $a(a0),d0 ; 0x0D0A8C add.w $64(a6),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | v;
    wr16(m, a6 + 0xAu, v);                          /* 0x0D0A90 move.w d0,$a(a6) */
out:                                                /* 0x0D0A94 rts */
    r->a[7] += 8u;                                  /* handler rts pops the jsr PC, then 0x0D0666 rts */
    return 0;
}
