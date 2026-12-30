/* ROM 0x04A38E: append a 16-byte record from stack args (SP+4..SP+20) into A5+0x198 and its header into A5-0x268 if A5+0x998 < 0x80. */
#include "pb_auto.h"

int Pb_04A38E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6;
    uint32_t save_sp;
    uint16_t d0w;

    push_long(m, r, r->a[6]);                   /* 0x04A38E link.w a6, #$0 */
    a6 = r->a[7];
    save_sp = a6 - 16u;
    r->a[7] = save_sp;                          /* 0x04A392 movem.l d0-d1/a0-a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);

    d0w = rd16(m, a5 + 0x0998u);                /* 0x04A39E move.w $998(a5), d0 */
    if ((int16_t)d0w < 0x80) {                  /* 0x04A3A2..0x04A3A6 cmpi.w #$80, d0 ; bge.b $4a3ce */
        uint32_t a0 = a5 - 0x0268u;             /* 0x04A396 lea.l -$268(a5), a0 */
        uint32_t a1 = a5 + 0x0198u;             /* 0x04A39A lea.l $198(a5), a1 */
        uint16_t d1w = d0w;                     /* 0x04A3A8 move.w d0, d1 */
        uint32_t src = a6 + 8u;                 /* 0x04A3BE lea.l $8(a6), a0 */

        d0w = (uint16_t)(d0w << 3);             /* 0x04A3AA lsl.w #$3, d0 */
        a0 += (uint32_t)(int32_t)(int16_t)d0w;  /* 0x04A3AC adda.w d0, a0 */
        d0w = (uint16_t)(d0w << 1);             /* 0x04A3AE lsl.w #$1, d0 */
        a1 += (uint32_t)(int32_t)(int16_t)d0w;  /* 0x04A3B0 adda.w d0, a1 */

        wr32(m, a0 + 4u, a1);                   /* 0x04A3B2 move.l a1, $4(a0) */
        wr16(m, a0, rd16(m, a6 + 0x16u));       /* 0x04A3B6 move.w $16(a6), (a0) */
        wr16(m, a0 + 2u, d1w);                  /* 0x04A3BA move.w d1, $2(a0) */

        wr32(m, a1 + 0u, rd32(m, src + 0u));    /* 0x04A3C2 move.l (a0)+, (a1)+ */
        wr32(m, a1 + 4u, rd32(m, src + 4u));    /* 0x04A3C4 move.l (a0)+, (a1)+ */
        wr32(m, a1 + 8u, rd32(m, src + 8u));    /* 0x04A3C6 move.l (a0)+, (a1)+ */
        wr32(m, a1 + 12u, rd32(m, src + 12u));  /* 0x04A3C8 move.l (a0)+, (a1)+ */
        wr16(m, a5 + 0x0998u, (uint16_t)(rd16(m, a5 + 0x0998u) + 1u)); /* 0x04A3CA addq.w #$1, $998(a5) */
    }

    r->d[0] = rd32(m, save_sp + 0u);            /* 0x04A3CE movem.l (a7)+, d0-d1/a0-a1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[1] = rd32(m, save_sp + 12u);
    r->a[7] = a6;                               /* 0x04A3D2 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 8u;                              /* unlk +4, rts +4 */
    return 0;
}
