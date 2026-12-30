/* ROM 0x08CC2A: look up a palette setup table from A0 using A5+0x2FD0,
 * A5+0x305C, A5+0x2FE4, D1.w, D0.w, initialize palette cycling (0x08CB44),
 * and enqueue palette transfers via Pb_08AB8C. */
#include "pb_auto.h"

/* ROM 0x08CB44: initialize palette cycling state at A5+0x2F60..0x2F98 when
 * (A0).w < 0. */
static int sub_08CB44(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 20u;
    uint32_t a0 = r->a[0];
    int16_t hdr;

    r->a[7] = save_sp;                              /* 0x08CB44 movem.l d0-d1/a1-a3,-(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[1]);
    wr32(m, save_sp + 12u, r->a[2]);
    wr32(m, save_sp + 16u, r->a[3]);

    hdr = (int16_t)rd16(m, a0);                     /* 0x08CB48..0x08CB4A */
    wr8(m, a5 + 0x2F98u, (hdr < 0) ? 0xFFu : 0x00u);
    if (hdr < 0) {                                  /* 0x08CB4E bpl.b $8cba0 */
        uint16_t count, speed, idx;
        uint32_t a1, a2, a3, d0, d1;

        a0 += 2u;                                   /* 0x08CB50 */
        count = rd16(m, a0);                        /* 0x08CB52 */
        a0 += 2u;
        wr16(m, a5 + 0x2F64u, count);               /* 0x08CB54 */
        wr16(m, a5 + 0x2F6Cu, count);               /* 0x08CB58 */

        speed = (uint16_t)(rd16(m, a0) - 1u);       /* 0x08CB5C..0x08CB5E */
        a0 += 2u;
        wr16(m, a5 + 0x2F6Au, speed);               /* 0x08CB60 */
        wr16(m, a5 + 0x2F66u, 0u);                  /* 0x08CB64 */
        wr16(m, a5 + 0x2F68u, rd16(m, a5 + 0x2F6Cu)); /* 0x08CB68 */

        a1 = rd32(m, a0);                           /* 0x08CB6E */
        a0 += 4u;
        idx = (uint16_t)(rd16(m, a0) << 2);         /* 0x08CB70..0x08CB72 */
        a0 += 2u;
        a1 += (uint32_t)(int32_t)(int16_t)idx;      /* 0x08CB74 */

        d0 = rd16(m, a0);                           /* 0x08CB76..0x08CB7A */
        a0 += 2u;
        d1 = rd16(m, a0);                           /* 0x08CB7C */
        a0 += 2u;
        d0 = ((d0 << 4) + d1) << 2;                 /* 0x08CB7E..0x08CB82 */
        wr32(m, a5 + 0x2F60u, d0);                  /* 0x08CB84 */

        a2 = a5 + 0x2EE0u;                          /* 0x08CB88 */
        for (uint16_t outer = 1u; ; outer--) {      /* 0x08CB8C..0x08CB9C */
            uint16_t inner = (uint16_t)(rd16(m, a5 + 0x2F64u) - 1u);
            a3 = a1;
            for (;;) {
                wr32(m, a2, rd32(m, a3));
                a3 += 4u;
                a2 += 4u;
                if (inner == 0u) {
                    break;
                }
                inner--;
            }
            if (outer == 0u) {
                break;
            }
        }
        r->a[0] = a0;
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08CBA0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[1] = rd32(m, save_sp + 8u);
    r->a[2] = rd32(m, save_sp + 12u);
    r->a[3] = rd32(m, save_sp + 16u);
    r->a[7] = sp + 4u;                              /* 0x08CBA4 rts */
    return 0;
}

int Pb_08CC2A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 12u;
    uint32_t a0 = r->a[0];
    uint32_t d0 = r->d[0], d1 = r->d[1], d3;

    r->a[7] = save_sp;                              /* 0x08CC2A movem.l d0-d1/a0,-(a7) */
    wr32(m, save_sp + 0u, d0);
    wr32(m, save_sp + 4u, d1);
    wr32(m, save_sp + 8u, a0);

    push_long(m, r, r->d[3]);                       /* 0x08CC2E movem.l d3,-(a7) */
    d3 = (rd8(m, a5 + 0x2FD0u) != 0u) ? 4u : 0u;    /* 0x08CC32..0x08CC3A */
    a0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d3); /* 0x08CC3C movea.l (a0,d3.w),a0 */
    d3 = rd16(m, a5 + 0x305Cu);                     /* 0x08CC40 move.w $305c(a5),d3 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d3 * 4)); /* 0x08CC44 movea.l (a0,d3.w*4),a0 */
    r->d[3] = rd32(m, r->a[7]);                     /* 0x08CC48 movem.l (a7)+,d3 */
    r->a[7] += 4u;

    if (rd8(m, a5 + 0x2FE4u) != 0u) {               /* 0x08CC4C..0x08CC50 tst.b $2fe4(a5) ; beq.b */
        d0 = 0xFFFFFFFFu;                           /* 0x08CC52 moveq #$ff,d0 */
        d1 = 3u;                                    /* 0x08CC54 moveq #$3,d1 */
    }
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d1 * 4)); /* 0x08CC56 movea.l (a0,d1.w*4),a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 4)); /* 0x08CC5A movea.l (a0,d0.w*4),a0 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    push_long(m, r, 0x08CC62u);                     /* 0x08CC5E bsr.w $8cb44 */
    sub_08CB44(m, r);

    push_long(m, r, 0x08CC68u);                     /* 0x08CC62 jsr $8ab8c.l */
    if (Pb_08AB8C(m, r) < 0) {
        return -1;
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08CC68 movem.l (a7)+,d0-d1/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[7] = sp + 4u;                              /* 0x08CC6C rts */
    return 0;
}
