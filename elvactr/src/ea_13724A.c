/* ROM 0x13724A: per-frame tick of the attract "image" banner object at A4: count
 * down its +0 delay word and, when it expires, reload it with 4 and step the
 * strip row at +4 by -0x10FF; then mirror that row once into the right edge
 * (0x626230, forward) or the left edge (0x6263D0, backward) of gfx RAM,
 * whichever the A5-0x7EC2 flag selects. It then branches into the object's
 * per-frame body at 0x13729E (already translated as Ea_13729E), which scrolls
 * the strip, blits it and queues the glyph and overlay sprite records.
 *
 *   13724A  subq.w #1,(a4) ; bgt.w $13728E
 *   137250  (a4)=4 ; subi.w #$10FF,$4(a4) ; d0=$4(a4)
 *   13725E  tst.w A5-0x7EC2 ; bne.w $13727C
 *   137266  a0=0x626230 ; d1=0 ; d2=d0 ; (a0)+=d2.w (dbra d1: one pass)
 *   137278  bra.w $13728E
 *   13727C  a0=0x6263D0 ; d1=0 ; d2=d0 ; -(a0)=d2.w (dbra d1: one pass)
 *   13728E  bra.w $13729E
 *
 * A bra (not a bsr): 0x13729E is entered with the caller's return address
 * still on the stack, so it is called without pushing a frame. */
#include "ea_auto.h"

int Ea_13724A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t w, res;

    w = rd16(m, a4);                               /* 0x13724A subq.w #1,(a4) */
    res = (uint16_t)(w - 1u);
    wr16(m, a4, res);
    /* bgt.w $13728E: Z clear and N==V. The only way the word result is
     * positive while V is set is 0x8000 - 1, so exclude it explicitly. */
    if ((int16_t)res > 0 && w != 0x8000u)
        return Ea_13729E(m, r);                    /* 0x13724C bgt.w / 0x13728E */

    wr16(m, a4, 4u);                               /* 0x137250 move.w #$4,(a4) */
    res = (uint16_t)(rd16(m, a4 + 4u) - 0x10FFu);  /* 0x137254 subi.w #$10FF */
    wr16(m, a4 + 4u, res);
    r->d[0] = set_word(r->d[0], res);              /* 0x13725A move.w $4(a4),d0 */

    if (rd16(m, a5 - 0x7EC2u) == 0u) {             /* 0x13725E tst.w/beq */
        uint32_t a0 = 0x00626230u;                 /* 0x137266 lea.l $626230 */
        r->d[1] = set_word(r->d[1], 0u);           /* 0x13726C move.w #$0,d1 */
        r->d[2] = set_word(r->d[2], (uint16_t)r->d[0]); /* 0x137270 move.w d0,d2 */
        wr16(m, a0, (uint16_t)r->d[2]);            /* 0x137272 move.w d2,(a0)+ */
        a0 += 2u;
        r->d[1] = set_word(r->d[1], 0xFFFFu);      /* 0x137274 dbra d1: one pass */
        r->a[0] = a0;                              /* 0x137278 bra.w $13728E */
    } else {
        uint32_t a0 = 0x006263D0u;                 /* 0x13727C lea.l $6263d0 */
        r->d[1] = set_word(r->d[1], 0u);           /* 0x137282 move.w #$0,d1 */
        r->d[2] = set_word(r->d[2], (uint16_t)r->d[0]); /* 0x137286 move.w d0,d2 */
        a0 -= 2u;
        wr16(m, a0, (uint16_t)r->d[2]);            /* 0x137288 move.w d2,-(a0) */
        r->d[1] = set_word(r->d[1], 0xFFFFu);      /* 0x13728A dbra d1: one pass */
        r->a[0] = a0;
    }

    return Ea_13729E(m, r);                        /* 0x13728E bra.w $13729E */
}
