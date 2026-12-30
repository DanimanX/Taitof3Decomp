/* ROM 0x005780: format 16-bit unsigned integer (SP+4) into NUL-terminated decimal string at (SP+6) of width (SP+12) padded with byte (SP+10). */
#include "pb_auto.h"

int Pb_005780(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;                        /* 0x005780 link.w a6,#$0 */
    uint32_t save_sp = a6_frame - 16u;
    uint32_t d7, a0;
    uint16_t d2w;
    uint8_t pad;

    wr32(m, a6_frame, r->a[6]);
    r->a[7] = save_sp;                                  /* 0x005784 movem.l d1-d2/d7/a0,-(a7) */
    wr32(m, save_sp + 0u, r->d[1]);
    wr32(m, save_sp + 4u, r->d[2]);
    wr32(m, save_sp + 8u, r->d[7]);
    wr32(m, save_sp + 12u, r->a[0]);

    d7 = (uint32_t)rd16(m, a6_frame + 8u);              /* 0x005788..0x00578A moveq #0,d7; move.w $8(a6),d7 */
    a0 = rd32(m, a6_frame + 0x0Au);                     /* 0x00578E movea.l $a(a6),a0 */
    d2w = rd16(m, a6_frame + 0x10u);                    /* 0x005792 move.w $10(a6),d2 */
    a0 += (uint32_t)(int32_t)(int16_t)d2w;              /* 0x005796 adda.w d2,a0 */
    wr8(m, a0, 0u);                                     /* 0x005798 clr.b (a0) */

    d2w = (uint16_t)(d2w - 1u);                         /* 0x00579C..0x00579E subq.w #1,d2; bmi $57b2 */
    if ((int16_t)d2w >= 0) {
        for (;;) {
            uint16_t q = (uint16_t)(d7 / 10u);          /* 0x0057A0 divu.w d1,d7 */
            uint16_t rem = (uint16_t)(d7 % 10u);
            a0 -= 1u;                                   /* 0x0057A2..0x0057A8 swap d7; addi.b #$30,d7; move.b d7,-(a0) */
            wr8(m, a0, (uint8_t)(rem + 0x30u));
            d7 = (uint32_t)q;                           /* 0x0057AA..0x0057AC clr.w d7; swap d7 */
            if (q == 0u) {                              /* 0x0057AE dbeq d2,$57a0 */
                break;
            }
            d2w = (uint16_t)(d2w - 1u);
            if (d2w == 0xFFFFu) {
                break;
            }
        }
    }

    pad = (uint8_t)rd16(m, a6_frame + 0x0Eu);           /* 0x0057B2 move.w $e(a6),d1 */
    for (;;) {                                          /* 0x0057B6..0x0057BC */
        d2w = (uint16_t)(d2w - 1u);
        if ((int16_t)d2w < 0) {
            break;
        }
        a0 -= 1u;
        wr8(m, a0, pad);
    }

    r->d[1] = rd32(m, save_sp + 0u);                    /* 0x0057BE movem.l (a7)+,d1-d2/d7/a0 */
    r->d[2] = rd32(m, save_sp + 4u);
    r->d[7] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[6] = rd32(m, a6_frame);                        /* 0x0057C2 unlk a6 */
    r->a[7] = sp + 4u;                                  /* 0x0057C4 rts */
    return 0;
}
