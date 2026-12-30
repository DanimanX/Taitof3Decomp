/* ROM 0x08F014: draw symmetric orbiting sprite pair using 0xA65C trig table until angle A4+0x26 > 0x80, then spawn two child tasks at 0x08F0D6. */
#include "pb_auto.h"

int Pb_08F014(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    uint32_t a0 = 0x0000A65Cu;
    uint16_t d0w, d1w, d2w, d3w;
    uint32_t d0, d1;
    int16_t off0, off1;
    uint16_t ang;

    d0w = (uint16_t)(int16_t)(int8_t)rd16(m, a4 + 0x26u); /* 0x08F014..0x08F018 move.w $26(a4), d0 ; ext.w d0 */
    d0w = (uint16_t)(d0w << 2);                         /* 0x08F01A..0x08F01C add.w d0, d0 ; add.w d0, d0 */
    d1w = (uint16_t)(d0w - 0x0100u);                    /* 0x08F01E..0x08F020 move.w d0, d1 ; subi.w #$100, d1 */
    r->a[0] = a0;                                       /* 0x08F024 lea.l $a65c.l, a0 */

    off1 = (int16_t)d1w;
    off0 = (int16_t)d0w;
    d1 = rd32(m, (uint32_t)((int32_t)a0 + off1));       /* 0x08F02A move.l (a0, d1.w), d1 */
    d0 = rd32(m, (uint32_t)((int32_t)a0 + off0));       /* 0x08F02E move.l (a0, d0.w), d0 */
    d0 <<= 4;                                           /* 0x08F032 lsl.l #$4, d0 */
    d1 <<= 4;                                           /* 0x08F034 lsl.l #$4, d1 */
    d0 = (d0 >> 16) | (d0 << 16);                       /* 0x08F036 swap d0 */
    d1 = (d1 >> 16) | (d1 << 16);                       /* 0x08F038 swap d1 */

    d2w = (uint16_t)d0;                                 /* 0x08F03A move.w d0, d2 */
    d3w = (uint16_t)d1;                                 /* 0x08F03C move.w d1, d3 */
    d0w = (uint16_t)(d2w + 0x0090u);                    /* 0x08F03E addi.w #$90, d0 */
    d1w = (uint16_t)(d3w + 0x0064u);                    /* 0x08F042 addi.w #$64, d1 */
    r->d[0] = set_word(d0, d0w);
    r->d[1] = set_word(d1, d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);

    push_word(m, r, 0x0000u);                           /* 0x08F046 */
    push_word(m, r, rd16(m, a5 + 0x2FD2u));             /* 0x08F04A */
    push_word(m, r, d1w);                               /* 0x08F04E */
    push_word(m, r, d0w);                               /* 0x08F050 */
    push_word(m, r, 0x0000u);                           /* 0x08F052 */
    push_long(m, r, 0x0002319Cu);                       /* 0x08F056 */
    push_long(m, r, 0x0008F062u);                       /* 0x08F05C jsr $2a70.l */
    if (Pb_002A70(m, r) != 0) {
        return -1;
    }
    r->a[7] += 14u;                                     /* 0x08F062 lea.l $e(a7), a7 */

    d2w = (uint16_t)(-((int16_t)r->d[2]) + 0x0090);     /* 0x08F066..0x08F06A neg.w d2 ; addi.w #$90, d2 */
    d3w = (uint16_t)(-((int16_t)r->d[3]) + 0x0064);     /* 0x08F068..0x08F06E neg.w d3 ; addi.w #$64, d3 */
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);

    push_word(m, r, 0x0000u);                           /* 0x08F072 */
    push_word(m, r, rd16(m, a5 + 0x2FD2u));             /* 0x08F076 */
    push_word(m, r, d3w);                               /* 0x08F07A */
    push_word(m, r, d2w);                               /* 0x08F07C */
    push_word(m, r, 0x0000u);                           /* 0x08F07E */
    push_long(m, r, 0x0002319Cu);                       /* 0x08F082 */
    push_long(m, r, 0x0008F08Eu);                       /* 0x08F088 jsr $2a70.l */
    if (Pb_002A70(m, r) != 0) {
        return -1;
    }
    r->a[7] += 14u;                                     /* 0x08F08E lea.l $e(a7), a7 */

    ang = (uint16_t)(rd16(m, a4 + 0x26u) + 8u);         /* 0x08F092 addq.w #$8, $26(a4) */
    wr16(m, a4 + 0x26u, ang);
    if ((int16_t)ang <= 0x0080) {                       /* 0x08F096..0x08F09C cmpi.w #$80, $26(a4) ; ble.w $8f00c */
        wr32(m, a6, 0x0008F014u);                       /* 0x08F00C move.l #$8f014, (a6) */
        r->a[7] += 4u;                                  /* 0x08F012 rts */
        return 0;
    }

    r->d[4] = 0xFFFE8000u;                              /* 0x08F0A0 move.l #$fffe8000, d4 */
    push_long(m, r, 0x0008F0D6u);                       /* 0x08F0A6 move.l #$8f0d6, -(a7) */
    push_long(m, r, 0x0008F0B2u);                       /* 0x08F0AC jsr $8a49c.l */
    if (Pb_08A49C(m, r) != 0) {
        return -1;
    }
    r->a[7] += 4u;                                      /* 0x08F0B2 addq.w #$4, a7 */

    /* 0x08F0B4..0x08F0D4 (no capture reaches it yet, not counted) */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]);
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[3]);
    r->d[4] = 0x00018000u;
    push_long(m, r, 0x0008F0D6u);
    push_long(m, r, 0x0008F0CAu);
    if (Pb_08A49C(m, r) != 0) {
        return -1;
    }
    r->a[7] += 4u;

    wr16(m, a5 - 0x03F6u, 0x0003u);
    wr32(m, a6, 0u);
    r->a[7] += 4u;
    return 0;
}
