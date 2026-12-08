/* ROM 0x042846: build the object's sprite display-list records (one main record,
   D7 trail records and an optional drift record) while A0 stays above the limit
   A5+0x6204. */
#include "gl_auto.h"

int Gl_042846(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = r->a[0];
    uint32_t a1;
    uint32_t cam = rd32(m, r->a[5] - 0x2968u);

    /* 0x042846 movea.l $6204(a5),a1 ; 0x04284A cmpa.l a1,a0 ; 0x04284C ble.w $42934 */
    a1 = rd32(m, r->a[5] + 0x6204u);
    r->a[1] = a1;
    if (a0 <= a1) {
        r->a[7] += 4u;                                          /* 0x042934 rts */
        return 0;
    }
    /* 0x042850 move.w $76(a4),d6 ; 0x042854 clr.l $90(a4) ; 0x042858 clr.l $94(a4) */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | rd16(m, a4 + 0x76u);
    wr32(m, a4 + 0x90u, 0u);
    wr32(m, a4 + 0x94u, 0u);

    /* 0x04285C subq.w #$8,a0 ; 0x04285E move.w d6,(a0) */
    a0 -= 8u;
    wr16(m, a0, (uint16_t)r->d[6]);
    /* 0x042860 move.l $8(a4),d4 ; 0x042864 move.l $c(a4),d5 ; 0x042868 sub.l -$2968(a5),d4 */
    r->d[4] = rd32(m, a4 + 0x08u) - cam;
    r->d[5] = rd32(m, a4 + 0x0Cu);
    /* 0x04286C asr.l #$8,d4 ; 0x04286E asr.l #$8,d5 */
    r->d[4] = (uint32_t)((int32_t)r->d[4] >> 8);
    r->d[5] = (uint32_t)((int32_t)r->d[5] >> 8);
    /* 0x042870 subq.l #$8,d4 ; 0x042872 subq.l #$8,d5 */
    r->d[4] -= 8u;
    r->d[5] -= 8u;
    /* 0x042874 andi.w #$fff,d4 ; 0x042878 andi.w #$fff,d5 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | ((uint16_t)r->d[4] & 0xFFFu);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | ((uint16_t)r->d[5] & 0xFFFu);
    /* 0x04287C move.w d4,-(a0) ; 0x04287E move.w d5,-(a0) ; 0x042880 clr.l -(a0) */
    a0 -= 2u;
    wr16(m, a0, (uint16_t)r->d[4]);
    a0 -= 2u;
    wr16(m, a0, (uint16_t)r->d[5]);
    a0 -= 4u;
    wr32(m, a0, 0u);
    /* 0x042882 move.w $70(a4),(a0) */
    wr16(m, a0, rd16(m, a4 + 0x70u));
    /* 0x042886 cmpa.l a1,a0 ; 0x042888 ble.w $42934 */
    if (a0 <= a1) {
        r->a[0] = a0;
        r->a[7] += 4u;
        return 0;
    }

    /* 0x04288C move.w $72(a4),d7 ; 0x042890 bmi.b $428e4 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | rd16(m, a4 + 0x72u);
    if ((int16_t)(uint16_t)r->d[7] >= 0) {
        /* 0x042892 move.l $8(a4),d0 ; 0x042896 move.l $c(a4),d1 */
        r->d[0] = rd32(m, a4 + 0x08u);
        r->d[1] = rd32(m, a4 + 0x0Cu);
        /* 0x04289A move.l $80(a4),d2 ; 0x04289E move.l $84(a4),d3 */
        r->d[2] = rd32(m, a4 + 0x80u);
        r->d[3] = rd32(m, a4 + 0x84u);
        for (;;) {
            /* 0x0428A2 subq.w #$8,a0 ; 0x0428A4 move.w d6,(a0) */
            a0 -= 8u;
            wr16(m, a0, (uint16_t)r->d[6]);
            /* 0x0428A6 add.l d2,$90(a4) ; 0x0428AA add.l d3,$94(a4) */
            wr32(m, a4 + 0x90u, rd32(m, a4 + 0x90u) + r->d[2]);
            wr32(m, a4 + 0x94u, rd32(m, a4 + 0x94u) + r->d[3]);
            /* 0x0428AE move.l $90(a4),d4 ; 0x0428B2 move.l $94(a4),d5 */
            r->d[4] = rd32(m, a4 + 0x90u);
            r->d[5] = rd32(m, a4 + 0x94u);
            /* 0x0428B6 clr.b d4 ; 0x0428B8 clr.b d5 ; 0x0428BA add.l d0,d4 ; 0x0428BC add.l d1,d5 */
            r->d[4] = (r->d[4] & 0xFFFFFF00u) + r->d[0];
            r->d[5] = (r->d[5] & 0xFFFFFF00u) + r->d[1];
            /* 0x0428BE sub.l -$2968(a5),d4 */
            r->d[4] -= cam;
            /* 0x0428C2 asr.l #$8,d4 ; 0x0428C4 asr.l #$8,d5 */
            r->d[4] = (uint32_t)((int32_t)r->d[4] >> 8);
            r->d[5] = (uint32_t)((int32_t)r->d[5] >> 8);
            /* 0x0428C6 subq.l #$8,d4 ; 0x0428C8 subq.l #$8,d5 */
            r->d[4] -= 8u;
            r->d[5] -= 8u;
            /* 0x0428CA andi.w #$fff,d4 ; 0x0428CE andi.w #$fff,d5 */
            r->d[4] = (r->d[4] & 0xFFFF0000u) | ((uint16_t)r->d[4] & 0xFFFu);
            r->d[5] = (r->d[5] & 0xFFFF0000u) | ((uint16_t)r->d[5] & 0xFFFu);
            /* 0x0428D2 move.w d4,-(a0) ; 0x0428D4 move.w d5,-(a0) ; 0x0428D6 clr.l -(a0) */
            a0 -= 2u;
            wr16(m, a0, (uint16_t)r->d[4]);
            a0 -= 2u;
            wr16(m, a0, (uint16_t)r->d[5]);
            a0 -= 4u;
            wr32(m, a0, 0u);
            /* 0x0428D8 move.w $70(a4),(a0) */
            wr16(m, a0, rd16(m, a4 + 0x70u));
            /* 0x0428DC cmpa.l a1,a0 ; 0x0428DE ble.b $42934 */
            if (a0 <= a1) {
                r->a[0] = a0;
                r->a[7] += 4u;
                return 0;
            }
            /* 0x0428E0 dbra d7,$428a2 */
            r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[7] - 1u);
            if ((uint16_t)r->d[7] == 0xFFFFu) {
                break;
            }
        }
    }

    /* 0x0428E4 tst.w $9a(a4) ; 0x0428E8 beq.b $42934 */
    if (rd16(m, a4 + 0x9Au) == 0u) {
        r->a[0] = a0;
        r->a[7] += 4u;
        return 0;
    }
    /* 0x0428EA move.l $8(a4),d0 ; 0x0428EE move.l $c(a4),d1 */
    r->d[0] = rd32(m, a4 + 0x08u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    /* 0x0428F2 move.l $88(a4),d2 ; 0x0428F6 move.l $8c(a4),d3 */
    r->d[2] = rd32(m, a4 + 0x88u);
    r->d[3] = rd32(m, a4 + 0x8Cu);
    /* 0x0428FA subq.w #$8,a0 ; 0x0428FC move.w d6,(a0) */
    a0 -= 8u;
    wr16(m, a0, (uint16_t)r->d[6]);
    /* 0x0428FE add.l d2,$90(a4) ; 0x042902 add.l d3,$94(a4) */
    wr32(m, a4 + 0x90u, rd32(m, a4 + 0x90u) + r->d[2]);
    wr32(m, a4 + 0x94u, rd32(m, a4 + 0x94u) + r->d[3]);
    /* 0x042906 move.l $90(a4),d4 ; 0x04290A move.l $94(a4),d5 */
    r->d[4] = rd32(m, a4 + 0x90u);
    r->d[5] = rd32(m, a4 + 0x94u);
    /* 0x04290E clr.b d4 ; 0x042910 clr.b d5 ; 0x042912 add.l d0,d4 ; 0x042914 add.l d1,d5 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) + r->d[0];
    r->d[5] = (r->d[5] & 0xFFFFFF00u) + r->d[1];
    /* 0x042916 sub.l -$2968(a5),d4 */
    r->d[4] -= cam;
    /* 0x04291A asr.l #$8,d4 ; 0x04291C asr.l #$8,d5 */
    r->d[4] = (uint32_t)((int32_t)r->d[4] >> 8);
    r->d[5] = (uint32_t)((int32_t)r->d[5] >> 8);
    /* 0x04291E subq.l #$8,d4 ; 0x042920 subq.l #$8,d5 */
    r->d[4] -= 8u;
    r->d[5] -= 8u;
    /* 0x042922 andi.w #$fff,d4 ; 0x042926 andi.w #$fff,d5 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | ((uint16_t)r->d[4] & 0xFFFu);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | ((uint16_t)r->d[5] & 0xFFFu);
    /* 0x04292A move.w d4,-(a0) ; 0x04292C move.w d5,-(a0) ; 0x04292E clr.l -(a0) */
    a0 -= 2u;
    wr16(m, a0, (uint16_t)r->d[4]);
    a0 -= 2u;
    wr16(m, a0, (uint16_t)r->d[5]);
    a0 -= 4u;
    wr32(m, a0, 0u);
    /* 0x042930 move.w $70(a4),(a0) */
    wr16(m, a0, rd16(m, a4 + 0x70u));

    r->a[0] = a0;
    r->a[7] += 4u;                                              /* 0x042934 rts */
    return 0;
}
