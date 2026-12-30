/* ROM 0x066C72: format unsigned 16-bit integer arg0 as right-aligned decimal string in buffer arg1 of width arg3 (incl. NUL) padded with char arg2. */
#include "pb_auto.h"

int Pb_066C72(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;                    /* 0x066C72 link.w a6, #$0 */
    uint32_t save_sp = a6_frame - 16u;
    uint32_t d7, a0;
    uint16_t d1w, d2w, prev_d2;

    wr32(m, a6_frame, r->a[6]);
    r->a[7] = save_sp;                              /* 0x066C76 movem.l d1-d2/d7/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[1]);
    wr32(m, save_sp + 4u, r->d[2]);
    wr32(m, save_sp + 8u, r->d[7]);
    wr32(m, save_sp + 12u, r->a[0]);

    d7 = (uint32_t)rd16(m, a6_frame + 8u);          /* 0x066C7A..0x066C7C moveq #0, d7 ; move.w $8(a6), d7 */
    a0 = rd32(m, a6_frame + 0x0Au);                 /* 0x066C80 movea.l $a(a6), a0 */
    d2w = rd16(m, a6_frame + 0x10u);                /* 0x066C84 move.w $10(a6), d2 */
    a0 += (uint32_t)(int32_t)(int16_t)d2w;          /* 0x066C88 adda.w d2, a0 */
    wr8(m, a0, 0u);                                 /* 0x066C8A clr.b (a0) */

    prev_d2 = d2w;
    d2w = (uint16_t)(d2w - 1u);                     /* 0x066C8C..0x066C90 moveq #$a, d1 ; subq.w #1, d2 ; ble.b $66ca4 */
    if ((int16_t)prev_d2 > 1) {
        for (;;) {                                  /* 0x066C92..0x066CA0 */
            uint16_t quot = (uint16_t)(d7 / 10u);
            uint16_t rem = (uint16_t)(d7 % 10u);
            uint8_t ch = (uint8_t)(rem + 0x30u);    /* 0x066C94..0x066C96 swap d7 ; addi.b #$30, d7 */
            a0 -= 1u;                               /* 0x066C9A move.b d7, -(a0) */
            wr8(m, a0, ch);
            d7 = quot;                              /* 0x066C9C..0x066C9E clr.w d7 ; swap d7 */
            if (quot == 0u) {                       /* 0x066CA0 dbeq d2, $66c92 */
                break;
            }
            d2w = (uint16_t)(d2w - 1u);
            if (d2w == 0xFFFFu) {
                break;
            }
        }
    }

    d1w = rd16(m, a6_frame + 0x0Eu);                /* 0x066CA4 move.w $e(a6), d1 */
    for (;;) {                                      /* 0x066CA8..0x066CAE */
        prev_d2 = d2w;
        d2w = (uint16_t)(d2w - 1u);
        if ((int16_t)prev_d2 <= 0) {                /* 0x066CAA blt.b $66cb0 */
            break;
        }
        a0 -= 1u;                                   /* 0x066CAC move.b d1, -(a0) */
        wr8(m, a0, (uint8_t)d1w);
    }

    r->d[1] = rd32(m, save_sp + 0u);                /* 0x066CB0 movem.l (a7)+, d1-d2/d7/a0 */
    r->d[2] = rd32(m, save_sp + 4u);
    r->d[7] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x066CB4 unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x066CB6 rts */
    return 0;
}
