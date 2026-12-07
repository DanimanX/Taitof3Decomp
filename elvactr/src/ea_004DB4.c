/* ROM 0x004DB4: per-tick shadow / landing marker of a falling object. When bit
 * 14 of the flag word at A4+0x5E is set (bit 14 counted from the MSB of the
 * byte at A4+0x5E = bit 6 of the byte at A4+0x5F = word mask 0x0002) it bumps
 * the scroll accumulator at A5-0x610E by 0x4000 (0x004E2C) and asks 0x15045E
 * to place the marker sprite at (A4+0x46, A4+0x4A-0x18) with the (1, 4) pair;
 * otherwise it returns without touching anything.
 *
 *   004DB4  bftst $5e(a4){14:1}
 *   004DBA  beq.b $4dde                     ; bit clear -> nothing to do
 *   004DBC  bsr.w $4e2c                     ; A5-0x610E += 0x4000
 *   004DC0  move.w $4a(a4),d0 ; subi.w #$18,d0   ; low word, high word kept
 *   004DC8  move.w #$4,-(a7)
 *   004DCC  move.w #$1,-(a7)
 *   004DD0  move.w d0,-(a7)
 *   004DD2  move.w $46(a4),-(a7)            ; arg order: x, y, 1, 4
 *   004DD6  jsr $15045e
 *   004DDC  addq.w #$8,a7                   ; drop the four word arguments
 *   004DDE  rts
 *
 * Only D0 changes here (15045E leaves its own value there); the skip path
 * leaves every register and every RAM byte exactly as it found them. */
#include "ea_auto.h"

int Ea_004DB4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];

    /* 0x004DB4 bftst $5e(a4){14:1} ; 0x004DBA beq.b $4dde */
    if ((rd16(m, a4 + 0x005Eu) & 0x0002u) != 0u) {
        push_long(m, r, 0x004DC0u);                 /* 0x004DBC bsr.w $4e2c */
        (void)Ea_004E2C(m, r);                      /* pops its own return PC */

        r->d[0] = set_word(r->d[0],                  /* 0x004DC0 move.w $4a(a4),d0 */
                           (uint16_t)(rd16(m, a4 + 0x004Au) - 0x18u)); /* 0x004DC4 */

        push_word(m, r, 0x0004u);                   /* 0x004DC8 */
        push_word(m, r, 0x0001u);                   /* 0x004DCC */
        push_word(m, r, (uint16_t)r->d[0]);         /* 0x004DD0 */
        push_word(m, r, rd16(m, a4 + 0x0046u));     /* 0x004DD2 */
        push_long(m, r, 0x004DDCu);                 /* 0x004DD6 jsr $15045e */
        if (Ea_15045E(m, r) != 0) return -1;

        r->a[7] += 8u;                              /* 0x004DDC addq.w #$8,a7 */
    }

    r->a[7] = sp + 4u;                              /* 0x004DDE rts */
    return 0;
}
