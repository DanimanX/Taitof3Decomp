/* ROM 0x002A1C: step palette fade bytes at (A3) toward target at A3+0xC0 and queue 0x002EF4 copy via 0x002D8A. */
#include "kk_auto.h"

int Kk_002A1C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)(r->d[0] & 0xFFFFu);
    uint16_t d2w = (uint16_t)(r->d[2] & 0xFFFFu);
    uint16_t d3w;

    d0w = (uint16_t)(d0w + d0w);                                   /* 0x002A1C add.w d0,d0 */
    d2w = (uint16_t)(d2w + d0w);                                   /* 0x002A1E add.w d0,d2 */
    d2w = (uint16_t)(d2w + 2u);                                    /* 0x002A20 addq.w #$2,d2 */
    r->d[3] = rd8(m, r->a[2] + 0x0Bu);                             /* 0x002A22 moveq #$0,d3 ; 0x002A24 move.b $b(a2),d3 */
    d3w = (uint16_t)(r->d[3] & 0xFFFFu);
    r->d[7] = 0u;                                                  /* 0x002A28 moveq #$0,d7 */

    for (;;) {
        uint16_t cur = rd8(m, r->a[3]);                            /* 0x002A2A..0x002A2C */
        uint16_t tgt = rd8(m, r->a[3] + 0xC0u);                    /* 0x002A2E..0x002A30 */
        uint16_t diff = (uint16_t)(cur - tgt);                     /* 0x002A34 sub.w d1,d0 */

        r->d[0] = diff;
        r->d[1] = tgt;
        if (diff == 0u) {                                          /* 0x002A36 bne.b $2a40 */
            r->a[3] += 1u;                                         /* 0x002A38 addq.w #$1,a3 */
        } else {
            uint16_t absd = ((int16_t)diff < 0) ? (uint16_t)(0u - diff) : diff; /* 0x002A40..0x002A44 */
            r->d[4] = (r->d[4] & 0xFFFF0000u) | absd;
            if (absd <= d3w) {                                     /* 0x002A46 cmp.w d3,d4 ; 0x002A48 bhi.b $2a4e */
                wr8(m, r->a[3], (uint8_t)tgt);                     /* 0x002A4A move.b d1,(a3)+ */
                r->a[3] += 1u;
            } else {
                uint16_t step = ((int16_t)diff < 0) ? d3w : (uint16_t)(0u - d3w); /* 0x002A4E..0x002A54 */
                r->d[1] = step;
                wr8(m, r->a[3], (uint8_t)(rd8(m, r->a[3]) + (step & 0xFFu))); /* 0x002A56 add.b d1,(a3)+ */
                r->a[3] += 1u;
            }
            r->d[7] = (r->d[7] & 0xFFFFFF00u) | 0xFFu;             /* 0x002A58 st.b d7 */
        }
        d2w = (uint16_t)(d2w - 1u);                                /* 0x002A3A / 0x002A5A dbra d2,$2a2a */
        if (d2w == 0xFFFFu) {
            break;
        }
    }
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0xFFFFu;

    wr8(m, r->a[2] + 0x18u, (uint8_t)(r->d[7] & 0xFFu));           /* 0x002A5E move.b d7,$18(a2) */
    wr32(m, r->a[2], 0x00002A68u);                                 /* 0x002A62 move.l #$2a68,(a2) */
    r->d[0] = rd16(m, r->a[2] + 8u);                               /* 0x002A68..0x002A6A */
    r->a[0] = r->a[2] + 0x1Au;                                     /* 0x002A6E lea.l $1a(a2),a0 */
    r->a[1] = rd32(m, r->a[2] + 0x0Eu);                            /* 0x002A72 movea.l $e(a2),a1 */

    push_long(m, r, 0x00002A7Au);                                  /* 0x002A76 jsr $2d8a.w */
    (void)Kk_002D8A(m, r);                                         /* 0 = queued, 1 = queue full; D1.w says the same */
    return Kk_002A7A(m, r);                                        /* 0x002A7A beq.b $2a8a: note the slot, or count the delay down */
}
