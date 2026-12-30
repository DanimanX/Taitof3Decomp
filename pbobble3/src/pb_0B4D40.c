/* ROM 0x0B4D40: count distinct bubble colors (1..8) with bit 7 set in active board slots (A4) and record counts in 0x41CDB0. */
#include "pb_auto.h"

int Pb_0B4D40(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint32_t a1 = 0x0041CDB0u;                          /* 0x0B4D44 lea.l $41cdb0.l,a1 */
    uint32_t a2 = r->a[4];                              /* 0x0B4D50 movea.l a4,a2 */
    uint16_t cnt;
    uint8_t distinct;
    uint16_t i;

    r->a[7] -= 12u;                                     /* 0x0B4D40 movem.l d1/a1-a2,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);

    wr32(m, a1, 0u);                                    /* 0x0B4D4A clr.l (a1) */
    wr32(m, a1 + 4u, 0u);                               /* 0x0B4D4C clr.l 4(a1) */

    cnt = rd16(m, 0x0041F788u);                         /* 0x0B4D52 move.w $41f788.l,d0 */
    for (;;) {
        if ((rd8(m, a2) & 0x80u) != 0u) {               /* 0x0B4D58 btst.b #7,(a2) */
            uint8_t col = rd8(m, a2 + 2u);              /* 0x0B4D5E move.b 2(a2),d1 */
            if (col != 0u && col < 9u) {                /* 0x0B4D62..0x0B4D6A */
                uint32_t slot = a1 + (uint32_t)(int32_t)(int16_t)(int8_t)(uint8_t)(col - 1u);
                wr8(m, slot, (uint8_t)(rd8(m, slot) + 1u)); /* 0x0B4D70 addi.b #1,(a1,d1.w) */
            }
        }
        a2 += 0x10u;                                    /* 0x0B4D76 adda.l #$10,a2 */
        cnt = (uint16_t)(cnt - 1u);                     /* 0x0B4D7C dbra d0,$b4d58 */
        if (cnt == 0xFFFFu)
            break;
    }

    distinct = 0u;                                      /* 0x0B4D80 clr.b d0 (low byte of 0xFFFF -> 0xFF00) */
    a1 = 0x0041CDB0u;                                   /* 0x0B4D86 lea.l $41cdb0.l,a1 */
    for (i = 0; i < 8u; i++) {                          /* 0x0B4D82..0x0B4D92 move.w #7,d1; dbra d1 */
        if (rd8(m, a1) != 0u) {                         /* 0x0B4D8C tst.b (a1)+ */
            distinct = (uint8_t)(distinct + 1u);        /* 0x0B4D90 addq.b #1,d0 */
        }
        a1 += 1u;
    }

    r->d[0] = set_word(d0, (uint16_t)(0xFF00u | distinct));
    r->d[1] = rd32(m, r->a[7] + 0u);                    /* 0x0B4D96 movem.l (a7)+,d1/a1-a2 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                                      /* 0x0B4D9A rts */
    return 0;
}
