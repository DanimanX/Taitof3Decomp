/* ROM 0x08CB44: initialize palette cycling state at A5+0x2F60..0x2F98 and copy
 * palette longwords to A5+0x2EE0 when (A0).w < 0. */
#include "pb_auto.h"

int Pb_08CB44(const f3mem_t *m, f3regs_t *r)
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

    hdr = (int16_t)rd16(m, a0);                     /* 0x08CB48..0x08CB4A tst.w (a0) ; smi.b $2f98(a5) */
    wr8(m, a5 + 0x2F98u, (hdr < 0) ? 0xFFu : 0x00u);
    if (hdr < 0) {                                  /* 0x08CB4E bpl.b $8cba0 */
        uint16_t count, speed, idx;
        uint32_t a1, a2, a3, d0, d1;

        a0 += 2u;                                   /* 0x08CB50 addq.w #$2,a0 */
        count = rd16(m, a0);                        /* 0x08CB52 move.w (a0)+,d0 */
        a0 += 2u;
        wr16(m, a5 + 0x2F64u, count);               /* 0x08CB54 move.w d0,$2f64(a5) */
        wr16(m, a5 + 0x2F6Cu, count);               /* 0x08CB58 move.w d0,$2f6c(a5) */

        speed = (uint16_t)(rd16(m, a0) - 1u);       /* 0x08CB5C..0x08CB5E move.w (a0)+,d0 ; subq.w #$1,d0 */
        a0 += 2u;
        wr16(m, a5 + 0x2F6Au, speed);               /* 0x08CB60 move.w d0,$2f6a(a5) */
        wr16(m, a5 + 0x2F66u, 0u);                  /* 0x08CB64 clr.w $2f66(a5) */
        wr16(m, a5 + 0x2F68u, rd16(m, a5 + 0x2F6Cu)); /* 0x08CB68 move.w $2f6c(a5),$2f68(a5) */

        a1 = rd32(m, a0);                           /* 0x08CB6E movea.l (a0)+,a1 */
        a0 += 4u;
        idx = (uint16_t)(rd16(m, a0) << 2);         /* 0x08CB70..0x08CB72 move.w (a0)+,d0 ; lsl.w #$2,d0 */
        a0 += 2u;
        a1 += (uint32_t)(int32_t)(int16_t)idx;      /* 0x08CB74 adda.w d0,a1 */

        d0 = rd16(m, a0);                           /* 0x08CB76..0x08CB7A */
        a0 += 2u;
        d1 = rd16(m, a0);                           /* 0x08CB7C */
        a0 += 2u;
        d0 = ((d0 << 4) + d1) << 2;                 /* 0x08CB7E..0x08CB82 */
        wr32(m, a5 + 0x2F60u, d0);                  /* 0x08CB84 move.l d0,$2f60(a5) */

        a2 = a5 + 0x2EE0u;                          /* 0x08CB88 lea.l $2ee0(a5),a2 */
        for (uint16_t outer = 1u; ; outer--) {      /* 0x08CB8C..0x08CB9C */
            uint16_t inner = (uint16_t)(rd16(m, a5 + 0x2F64u) - 1u);
            a3 = a1;                                /* 0x08CB8E movea.l a1,a3 */
            for (;;) {                              /* 0x08CB96..0x08CB98 */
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

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08CBA0 movem.l (a7)+,d0-d1/a1-a3 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[1] = rd32(m, save_sp + 8u);
    r->a[2] = rd32(m, save_sp + 12u);
    r->a[3] = rd32(m, save_sp + 16u);
    r->a[7] = sp + 4u;                              /* 0x08CBA4 rts */
    return 0;
}
