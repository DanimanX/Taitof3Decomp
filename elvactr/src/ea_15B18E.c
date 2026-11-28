/* ROM 0x15B18E: if the player's screen offset is inside the 0..32 pixel box on
 * both axes, arm one of two scripts on the A4 record and hand over to 0x3AAC:
 *
 *   15B18E  d0 = w[A4+0x46] - w[A5+0x1BC4]   (x offset)
 *   15B196  d1 = w[A4+0x4A] - w[A5+0x1BC6]   (y offset)
 *   15B19E  a0 = long[A4+0xD4] ; if a0 != 0x4077BE then d0 -= 0x130
 *   15B1B0  cmp2.w bounds at 0x15B202 [0..0x20] on d0 -> out: 0x15B1FC
 *   15B1BA  cmp2.w bounds at 0x15B206 [0..0x20] on d1 -> out: 0x15B1FC
 *   15B1C4  d0 = w[A4+0x5A] - 0x141 ; bge 2 -> script 0x15BA96, else 0x15BA6E
 *   15B1D2  long[A4+0x1C] = handler ; a0 = A4+0x34 ; long[A4+0x20] = a0 ;
 *           clr.w A4+0x44
 *   15B1FC  jmp 0x3AAC (tail call: the callee pops our caller's return address)
 *
 * CMP2's word pair is the displacement word itself plus the two bound words,
 * i.e. the PC base is the displacement word: 0x15B1B4+0x4E = 0x15B202 and
 * 0x15B1BE+0x48 = 0x15B206, both [0, 0x20]. */
#include "ea_auto.h"

/* cmp2.w <bounds>,Dn ; bcs -> outside the signed range [lo, hi]. */
static int outside_box(const f3mem_t *m, uint32_t bounds, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, bounds);
    int16_t hi = (int16_t)rd16(m, bounds + 2u);
    int16_t n = (int16_t)v;

    return n < lo || n > hi;
}

int Ea_15B18E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0 = r->d[0];

    /* 0x15B18E move.w $46(a4),d0 ; 0x15B192 sub.w $1bc4(a5),d0 */
    d0 = (d0 & 0xFFFF0000u) |
         (uint32_t)(uint16_t)(rd16(m, a4 + 0x46u) - rd16(m, a5 + 0x1BC4u));
    /* 0x15B196 move.w $4a(a4),d1 ; 0x15B19A sub.w $1bc6(a5),d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) |
              (uint32_t)(uint16_t)(rd16(m, a4 + 0x4Au) - rd16(m, a5 + 0x1BC6u));
    /* 0x15B19E movea.l $d4(a4),a0 ; 0x15B1A2 cmpa.l #$4077be,a0 ;
     * 0x15B1A8 beq.b $15b1b0 ; 0x15B1AC subi.w #$130,d0 */
    r->a[0] = rd32(m, a4 + 0xD4u);
    if (r->a[0] != 0x004077BEu)
        d0 = (d0 & 0xFFFF0000u) | ((d0 - 0x130u) & 0xFFFFu);
    r->d[0] = d0;

    if (!outside_box(m, 0x0015B202u, (uint16_t)d0) &&        /* 0x15B1B0 */
        !outside_box(m, 0x0015B206u, (uint16_t)r->d[1])) {   /* 0x15B1BA */
        /* 0x15B1C4 move.w $5a(a4),d0 ; 0x15B1C8 subi.w #$141,d0 ;
         * 0x15B1CC cmpi.w #$2,d0 ; 0x15B1D0 bge.b $15b1e8 */
        uint32_t d = (uint32_t)(uint16_t)(rd16(m, a4 + 0x5Au) - 0x141u);

        r->d[0] = (d0 & 0xFFFF0000u) | d;
        if ((int16_t)d >= 2) {
            wr32(m, a4 + 0x1Cu, 0x0015BA96u);                /* 0x15B1E8 */
        } else {
            wr32(m, a4 + 0x1Cu, 0x0015BA6Eu);                /* 0x15B1D2 */
        }
        r->a[0] = a4 + 0x34u;                                /* 0x15B1DA/0x15B1F0 */
        wr32(m, a4 + 0x20u, r->a[0]);                        /* 0x15B1DE/0x15B1F4 */
        wr16(m, a4 + 0x44u, 0u);                             /* 0x15B1E2/0x15B1F8 */
    }

    return Ea_003AAC(m, r);                                  /* 0x15B1FC jmp */
}
