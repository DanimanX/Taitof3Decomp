/* ROM 0x0C60C8: commit the next scrolling stage segment once a frame asked for
 * it. A5+0x1BC2 is a one-shot "step" flag raised by the stage scripts
 * (0x0C37CA / 0x0C854E / 0x0C8BEE / 0x0C9418 / 0x0C9676):
 *
 *   0C60C8  tst.w $1bc2(a5) ; beq -> 0x0C60F8 rts   (no step this frame)
 *   0C60CE  clr.w $1bc2(a5)                         (consume the request)
 *   0C60D2  addq.w #1,$1c02(a5)                     (segment counter)
 *   0C60D6  d0 = $1c04(a5) ; lsr.w #1               (halve the spawn threshold)
 *   0C60DC  $1c04(a5) = d0
 *   0C60E0  a0 = $1bb4(a5)                          (cursor into the ROM list
 *   0C60E4  $1c06(a5) = (a0)+                        at 0x0C5CA0: one long per
 *   0C60E8  $1bb4(a5) = a0                            segment, e.g. 0x00A80150)
 *   0C60EC  $1c14(a5) = 0xFFFF                      (re-arm the scroll compare)
 *   0C60F2  jsr $0BE0E8                             (spool the queued spawn nodes)
 *   0C60F8  rts
 *
 * 0x1C06 is the target the scroll ramp climbs to (cmp.w $1c06(a5) at 0x0C6112 /
 * 0x0C6124); 0x1C04 is the threshold 0x0BE0E8 compares each node's +0x0C word
 * against before handing the node to the 0x0CD666 pool allocator. Only D0 and
 * A0 are written on top of the callee's own effects; SP pops the return. */
#include "ea_auto.h"

int Ea_0C60C8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint16_t d0;

    if (rd16(m, a5 + 0x1BC2u) == 0u)               /* 0x0C60C8 tst.w ; beq */
        goto done;

    wr16(m, a5 + 0x1BC2u, 0u);                     /* 0x0C60CE clr.w */
    wr16(m, a5 + 0x1C02u,                          /* 0x0C60D2 addq.w #1 */
         (uint16_t)(rd16(m, a5 + 0x1C02u) + 1u));

    d0 = (uint16_t)(rd16(m, a5 + 0x1C04u) >> 1);   /* 0x0C60D6 move.w ; lsr.w #1 */
    r->d[0] = set_word(r->d[0], d0);
    wr16(m, a5 + 0x1C04u, d0);                     /* 0x0C60DC move.w */

    a0 = rd32(m, a5 + 0x1BB4u);                    /* 0x0C60E0 movea.l $1bb4(a5),a0 */
    wr32(m, a5 + 0x1C06u, rd32(m, a0));            /* 0x0C60E4 move.l (a0)+,$1c06(a5) */
    a0 += 4u;
    r->a[0] = a0;
    wr32(m, a5 + 0x1BB4u, a0);                     /* 0x0C60E8 move.l a0,$1bb4(a5) */
    wr16(m, a5 + 0x1C14u, 0xFFFFu);                /* 0x0C60EC move.w #$ffff */

    push_long(m, r, 0x0C60F8u);                    /* 0x0C60F2 jsr $be0e8.l */
    Ea_0BE0E8(m, r);                               /* (pops that return itself) */

done:
    r->a[7] += 4u;                                 /* 0x0C60F8 rts */
    return 0;
}
