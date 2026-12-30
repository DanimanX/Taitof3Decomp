/* ROM 0x08CBA6: per-frame palette cycle tick; when frame counter A5-0x622
 * changes and cycling is enabled (A5+0x2F98), advance index and enqueue
 * palette transfer via Pb_002DC2. */
#include "pb_auto.h"

int Pb_08CBA6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 12u;
    uint16_t d0;

    r->a[7] = save_sp;                              /* 0x08CBA6 movem.l d0-d1/a0,-(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[0]);

    d0 = rd16(m, a5 - 0x0622u);                     /* 0x08CBAA move.w -$622(a5),d0 */
    if (d0 != rd16(m, a5 + 0x2F6Eu)) {              /* 0x08CBAE..0x08CBB2 cmp.w $2f6e(a5),d0 ; beq.b $8cbfc */
        wr16(m, a5 + 0x2F6Eu, d0);                  /* 0x08CBB4 move.w d0,$2f6e(a5) */
        if (rd8(m, a5 + 0x2F98u) != 0u) {           /* 0x08CBB8..0x08CBBC tst.b $2f98(a5) ; beq.w $8cbfc */
            uint16_t timer = (uint16_t)(rd16(m, a5 + 0x2F66u) - 1u);
            wr16(m, a5 + 0x2F66u, timer);           /* 0x08CBC0 subq.w #$1,$2f66(a5) */
            if ((int16_t)timer < 0) {               /* 0x08CBC4 bpl.b $8cbfc */
                uint32_t a0;
                wr16(m, a5 + 0x2F66u, rd16(m, a5 + 0x2F6Au)); /* 0x08CBC6 */
                d0 = (uint16_t)(rd16(m, a5 + 0x2F68u) + 1u); /* 0x08CBCC..0x08CBD0 */
                if ((int16_t)d0 >= (int16_t)rd16(m, a5 + 0x2F6Cu)) { /* 0x08CBD2..0x08CBD6 */
                    d0 = 0u;                        /* 0x08CBD8 clr.w d0 */
                }
                wr16(m, a5 + 0x2F68u, d0);          /* 0x08CBDA move.w d0,$2f68(a5) */
                d0 = (uint16_t)(d0 << 2);           /* 0x08CBE2 lsl.w #$2,d0 */
                r->d[0] = set_word(r->d[0], d0);
                a0 = (a5 + 0x2EE0u) + (uint32_t)(int32_t)(int16_t)d0; /* 0x08CBDE..0x08CBE4 */
                r->a[0] = a0;

                push_word(m, r, rd16(m, a5 + 0x2F64u)); /* 0x08CBE6 move.w $2f64(a5),-(a7) */
                push_word(m, r, 0u);                /* 0x08CBEA clr.w -(a7) */
                push_long(m, r, rd32(m, a5 + 0x2F60u)); /* 0x08CBEC move.l $2f60(a5),-(a7) */
                push_long(m, r, a0);                /* 0x08CBF0 move.l a0,-(a7) */
                push_long(m, r, 0x08CBF8u);         /* 0x08CBF2 jsr $2dc2.l */
                if (Pb_002DC2(m, r) < 0) {
                    return -1;
                }
                r->a[7] += 12u;                     /* 0x08CBF8 lea.l $c(a7),a7 */
            }
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08CBFC movem.l (a7)+,d0-d1/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[7] = sp + 4u;                              /* 0x08CC00 rts */
    return 0;
}
