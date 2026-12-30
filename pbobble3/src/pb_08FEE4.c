/* ROM 0x08FEE4: draw null-terminated list of text strings (A0) to tilemap 0x61C000 starting at (D6, D7) stepping D7 by 2. */
#include "pb_auto.h"

int Pb_08FEE4(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    for (;;) {
        uint32_t d0 = rd32(m, r->a[0]);             /* 0x08FEE4 move.l (a0)+,d0 */
        uint16_t d6w, d7w;
        uint32_t dst;

        r->a[0] += 4u;
        r->d[0] = d0;
        if (d0 == 0u) {                             /* 0x08FEE6 beq.b $8ff1c */
            break;
        }

        push_long(m, r, r->d[7]);                   /* 0x08FEE8 movem.l d6-d7,-(a7) */
        push_long(m, r, r->d[6]);
        push_long(m, r, r->d[7]);                   /* 0x08FEEC movem.l d6-d7,-(a7) */
        push_long(m, r, r->d[6]);
        push_word(m, r, 0x0008u);                   /* 0x08FEF0 move.w #$8,-(a7) */

        d7w = (uint16_t)((r->d[7] & 0xFFFFu) << 7); /* 0x08FEF4 lsl.w #$7,d7 */
        d6w = (uint16_t)((r->d[6] & 0xFFFFu) * 2u); /* 0x08FEF6 add.w d6,d6 */
        d6w = (uint16_t)(d6w + d7w);                /* 0x08FEF8 add.w d7,d6 */
        dst = (uint32_t)(int32_t)(int16_t)d6w + 0x0061C000u; /* 0x08FEFA..0x08FEFC ext.l d6 ; addi.l #$61c000,d6 */
        r->d[6] = dst;
        r->d[7] = set_word(r->d[7], d7w);

        push_long(m, r, dst);                       /* 0x08FF02 move.l d6,-(a7) */
        push_long(m, r, d0);                        /* 0x08FF04 move.l d0,-(a7) */
        push_long(m, r, 0x0008FF0Cu);               /* 0x08FF06 jsr $5688.l */
        if ((rc = Pb_005688(m, r)) < 0) return rc;
        r->a[7] += 10u;                             /* 0x08FF0C lea.l $a(a7),a7 */

        r->d[6] = rd32(m, r->a[7]);                 /* 0x08FF10 movem.l (a7)+,d6-d7 */
        r->d[7] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        r->d[6] = rd32(m, r->a[7]);                 /* 0x08FF14 movem.l (a7)+,d6-d7 */
        r->d[7] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;

        r->d[7] = set_word(r->d[7], (uint16_t)((r->d[7] & 0xFFFFu) + 2u)); /* 0x08FF18 addq.w #$2,d7 */
    }
    r->a[7] += 4u;                                  /* 0x08FF1C rts */
    return 0;
}
