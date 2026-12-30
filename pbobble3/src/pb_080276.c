/* ROM 0x080276: copy 16 words from arg1 (12(A6)) + ((arg2 & 0xFF) << 5) to 0x630000 + (((arg0 & 0x7E) << 9) | ((arg0 & 0xF80) >> 2)). */
#include "pb_auto.h"

int Pb_080276(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t save_sp = a6_frame - 16u;
    uint32_t a0, a1, d0, d1;
    uint16_t cnt;

    wr32(m, a6_frame, r->a[6]);                     /* 0x080276 link.w a6, #$0 */
    r->a[7] = save_sp;                              /* 0x08027A movem.l d0-d1/a0-a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);

    a0 = rd32(m, a6_frame + 8u);                    /* 0x08027E movea.l $8(a6), a0 */
    a1 = rd32(m, a6_frame + 12u);                   /* 0x080282 movea.l $c(a6), a1 */
    cnt = (uint16_t)(rd16(m, a6_frame + 16u) & 0x00FFu); /* 0x080286..0x08028A move.w $10(a6), d0 ; andi.w #$ff, d0 */
    cnt = (uint16_t)(cnt << 5);                     /* 0x08028E asl.w #$5, d0 */
    a1 += (uint32_t)(int32_t)(int16_t)cnt;          /* 0x080290 adda.w d0, a1 */

    d0 = a0 & 0x0000007Eu;                          /* 0x080292..0x080294 move.l a0, d0 ; andi.l #$7e, d0 */
    d0 = (d0 << 16) | (d0 >> 16);                   /* 0x08029A swap d0 */
    d0 = (d0 >> 7) | (d0 << 25);                    /* 0x08029C ror.l #$7, d0 */
    d1 = (a0 & 0x00000F80u) >> 2;                   /* 0x08029E..0x0802A6 move.l a0, d1 ; andi.l #$f80, d1 ; lsr.l #$2, d1 */
    a0 = 0x00630000u + d0 + d1;                     /* 0x0802A8..0x0802B0 lea.l $630000(d0.l), a0 ; adda.l d1, a0 */

    cnt = 0x000Fu;                                  /* 0x0802B2 moveq #$f, d0 */
    do {                                            /* 0x0802B4..0x0802B6 */
        wr16(m, a0, rd16(m, a1));                   /* 0x0802B4 move.w (a1)+, (a0)+ */
        a1 += 2u;
        a0 += 2u;
    } while (cnt-- != 0u);                          /* 0x0802B6 dbra d0, $802b4 */

    r->a[7] = sp + 4u;                              /* 0x0802BA..0x0802C0 movem.l (a7)+, d0-d1/a0-a1 ; unlk a6 ; rts */
    return 0;
}
