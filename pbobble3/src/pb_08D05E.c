/* ROM 0x08D05E: advance scrolling tilemap phase A5+0x2F76/0x2F7A by step
 * A5+0x2F72, wrap and draw next column strip to layer 3 via Pb_0053A0 when
 * A5+0x2F7A underflows, and mirror A5+0x2F76 to A5-0x640. */
#include "pb_auto.h"

int Pb_08D05E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 16u;
    uint32_t step, accum;

    r->a[7] = save_sp;                              /* 0x08D05E movem.l d0-d2/a0,-(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[0]);

    step = rd32(m, a5 + 0x2F72u);                   /* 0x08D062 move.l $2f72(a5),d0 */
    wr32(m, a5 + 0x2F76u, rd32(m, a5 + 0x2F76u) + step); /* 0x08D066 add.l d0,$2f76(a5) */
    accum = rd32(m, a5 + 0x2F7Au) - step;           /* 0x08D06A sub.l d0,$2f7a(a5) */
    wr32(m, a5 + 0x2F7Au, accum);

    if ((int32_t)accum < 0) {                       /* 0x08D06E bpl.w $8d0ce */
        uint16_t col, idx;
        uint32_t a0, dst;

        wr32(m, a5 + 0x2F7Au, accum + 0x00100000u); /* 0x08D072 addi.l #$100000,$2f7a(a5) */
        wr16(m, a5 + 0x2F84u, (uint16_t)(rd16(m, a5 + 0x2F84u) + 1u)); /* 0x08D07A addq.w #$1,$2f84(a5) */
        col = (uint16_t)(rd16(m, a5 + 0x2F84u) & 0x1Fu); /* 0x08D07E..0x08D082 */
        idx = rd16(m, a5 + 0x2F82u);                /* 0x08D088 move.w $2f82(a5),d2 */
        a0 = rd32(m, a5 + 0x2F7Eu);                 /* 0x08D08C movea.l $2f7e(a5),a0 */

        r->d[0] = set_word(step, col);
        r->d[1] = 0u;                               /* 0x08D086 moveq #$0,d1 */
        r->d[2] = set_word(r->d[2], idx);
        r->a[0] = a0;

        r->a[7] -= 8u;                              /* 0x08D090 movem.l d0-d1,-(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);

        push_word(m, r, 0u);                        /* 0x08D094 clr.w -(a7) */
        push_word(m, r, 0u);                        /* 0x08D096 clr.w -(a7) */
        push_word(m, r, 0u);                        /* 0x08D098 clr.w -(a7) */
        push_word(m, r, rd16(m, a5 + 0x2F86u));     /* 0x08D09A move.w $2f86(a5),-(a7) */

        dst = 0x00613000u + (uint32_t)(int32_t)(int16_t)((int16_t)col << 2); /* 0x08D09E..0x08D0A6 */
        push_long(m, r, dst);                       /* 0x08D0AC move.l d0,-(a7) */
        push_long(m, r, rd32(m, a0 + (uint32_t)((int32_t)(int16_t)idx * 4))); /* 0x08D0AE */

        r->d[0] = dst;
        push_long(m, r, 0x08D0B8u);                 /* 0x08D0B2 jsr $53a0.l */
        if (Pb_0053A0(m, r) < 0) {
            return -1;
        }
        r->a[7] += 16u;                             /* 0x08D0B8 lea.l $10(a7),a7 */

        r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x08D0BC movem.l (a7)+,d0-d1 */
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;

        idx = (uint16_t)(idx + 1u);                 /* 0x08D0C0 addq.w #$1,d2 */
        if ((int16_t)idx >= 0x15) {                 /* 0x08D0C2..0x08D0C6 cmpi.w #$15,d2 ; blt.b */
            idx = 0u;                               /* 0x08D0C8 moveq #$0,d2 */
        }
        wr16(m, a5 + 0x2F82u, idx);                 /* 0x08D0CA move.w d2,$2f82(a5) */
    }

    wr32(m, a5 - 0x0640u, rd32(m, a5 + 0x2F76u));   /* 0x08D0CE move.l $2f76(a5),-$640(a5) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08D0D4 movem.l (a7)+,d0-d2/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[7] = sp + 4u;                              /* 0x08D0D8 rts */
    return 0;
}
