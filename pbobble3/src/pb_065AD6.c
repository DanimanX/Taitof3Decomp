/* ROM 0x065AD6: UNVERIFIED (in unver_ok.tsv, inj.py gives 0 pairs; calls ROM data table 0x004818): call 0x004818, test (D0.w > A4+0x46) & 1, and XOR with A4+0xAC into D0.w. */
#include "pb_auto.h"

int Pb_065AD6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0w, d1w;

    push_long(m, r, 0x00065ADAu);                   /* 0x065AD6 jsr $4818.w */
    r->pc = 0x00004818u;                            /* 0x004818 lies inside 0x00479E..0x00499D CRC16 ROM data table */
    return 0;

    d0w = ((int16_t)(uint16_t)r->d[0] > (int16_t)rd16(m, a4 + 0x0046u)) ? 1u : 0u; /* 0x065ADA..0x065AE0 cmp.w $46(a4), d0 ; sgt.b d0 ; andi.w #$1, d0 */
    d1w = rd16(m, a4 + 0x00ACu);                    /* 0x065AE4 move.w $ac(a4), d1 */
    r->d[1] = set_word(r->d[1], d1w);
    r->d[0] = set_word(r->d[0], (uint16_t)(d0w ^ d1w)); /* 0x065AE8 eor.w d1, d0 */
    r->a[7] += 4u;                                  /* 0x065AEA rts */
    return 0;
}
