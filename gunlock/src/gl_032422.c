/* ROM 0x032422: index two tables from the 0x35050 base with the low word of D4
 * (A2 += (D4 & 0xFF) << 6, A3 += ((D4 & 0xFF00) >> 2)) and call 0x0326FA once
 * per word of the A1 list, decrementing the pushed count until it goes negative. */
#include "gl_auto.h"

int Gl_032422(const f3mem_t *m, f3regs_t *r)
{
    uint16_t count;

    r->a[2] = 0x00035050u;                                          /* 0x032422 lea.l $35050(pc),a2 */
    r->a[3] = r->a[2];                                              /* 0x032426 lea.l (a2),a3 */
    r->d[0] = 0u;                                                   /* 0x032428 moveq #$0,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[4] & 0xFFu);          /* 0x03242A move.b d4,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u)
              | (uint16_t)((r->d[0] & 0xFFFFu) << 6);               /* 0x03242C lsl.w #$6,d0 */
    r->a[2] += (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu);     /* 0x03242E adda.w d0,a2 */
    r->d[0] = r->d[4] & 0xFFFFu;                                    /* 0x032430 move.w d4,d0 */
    r->d[0] &= 0xFFFFFF00u;                                         /* 0x032432 clr.b d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u)
              | (uint16_t)((r->d[0] & 0xFFFFu) >> 2);               /* 0x032434 lsr.w #$2,d0 */
    r->a[3] += (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu);     /* 0x032436 adda.w d0,a3 */

    count = rd16(m, r->a[1]);                                       /* 0x032438 move.w (a1)+,-(a7) */
    r->a[1] += 2u;
    push_word(m, r, count);
    do {
        push_long(m, r, 0x03243Eu);                                 /* 0x03243A jsr $326fa(pc) */
        if (Gl_0326FA(m, r) < 0)
            return -1;
        count = (uint16_t)(rd16(m, r->a[7]) - 1u);                  /* 0x03243E subq.w #$1,(a7) */
        wr16(m, r->a[7], count);
    } while ((count & 0x8000u) == 0u);                              /* 0x032440 bpl.b $3243a */

    r->a[7] += 2u;                                                  /* 0x032442 addq.l #$2,a7 */
    r->a[7] += 4u;                                                  /* 0x032444 rts */
    return 0;
}
