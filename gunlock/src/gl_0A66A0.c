/* ROM 0x0A66A0: queue sprite records from 0x413008..0x414648 via 0x02DB84 and 0x02DE84. */
#include "gl_auto.h"

/* ROM 0x02DB84: append a 20-byte sprite record to A5-0x84 ring buffer (limit 0x408982). */
static void sub_02DB84(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = rd32(m, a5 - 0x84u);                   /* 0x02DB84 movea.l -$84(a5),a1 */

    if (a1 >= 0x00408982u) {                             /* 0x02DB88 cmpa.l #$408982,a1 ; 0x02DB8E bcc.b $2dbb6 */
        /* 0x02DBB6..0x02DBC2 (no capture reaches it yet, not counted) */
        r->a[1] = a1;
        r->d[0] = set_word(r->d[0], 0x07FFu);
        r->d[1] = set_word(r->d[1], 0x07FFu);
        r->d[2] = set_word(r->d[2], 0xFFFFu);
        r->a[7] += 4u;
        return;
    }

    wr16(m, a5 - 0x80u, (uint16_t)(rd16(m, a5 - 0x80u) + 1u)); /* 0x02DB90 addq.w #$1,-$80(a5) */
    r->d[0] = r->d[0] - rd32(m, a5 - 0x2968u);           /* 0x02DB94 sub.l -$2968(a5),d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);         /* 0x02DB98 asr.l #$8,d0 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 8);         /* 0x02DB9A asr.l #$8,d1 */

    wr16(m, a1, 0u);                                     /* 0x02DB9C clr.w (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[4]);                      /* 0x02DB9E move.w d4,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]);                      /* 0x02DBA0 move.w d3,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]);                      /* 0x02DBA2 move.w d0,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[1]);                      /* 0x02DBA4 move.w d1,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                      /* 0x02DBA6 move.w d5,(a1)+ */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                                /* 0x02DBA8 move.l a0,(a1)+ */
    a1 += 4u;
    wr32(m, a1, 0x0003257Eu);                            /* 0x02DBAA move.l #$3257e,(a1)+ */
    a1 += 4u;

    wr32(m, a5 - 0x84u, a1);                             /* 0x02DBB0 move.l a1,-$84(a5) */
    r->a[1] = a1;
    r->a[7] += 4u;                                       /* 0x02DBB4 rts */
}

int Gl_0A66A0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = 0x00413008u;
    uint16_t d6w = 0u;

    /* 0x0A66A0 movem.l d0-d6/a0-a2,-(a7) */
    for (int i = 2; i >= 0; --i)
        push_long(m, r, r->a[i]);
    for (int i = 6; i >= 0; --i)
        push_long(m, r, r->d[i]);

    r->d[3] = set_word(r->d[3], 0x0122u);                /* 0x0A66A4 move.w #$122,d3 */
    r->a[3] = a3;                                        /* 0x0A66A8 lea.l $413008.l,a3 */
    r->d[6] = 0u;                                        /* 0x0A66AE moveq #$0,d6 */

    do {
        uint32_t entry = a3 + (uint32_t)(int32_t)(int16_t)d6w;
        uint16_t d4w = rd16(m, entry + 0x10u);           /* 0x0A66B0 move.w $10(a3,d6.w),d4 */
        r->d[4] = set_word(r->d[4], d4w);
        if (d4w != 0x00FFu) {                            /* 0x0A66B4 cmpi.w #$ff,d4 ; 0x0A66B8 beq.b $a66d0 */
            r->d[0] = rd32(m, entry);                    /* 0x0A66BA move.l (a3,d6.w),d0 */
            r->d[1] = rd32(m, entry + 0x04u);            /* 0x0A66BE move.l $4(a3,d6.w),d1 */
            r->d[5] = set_word(r->d[5], rd16(m, entry + 0x12u)); /* 0x0A66C2 move.w $12(a3,d6.w),d5 */
            r->a[0] = rd32(m, entry + 0x14u);            /* 0x0A66C6 movea.l $14(a3,d6.w),a0 */
            push_long(m, r, 0x0A66D0u);                  /* 0x0A66CA jsr $2db84.l */
            sub_02DB84(m, r);
        }
        d6w = (uint16_t)(d6w + 0x20u);                   /* 0x0A66D0 addi.w #$20,d6 */
        r->d[6] = set_word(r->d[6], d6w);
    } while (d6w <= 0x0FE0u);                            /* 0x0A66D4 cmpi.w #$fe0,d6 ; 0x0A66D8 bls.b $a66b0 */

    do {
        uint32_t entry = a3 + (uint32_t)(int32_t)(int16_t)d6w;
        uint16_t d4w = rd16(m, entry + 0x10u);           /* 0x0A66DA move.w $10(a3,d6.w),d4 */
        r->d[4] = set_word(r->d[4], d4w);
        if (d4w != 0x00FFu) {                            /* 0x0A66DE cmpi.w #$ff,d4 ; 0x0A66E2 beq.b $a66fa */
            r->d[0] = rd32(m, entry);                    /* 0x0A66E4 move.l (a3,d6.w),d0 */
            r->d[1] = rd32(m, entry + 0x04u);            /* 0x0A66E8 move.l $4(a3,d6.w),d1 */
            r->d[5] = set_word(r->d[5], rd16(m, entry + 0x12u)); /* 0x0A66EC move.w $12(a3,d6.w),d5 */
            r->a[0] = rd32(m, entry + 0x14u);            /* 0x0A66F0 movea.l $14(a3,d6.w),a0 */
            push_long(m, r, 0x0A66FAu);                  /* 0x0A66F4 jsr $2de84.l */
            if (Gl_02DE84(m, r) < 0)
                return -1;
        }
        d6w = (uint16_t)(d6w + 0x20u);                   /* 0x0A66FA addi.w #$20,d6 */
        r->d[6] = set_word(r->d[6], d6w);
    } while (d6w <= 0x1640u);                            /* 0x0A66FE cmpi.w #$1640,d6 ; 0x0A6702 bls.b $a66da */

    /* 0x0A6704 movem.l (a7)+,d0-d6/a0-a2 */
    for (int i = 0; i <= 6; ++i) {
        r->d[i] = rd32(m, r->a[7]);
        r->a[7] += 4u;
    }
    for (int i = 0; i <= 2; ++i) {
        r->a[i] = rd32(m, r->a[7]);
        r->a[7] += 4u;
    }
    r->a[7] += 4u;                                       /* 0x0A6708 rts */
    return 0;
}
