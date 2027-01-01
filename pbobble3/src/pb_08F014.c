/* ROM 0x08F014: draw symmetric orbiting sprite pair using 0xA65C trig table until angle A4+0x26 > 0x80, then spawn two child tasks at 0x08F0D6. */
#include "pb_auto.h"

/* ROM 0x08F0D6: init launched-bubble object position/velocity fields and fall through to Pb_08F0F2. */
static int sub_08F0D6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr16(m, a4 + 0x08u, (uint16_t)r->d[0]);         /* 0x08F0D6 move.w d0, $8(a4) */
    wr16(m, a4 + 0x0Cu, (uint16_t)r->d[1]);         /* 0x08F0DA move.w d1, $c(a4) */
    wr16(m, a4 + 0x0Au, 0u);                        /* 0x08F0DE clr.w $a(a4) */
    wr16(m, a4 + 0x0Eu, 0u);                        /* 0x08F0E2 clr.w $e(a4) */
    wr32(m, a4 + 0x10u, r->d[4]);                   /* 0x08F0E6 move.l d4, $10(a4) */
    wr32(m, a4 + 0x14u, 0xFFFC0000u);               /* 0x08F0EA move.l #$fffc0000, $14(a4) */
    return Pb_08F0F2(m, r);                         /* 0x08F0F2..0x08F0F8 fall through */
}

/* partial 0x08A49C: allocate first free object slot (0..127) at A5+0xA10 / A5+0xC10 and invoke 0x08F0D6 (missing from Pb_08A49C switch). */
static int sub_08A49C_08F0D6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t fn = rd32(m, r->a[7] + 4u);
    uint16_t slot;

    wr32(m, a5 + 0x2410u, fn);                      /* 0x08A49C move.l $4(a7), $2410(a5) */
    push_word(m, r, rd16(m, a5 + 0x2414u));         /* 0x08A4A2 move.w $2414(a5), -(a7) */

    r->a[7] -= 8u;                                  /* 0x08A4A6 movem.l a4/a6, -(a7) */
    wr32(m, r->a[7] + 0u, r->a[4]);
    wr32(m, r->a[7] + 4u, r->a[6]);

    r->a[6] = a5 + 0x0A10u;                         /* 0x08A4AA lea.l $a10(a5), a6 */
    r->a[4] = a5 + 0x0C10u;                         /* 0x08A4AE lea.l $c10(a5), a4 */
    wr16(m, a5 + 0x2414u, 0u);                      /* 0x08A4B2 clr.w $2414(a5) */

    for (;;) {
        if (rd32(m, r->a[6]) == 0u) {               /* 0x08A4B6..0x08A4B8 tst.l (a6) ; bne.b $8a4c6 */
            uint32_t target = rd32(m, a5 + 0x2410u);
            wr32(m, r->a[6], target);               /* 0x08A4BA move.l $2410(a5), (a6) */
            push_long(m, r, 0x0008A4C4u);           /* 0x08A4BE jsr ([$2410, a5]) */
            if (target == 0x0008F0D6u) {
                if (sub_08F0D6(m, r) < 0) {
                    return -1;
                }
            } else {
                return -1;
            }
            break;                                  /* 0x08A4C4 bra.b $8a4d8 */
        }
        r->a[6] += 4u;                              /* 0x08A4C6 addq.w #$4, a6 */
        r->a[4] += 0x30u;                           /* 0x08A4C8 lea.l $30(a4), a4 */
        slot = (uint16_t)(rd16(m, a5 + 0x2414u) + 1u); /* 0x08A4CC addq.w #$1, $2414(a5) */
        wr16(m, a5 + 0x2414u, slot);
        if ((int16_t)slot >= 0x80) {                /* 0x08A4D0..0x08A4D6 cmpi.w #$80, $2414(a5) ; blt.b $8a4b6 */
            break;
        }
    }

    r->a[4] = rd32(m, r->a[7] + 0u);                /* 0x08A4D8 movem.l (a7)+, a4/a6 */
    r->a[6] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    wr16(m, a5 + 0x2414u, rd16(m, r->a[7]));        /* 0x08A4DC move.w (a7)+, $2414(a5) */
    r->a[7] += 2u;
    r->a[7] += 4u;                                  /* 0x08A4E0 rts */
    return 0;
}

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

    d2w = (uint16_t)(-((int16_t)r->d[2]) + 0x0090);     /* 0x08F066, 0x08F06A neg.w d2 ; addi.w #$90, d2 */
    d3w = (uint16_t)(-((int16_t)r->d[3]) + 0x0064);     /* 0x08F068, 0x08F06E neg.w d3 ; addi.w #$64, d3 */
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
    if (sub_08A49C_08F0D6(m, r) != 0) {
        return -1;
    }
    r->a[7] += 4u;                                      /* 0x08F0B2 addq.w #$4, a7 */

    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]);     /* 0x08F0B4 move.w d2, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[3]);     /* 0x08F0B6 move.w d3, d1 */
    r->d[4] = 0x00018000u;                              /* 0x08F0B8 move.l #$18000, d4 */
    push_long(m, r, 0x0008F0D6u);                       /* 0x08F0BE move.l #$8f0d6, -(a7) */
    push_long(m, r, 0x0008F0CAu);                       /* 0x08F0C4 jsr $8a49c.l */
    if (sub_08A49C_08F0D6(m, r) != 0) {
        return -1;
    }
    r->a[7] += 4u;                                      /* 0x08F0CA addq.w #$4, a7 */

    wr16(m, a5 - 0x03F6u, 0x0003u);                     /* 0x08F0CC move.w #$3, -$3f6(a5) */
    wr32(m, a6, 0u);                                    /* 0x08F0D2 clr.l (a6) */
    r->a[7] += 4u;                                      /* 0x08F0D4 rts */
    return 0;
}
