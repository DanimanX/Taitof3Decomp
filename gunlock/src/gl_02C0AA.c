/* ROM 0x02C0AA: queue a 0x3247C entry into layer-3 list at A5+0x31B2 */
#include "gl_auto.h"

int Gl_02C0AA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = rd32(m, a5 + 0x31B2u);                /* 0x02C0AA movea.l $31b2(a5), a1 */
    uint8_t b;

    r->a[1] = a1;
    if (a1 >= 0x0040B6B8u) {                            /* 0x02C0AE cmpa.l #$40b6b8, a1 ; bcc.w $2c0dc */
        r->a[7] += 4u;                                  /* 0x02C0DC rts */
        return 0;
    }

    wr16(m, a5 + 0x31B6u,
         (uint16_t)(rd16(m, a5 + 0x31B6u) + 1u));       /* 0x02C0B8 addq.w #$1, $31b6(a5) */
    wr16(m, a1, 0u);                                    /* 0x02C0BC clr.w (a1)+ */
    a1 += 2u;
    b = rd8(m, 0x0002EE74u + (int32_t)(int16_t)(uint16_t)r->d[7]);
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | b;              /* 0x02C0BE move.b $2db4(pc,d7.w), d4 */
    wr16(m, a1, (uint16_t)r->d[4]);                     /* 0x02C0C4 move.w d4, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]);                     /* 0x02C0C6 move.w d3, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]);                     /* 0x02C0C8 move.w d0, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[1]);                     /* 0x02C0CA move.w d1, (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                     /* 0x02C0CC move.w d5, (a1)+ */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                               /* 0x02C0CE move.l a0, (a1)+ */
    a1 += 4u;
    wr32(m, a1, 0x0003247Cu);                           /* 0x02C0D0 move.l #$3247c, (a1)+ */
    a1 += 4u;
    r->a[1] = a1;
    wr32(m, a5 + 0x31B2u, a1);                          /* 0x02C0D6 move.l a1, $31b2(a5) */
    r->a[7] += 4u;                                      /* 0x02C0DA rts */
    return 0;
}
