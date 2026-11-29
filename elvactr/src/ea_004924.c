/* ROM 0x004924: queue motion mode 3 for the object record and arm it.
 * Stores 3 in the queued motion id at A5-0xABE, then (common tail at 0x496C)
 * builds the staged position deltas at A5-0xAC2 / A5-0xAC0 from the A4
 * record's fields +0x46/+0x4A plus the three velocity words +0x52/+0x54,
 * +0xA8/+0xAA, copies A4+0xAC into the flag word at A5-0xAC4, and hands the
 * record to 0x0B948A, which pops the command ring and arms it.
 *
 *   004924  move.w #$3,-$abe(a5)
 *   00492A  bra.b  $496C
 *   00496C  move.w $46(a4),-$ac2(a5) ; move.w $4a(a4),-$ac0(a5)
 *   004978  D0.w = $52(a4) ; D1.w = $54(a4)
 *   004980  add.w D0,-$ac2(a5) ; add.w D1,-$ac0(a5)
 *   004988  D0.w = $a8(a4) ; add.w D0,-$ac2(a5)
 *   004990  D0.w = $aa(a4) ; add.w D0,-$ac0(a5)
 *   004998  move.w $ac(a4),-$ac4(a5)
 *   00499E  jsr $0B948A
 *   0049A4  rts
 *
 * 0x00492C / 0x004942 / 0x004958 are separate entry points that join the same
 * tail with modes 2 / 0 / 1 (each preceded by a jsr $2F3A); this entry only
 * ever takes the mode-3 branch. */
#include "ea_auto.h"

int Ea_004924(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0, d1;

    wr16(m, a5 - 0xABEu, 3u);                            /* 0x004924 */

    /* 0x00492A bra.b $496C -> common tail */
    wr16(m, a5 - 0xAC2u, rd16(m, a4 + 0x046u));          /* 0x00496C */
    wr16(m, a5 - 0xAC0u, rd16(m, a4 + 0x04Au));          /* 0x004972 */

    d0 = set_word(r->d[0], rd16(m, a4 + 0x052u));        /* 0x004978 move.w $52(a4),d0 */
    d1 = set_word(r->d[1], rd16(m, a4 + 0x054u));        /* 0x00497C move.w $54(a4),d1 */
    r->d[0] = d0;
    r->d[1] = d1;

    wr16(m, a5 - 0xAC2u,                                /* 0x004980 add.w d0,-$ac2(a5) */
         (uint16_t)(rd16(m, a5 - 0xAC2u) + (uint16_t)d0));
    wr16(m, a5 - 0xAC0u,                                /* 0x004984 add.w d1,-$ac0(a5) */
         (uint16_t)(rd16(m, a5 - 0xAC0u) + (uint16_t)d1));

    d0 = set_word(r->d[0], rd16(m, a4 + 0x0A8u));        /* 0x004988 move.w $a8(a4),d0 */
    r->d[0] = d0;
    wr16(m, a5 - 0xAC2u,                                /* 0x00498C add.w d0,-$ac2(a5) */
         (uint16_t)(rd16(m, a5 - 0xAC2u) + (uint16_t)d0));

    d0 = set_word(r->d[0], rd16(m, a4 + 0x0AAu));        /* 0x004990 move.w $aa(a4),d0 */
    r->d[0] = d0;
    wr16(m, a5 - 0xAC0u,                                /* 0x004994 add.w d0,-$ac0(a5) */
         (uint16_t)(rd16(m, a5 - 0xAC0u) + (uint16_t)d0));

    wr16(m, a5 - 0xAC4u, rd16(m, a4 + 0x0ACu));          /* 0x004998 */

    push_long(m, r, 0x0049A4u);                          /* 0x00499E jsr $0B948A */
    if (Ea_0B948A(m, r) < 0)
        return -1;

    r->a[7] = sp + 4u;                                   /* 0x0049A4 rts */
    return 0;
}
