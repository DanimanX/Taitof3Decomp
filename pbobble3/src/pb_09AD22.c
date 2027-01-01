/* ROM 0x09AD22: load two tilemaps into playfield RAM (0x612000, 0x613000) via Pb_0053A0 and arm delay counter D7=0x1F with next state 09AD70. */
#include "pb_auto.h"

int Pb_09AD22(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 0u);                            /* 0x09AD22 clr.w -(a7) */
    push_word(m, r, 0u);                            /* 0x09AD24 clr.w -(a7) */
    push_word(m, r, 0u);                            /* 0x09AD26 clr.w -(a7) */
    push_word(m, r, 0x0020u);                       /* 0x09AD28 move.w #$20,-(a7) */
    push_long(m, r, 0x00612000u);                   /* 0x09AD2C pea.l $612000.l */
    push_long(m, r, 0x00024E2Eu);                   /* 0x09AD32 move.l #$24e2e,-(a7) */
    push_long(m, r, 0x0009AD3Eu);                   /* 0x09AD38 jsr $53a0.l */
    if (Pb_0053A0(m, r) < 0) {
        return -1;
    }
    r->a[7] += 16u;                                 /* 0x09AD3E lea.l $10(a7),a7 */

    push_word(m, r, 0u);                            /* 0x09AD42 clr.w -(a7) */
    push_word(m, r, 0u);                            /* 0x09AD44 clr.w -(a7) */
    push_word(m, r, 0u);                            /* 0x09AD46 clr.w -(a7) */
    push_word(m, r, 0x0024u);                       /* 0x09AD48 move.w #$24,-(a7) */
    push_long(m, r, 0x00613000u);                   /* 0x09AD4C pea.l $613000.l */
    push_long(m, r, 0x00024F50u);                   /* 0x09AD52 move.l #$24f50,-(a7) */
    push_long(m, r, 0x0009AD5Eu);                   /* 0x09AD58 jsr $53a0.l */
    if (Pb_0053A0(m, r) < 0) {
        return -1;
    }
    r->a[7] += 16u;                                 /* 0x09AD5E lea.l $10(a7),a7 */

    r->d[7] = set_word(r->d[7], 0x001Fu);           /* 0x09AD62 move.w #$1f,d7 */
    wr32(m, r->a[5] - 0x03DAu, 0x0009AD70u);        /* 0x09AD66 move.l #$9ad70,-$3da(a5) */
    r->a[7] += 4u;                                  /* 0x09AD6E rts */
    return 0;
}
