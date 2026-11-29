/* ROM 0x005068: flip the word at A5+0x1CE0, shift its old bit 0 into the
 * one-bit field at A5+0x1CDE bit 15 (word bit 0), then store
 * (bit 15 of ~old) | 0x00600310 as a long at A5+0x1CE2.
 *
 *   005068  D0.W = w[A5+0x1CE0]
 *   00506C  not.w A5+0x1CE0
 *   005070  bfins D0,A5+0x1CDE{15:1}   ; insert D0 bit 0 at offset 15
 *   005076  not.w D0
 *   005078  andi.l #$8000,D0
 *   00507E  ori.l #$00600310,D0
 *   005084  l[A5+0x1CE2] = D0
 *   005088  rts
 *
 * A5+0x1CE0 = 0x409CE0, A5+0x1CDE = 0x409CDE, A5+0x1CE2 = 0x409CE2. */
#include "ea_auto.h"

int Ea_005068(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t w, fld;

    w = rd16(m, a5 + 0x1CE0u);                       /* 0x005068 move.w $1ce0(a5),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)w;
    wr16(m, a5 + 0x1CE0u,                            /* 0x00506C not.w $1ce0(a5) */
         (uint16_t)~rd16(m, a5 + 0x1CE0u));
    /* 0x005070 bfins d0,$1cde(a5){15:1}: offset 15 counts from the MSB of the
     * byte at A5+0x1CDE, so the field is bit 0 of that word; a one-bit BFINS
     * takes bit 0 of the source. */
    fld = rd16(m, a5 + 0x1CDEu);
    fld = (uint16_t)((fld & 0xFFFEu) | (uint16_t)(w & 0x0001u));
    wr16(m, a5 + 0x1CDEu, fld);

    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)(uint16_t)(~w); /* 0x005076 not.w d0 */
    r->d[0] &= 0x00008000u;                          /* 0x005078 andi.l #$8000 */
    r->d[0] |= 0x00600310u;                          /* 0x00507E ori.l #$600310 */
    wr32(m, a5 + 0x1CE2u, r->d[0]);                  /* 0x005084 move.l d0,$1ce2(a5) */
    r->a[7] += 4u;                                   /* 0x005088 rts */
    return 0;
}
