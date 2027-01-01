/* ROM 0x0557C4: cycle D7+1 palette-animation descriptors at A4 (stride 0x0E) and enqueue via unrelocated 0x002E7E (mid-0x002E5C); captured segment-by-segment. */
#include "pb_auto.h"

int Pb_0557C4(const f3mem_t *m, f3regs_t *r)
{
    int seg = 1;
    int rc;

    switch (r->pc) {
    case 0x000557C4u:
        break;
    case 0x000557F8u:
        goto L_0557F8;
    default:
        seg = 0;
        break;
    }

    for (;;) {
        int16_t timer = (int16_t)(rd16(m, r->a[4] + 2u) - 1u); /* 0x0557C4 subq.w #$1, $2(a4) */
        wr16(m, r->a[4] + 2u, (uint16_t)timer);

        if (timer <= 0) {                           /* 0x0557C8 bgt.b $557fc */
            uint16_t d0w;
            uint32_t a0;

            wr16(m, r->a[4] + 2u, rd16(m, r->a[4])); /* 0x0557CA move.w (a4), $2(a4) */
            d0w = rd16(m, r->a[4] + 6u);            /* 0x0557CE move.w $6(a4), d0 */
            d0w = (uint16_t)(d0w + 1u);             /* 0x0557D2 addq.w #$1, d0 */
            if ((int16_t)d0w >= (int16_t)rd16(m, r->a[4] + 4u)) { /* 0x0557D4 cmp.w $4(a4), d0 ; 0x0557D8 blt.b $557dc */
                d0w = 0u;                           /* 0x0557DA clr.w d0 */
            }
            wr16(m, r->a[4] + 6u, d0w);             /* 0x0557DC move.w d0, $6(a4) */
            r->d[0] = set_word(r->d[0], d0w);

            a0 = rd32(m, r->a[4] + 0xAu);           /* 0x0557E0 movea.l $a(a4), a0 */
            a0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d0w * 4u); /* 0x0557E4 movea.l (a0, d0.w * 4), a0 */
            r->a[0] = a0;

            push_word(m, r, 0x0010u);               /* 0x0557E8 move.w #$10, -(a7) */
            push_word(m, r, rd16(m, r->a[4] + 8u)); /* 0x0557EC move.w $8(a4), -(a7) */
            push_long(m, r, a0);                    /* 0x0557F0 move.l a0, -(a7) */
            push_long(m, r, 0x000557F8u);           /* 0x0557F2 jsr $2e7e.l */
            if (seg) {
                r->pc = 0x00002E7Eu;
                return 0;
            }
            if ((rc = Pb_002E7E(m, r)) < 0) {
                return rc;
            }
L_0557F8:
            r->a[7] += 8u;                          /* 0x0557F8 lea.l $8(a7), a7 */
        }

        r->a[4] += 0x0Eu;                           /* 0x0557FC lea.l $e(a4), a4 */
        {
            uint16_t d7w = (uint16_t)r->d[7];
            if (d7w == 0u) {                        /* 0x055800 dbra d7, $557c4 */
                r->d[7] = set_word(r->d[7], 0xFFFFu);
                break;
            }
            r->d[7] = set_word(r->d[7], (uint16_t)(d7w - 1u));
        }
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x055804 movem.l (a7)+, d0/d7/a0/a4 */
    r->d[7] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[4] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;

    if (seg) {
        r->pc = rd32(m, r->a[7]);
    }
    r->a[7] += 4u;                                  /* 0x055808 rts */
    return 0;
}
