/* ROM 0x04C8BC: initialize palette-cycle descriptor at A5+0x2E6C..0x2F24 from struct (A0), or disable if (A0).w >= 0. */
#include "pb_auto.h"

int Pb_04C8BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 20u;
    uint32_t a0 = r->a[0];
    int16_t flag;

    r->a[7] = save_sp;                              /* 0x04C8BC movem.l d0-d1/a1-a3, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[1]);
    wr32(m, save_sp + 12u, r->a[2]);
    wr32(m, save_sp + 16u, r->a[3]);

    flag = (int16_t)rd16(m, a0);                    /* 0x04C8C0 tst.w (a0) */
    wr8(m, a5 + 0x2F24u, (flag < 0) ? 0xFFu : 0x00u); /* 0x04C8C2 smi.b $2f24(a5) */
    if (flag < 0) {                                 /* 0x04C8C6 bpl.b $4c918 */
        uint16_t count, delay, off, hi, lo;
        uint32_t a1, a2, d0l, d1l;
        uint16_t i, j;

        a0 += 2u;                                   /* 0x04C8C8 addq.w #$2, a0 */
        count = rd16(m, a0);                        /* 0x04C8CA move.w (a0)+, d0 */
        a0 += 2u;
        wr16(m, a5 + 0x2EF0u, count);               /* 0x04C8CC move.w d0, $2ef0(a5) */
        wr16(m, a5 + 0x2EF8u, count);               /* 0x04C8D0 move.w d0, $2ef8(a5) */

        delay = (uint16_t)(rd16(m, a0) - 1u);       /* 0x04C8D4..0x04C8D6 move.w (a0)+, d0 ; subq.w #$1, d0 */
        a0 += 2u;
        wr16(m, a5 + 0x2EF6u, delay);               /* 0x04C8D8 move.w d0, $2ef6(a5) */
        wr16(m, a5 + 0x2EF2u, 0u);                  /* 0x04C8DC clr.w $2ef2(a5) */
        wr16(m, a5 + 0x2EF4u, rd16(m, a5 + 0x2EF8u)); /* 0x04C8E0 move.w $2ef8(a5), $2ef4(a5) */

        a1 = rd32(m, a0);                           /* 0x04C8E6 movea.l (a0)+, a1 */
        a0 += 4u;
        off = (uint16_t)(rd16(m, a0) << 2);         /* 0x04C8E8..0x04C8EA move.w (a0)+, d0 ; lsl.w #$2, d0 */
        a0 += 2u;
        a1 += (uint32_t)(int32_t)(int16_t)off;      /* 0x04C8EC adda.w d0, a1 */

        hi = rd16(m, a0);                           /* 0x04C8F2 move.w (a0)+, d0 */
        a0 += 2u;
        lo = rd16(m, a0);                           /* 0x04C8F4 move.w (a0)+, d1 */
        a0 += 2u;
        d0l = (uint32_t)hi << 4;                    /* 0x04C8F6 lsl.l #$4, d0 */
        d1l = (uint32_t)lo;
        d0l = (d0l + d1l) << 2;                     /* 0x04C8F8..0x04C8FA add.l d1, d0 ; lsl.l #$2, d0 */
        wr32(m, a5 + 0x2EECu, d0l);                 /* 0x04C8FC move.l d0, $2eec(a5) */

        a2 = a5 + 0x2E6Cu;                          /* 0x04C900 lea.l $2e6c(a5), a2 */
        count = rd16(m, a5 + 0x2EF0u);
        for (i = 0u; i < 2u; i++) {                 /* 0x04C904..0x04C914 */
            uint32_t a3 = a1;                       /* 0x04C906 movea.l a1, a3 */
            uint16_t cnt = (uint16_t)(count - 1u);  /* 0x04C908..0x04C90C */
            for (j = 0u; ; j++) {
                wr32(m, a2, rd32(m, a3));           /* 0x04C90E move.l (a3)+, (a2)+ */
                a3 += 4u;
                a2 += 4u;
                if (cnt == 0u) {
                    break;
                }
                cnt--;
            }
        }
        r->a[0] = a0;
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x04C918 movem.l (a7)+, d0-d1/a1-a3 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[1] = rd32(m, save_sp + 8u);
    r->a[2] = rd32(m, save_sp + 12u);
    r->a[3] = rd32(m, save_sp + 16u);
    r->a[7] = sp + 4u;                              /* 0x04C91C rts */
    return 0;
}
