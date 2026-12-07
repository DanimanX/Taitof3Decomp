/* ROM 0x16BBFE: lift/ladder probe for the A4 object — it walks the A5+0x984
 * tile column either way from the object's 0xC0/0xC2 x coordinate, checks the
 * two 0x41B81C object ranges at the probed cell and, on a hit, re-arms the
 * object's 0x20 command queue through 0x16AFE8. */
#include "ea_auto.h"

/* bftst (a0){d0:1} at 0x0BD538: the bit offset is the column in D0 (dynamic), counted from the MSB of (a0). */
#define EA_MAP_BIT(m, a0, col) (rd8((m), (a0) + ((uint32_t)(uint16_t)(col) >> 3)) & (0x80u >> ((uint16_t)(col) & 7u)))

/* Branch verdicts of h_BD546, expressed as the condition codes the ROM leaves
 * for its callers: 0 -> Z=1,N=0; 1/2 -> Z=0,N=0; 3 -> Z=0,N=1. */
enum { EA_Z = 0, EA_HIT = 1, EA_HIT2 = 2, EA_BIT = 3 };

/* 0x0BD516: is the map bit at (d0,d1) set? D0.w = 0xFFFF when it is, 0 when
 * the cell is outside the map or the bit is clear. */
static uint16_t h_BD516(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = (uint16_t)r->d[0];
    uint16_t d1 = (uint16_t)r->d[1];
    uint32_t a0;

    d0 = (uint16_t)(d0 - rd16(m, a5 + 0x0998u));          /* 0x0BD516 */
    d0 = (uint16_t)((int16_t)d0 >> 2);                    /* 0x0BD51A asr.w */
    r->d[0] = set_word(r->d[0], d0);
    if ((uint16_t)d0 >= rd16(m, a5 + 0x099Cu)) {          /* 0x0BD51C bcc */
        r->d[0] = set_word(r->d[0], 0u);
        return 0;
    }
    d1 = (uint16_t)(d1 - rd16(m, a5 + 0x099Au));          /* 0x0BD522 */
    d1 = (uint16_t)((int16_t)d1 >> 1);                    /* 0x0BD526 asr.w */
    r->d[1] = set_word(r->d[1], d1);
    if ((uint16_t)d1 >= rd16(m, a5 + 0x099Eu)) {          /* 0x0BD528 bcc */
        r->d[0] = set_word(r->d[0], 0u);
        return 0;
    }
    /* 0x0BD52E ext.l d0 ; 0x0BD530 a0 = long[A5+0x994] ; 0x0BD534 adda.w */
    a0 = rd32(m, a5 + 0x0994u);
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0 +
              (uint32_t)(int32_t)(int16_t)d1 * 2u);
    r->a[0] = a0;
    r->d[1] = set_word(r->d[1], d1);
    /* 0x0BD538 bftst (a0){0:1} ; 0x0BD53C sne.b d0 ; 0x0BD53E ext.w d0 */
    return (EA_MAP_BIT(m, a0, d0)) ? 0xFFFFu : 0x0000u;
}

/* 0x0BD546: probe (d0,d1) — returns EA_BIT when the map bit is set, EA_Z when
 * the cell is clear/outside, and EA_HIT/EA_HIT2 when a 0x41B81C object range
 * covers the point. D0/D1/D2/A1 are restored by the ROM; A0 is not. */
static int h_BD546(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0 = (uint16_t)r->d[0];
    uint16_t d1 = (uint16_t)r->d[1];
    uint32_t a0;
    uint16_t bit;

    bit = h_BD516(m, r);                                  /* 0x0BD54A bsr */
    if (bit != 0) {                                       /* 0x0BD550 bne */
        r->d[0] = set_word(r->d[0], d0);
        r->d[1] = set_word(r->d[1], d1);
        return EA_BIT;
    }
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);
    if ((int16_t)rd16(m, 0x0041B818u) < 0)               /* 0x0BD552 bmi */
        return EA_Z;
    {
        uint32_t a1 = 0x0041B81Cu;
        uint16_t d2 = rd16(m, 0x0041B818u);
        for (;;) {
            a0 = rd32(m, a1);                             /* 0x0BD56A movea.l (a1)+ */
            a1 += 4u;
            r->a[0] = a0;
            /* 0x0BD56C cmp2.w $34(a0),d0 ; 0x0BD572 bcs */
            if (d0 < rd16(m, a0 + 0x34u))
                goto second;
            /* 0x0BD574 cmp2.w $3c(a0),d1 ; 0x0BD57A bcc */
            if (d1 >= rd16(m, a0 + 0x3Cu))
                return EA_HIT;
second:
            /* 0x0BD57C tst.l $24(a0) ; 0x0BD580 beq */
            if (rd32(m, a0 + 0x24u) == 0)
                goto next;
            if (d0 < rd16(m, a0 + 0x24u))                 /* 0x0BD582 bcs */
                goto next;
            if (d1 >= rd16(m, a0 + 0x2Cu))                /* 0x0BD58A bcc */
                return EA_HIT2;
next:
            d2 = (uint16_t)(d2 - 1u);                     /* 0x0BD592 dbra */
            if ((uint16_t)d2 == 0xFFFFu)
                return EA_Z;
        }
    }
}

/* 0x0BD642: walk the A5+0x984 column table from (d0,d1) and return the cell
 * record word in D0 with A0 pointing into that record; 0x7FFF / 0x0BD5AE on a
 * miss. D2 is saved and restored. */
static uint16_t h_BD642(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d2e = (uint16_t)r->d[2];
    uint16_t d0 = (uint16_t)r->d[0];
    uint16_t d1 = (uint16_t)r->d[1];
    uint16_t d2;
    uint32_t a0;

    d0 = (uint16_t)(d0 - rd16(m, a5 + 0x0998u));          /* 0x0BD644 */
    d0 = (uint16_t)((int16_t)d0 >> 2);                    /* 0x0BD648 */
    if ((uint16_t)d0 >= rd16(m, a5 + 0x099Cu))            /* 0x0BD64A bcc */
        goto miss;
    d2 = (uint16_t)(d1 - rd16(m, a5 + 0x099Au));          /* 0x0BD650 */
    d2 = (uint16_t)((int16_t)d2 >> 1);                    /* 0x0BD656 */
    if ((uint16_t)d2 >= rd16(m, a5 + 0x099Eu))            /* 0x0BD658 bcc */
        goto miss;
    a0 = rd32(m, a5 + 0x0988u);                           /* 0x0BD65E */
    d0 = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d0 * 2u); /* 0x0BD662 */
    d0 = (uint16_t)(0u - d0);                             /* 0x0BD666 neg.w */
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0 +
              (uint32_t)(int32_t)(int16_t)d0 * 2u - 2u);  /* 0x0BD668 adda.w */
    /* 0x0BD66C subq.w #4,a0 ; 0x0BD66E addq.w #4,a0 ; scan down the column */
    for (;;) {
        a0 += 4u;                                         /* 0x0BD66E */
        if ((int16_t)d1 <= (int16_t)rd16(m, a0))          /* 0x0BD670 bgt */
            break;
    }
    d0 = rd16(m, a0);                                     /* 0x0BD674 */
    a0 += 2u;
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0);        /* 0x0BD676 */
    r->d[0] = set_word(r->d[0], d0);
    r->d[2] = set_word(r->d[2], d2e);
    r->a[0] = a0;
    return d0;
miss:
    /* 0x0BD67C move.w #$7fff,d0 ; 0x0BD680 movea.l #$bd5ae,a0 */
    r->d[0] = set_word(r->d[0], 0x7FFFu);
    r->d[2] = set_word(r->d[2], d2e);
    r->a[0] = 0x000BD5AEu;
    return 0x7FFFu;
}

/* 0x0BD8CE: like 0x0BD642 on the A5+0x984 table, then overlap the result with
 * the two 0x41B81C object boxes, returning the merged record word. D2-D4/A1/A2
 * are restored; A0 and D0 are the results. */
static uint16_t h_BD8CE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d2in = (uint16_t)r->d[0];
    uint16_t d0 = (uint16_t)r->d[0];
    uint16_t d1 = (uint16_t)r->d[1];
    uint16_t d4, d3;
    uint32_t a0, a2;
    uint16_t d0out;

    d3 = 0x00FFu;                                         /* 0x0BD8D2 moveq #$ff,d3 */
    d4 = (uint16_t)(d1 - rd16(m, a5 + 0x099Au));          /* 0x0BD8D6 */
    d4 = (uint16_t)((int16_t)d4 >> 1);
    if ((uint16_t)d4 >= rd16(m, a5 + 0x099Eu))            /* 0x0BD8DE bcc */
        goto miss;
    d4 = (uint16_t)(d0 - rd16(m, a5 + 0x0998u));          /* 0x0BD8E4 */
    d4 = (uint16_t)((int16_t)d4 >> 2);
    if ((uint16_t)d4 >= rd16(m, a5 + 0x099Cu))            /* 0x0BD8EC bcc */
        goto miss;
    a0 = rd32(m, a5 + 0x0984u);                           /* 0x0BD8F2 */
    d4 = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d4 * 2u); /* 0x0BD8F6 */
    d4 = (uint16_t)(0u - d4);                             /* 0x0BD8FA neg.w */
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0 +
              (uint32_t)(int32_t)(int16_t)d4 * 2u - 2u);  /* 0x0BD8FC */
    for (;;) {                                            /* 0x0BD904 blt */
        a0 += 4u;
        if ((int16_t)d1 >= (int16_t)rd16(m, a0))
            break;
    }
    d0 = rd16(m, a0);                                     /* 0x0BD908 */
    a0 += 2u;
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0);        /* 0x0BD90A */
    d0out = d0;
    goto scan;

miss:
    /* 0x0BD896 move.w #$8000,d0 ; 0x0BD89A movea.l #$bd5ae,a0 */
    d0out = 0x8000u;
    a0 = 0x000BD5AEu;
    d0 = d0out;

scan:
    /* 0x0BD90C a2 = 0x41B81C ; 0x0BD912 tst.w d3 ; bne $bd96a */
    a2 = 0x0041B81Cu;
    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], d0out);
    {
        int path = ((d3 & 0xFFFFu) != 0);                /* d3 = 0x00FF here */
        if (path) {
            /* 0x0BD96A: object range 0x24/0x2E and 0x34/0x3E */
            uint16_t cnt = rd16(m, 0x0041B818u);
            if ((int16_t)cnt < 0)
                goto out;
            for (;;) {
                uint32_t a1 = rd32(m, a2); a2 += 4u;
                if (rd32(m, a1 + 0x24u) != 0) {
                    if (d2in >= rd16(m, a1 + 0x24u)) {
                        if ((int16_t)d0 >= (int16_t)rd16(m, a1 + 0x2Eu)) {
                            if ((int16_t)d1 >= (int16_t)rd16(m, a1 + 0x2Eu)) {
                                d0 = rd16(m, a1 + 0x2Eu);
                                a0 = a1 + 0x24u;
                            }
                        }
                    }
                }
                if (d2in >= rd16(m, a1 + 0x34u)) {
                    if ((int16_t)d0 < (int16_t)rd16(m, a1 + 0x3Eu)) {
                        if ((int16_t)d1 >= (int16_t)rd16(m, a1 + 0x3Eu)) {
                            d0 = rd16(m, a1 + 0x3Eu);
                            a0 = a1 + 0x34u;
                        }
                    }
                }
                cnt = (uint16_t)(cnt - 1u);
                if ((uint16_t)cnt == 0xFFFFu)
                    break;
            }
        } else {
            uint16_t cnt = rd16(m, 0x0041B818u);
            if ((int16_t)cnt < 0)
                goto out;
            for (;;) {
                uint32_t a1 = rd32(m, a2); a2 += 4u;
                if (rd32(m, a1 + 0x24u) != 0) {
                    if (d2in >= rd16(m, a1 + 0x2Cu)) {
                        if ((int16_t)d0 < (int16_t)rd16(m, a1 + 0x26u)) {
                            if ((int16_t)d1 >= (int16_t)rd16(m, a1 + 0x26u)) {
                                d0 = rd16(m, a1 + 0x26u);
                                a0 = a1 + 0x2Cu;
                            }
                        }
                    }
                }
                if (d2in >= rd16(m, a1 + 0x3Cu)) {
                    if ((int16_t)d0 < (int16_t)rd16(m, a1 + 0x36u)) {
                        if ((int16_t)d1 >= (int16_t)rd16(m, a1 + 0x36u)) {
                            d0 = rd16(m, a1 + 0x36u);
                            a0 = a1 + 0x3Cu;
                        }
                    }
                }
                cnt = (uint16_t)(cnt - 1u);
                if ((uint16_t)cnt == 0xFFFFu)
                    break;
            }
        }
    }
out:
    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);
    return d0;
}

/* 0x16AFE8: flag the object (bit 11 of A4+0x5E), reset its 0xF0 timer and
 * count the probe into A5+0x4E02. */
static void h_16AFE8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];

    wr8(m, a4 + 0x5Fu, (uint8_t)(rd8(m, a4 + 0x5Fu) | 0x10u)); /* bfset {11:1} */
    wr16(m, a4 + 0x00F0u, 0xFFD4u);
    wr16(m, a5 + 0x4E02u, (uint16_t)(rd16(m, a5 + 0x4E02u) + 1u));
    r->a[7] += 4u;                                    /* 0x16AFF8 rts */
}

int Ea_16BBFE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0, d1, d2, d3;
    int code;

    if (rd16(m, a5 + 0x4E02u) != 0)                   /* 0x16BBFE bne.w */
        goto end;

    if (rd16(m, a4 + 0x00ACu) == 0)                   /* 0x16BC06 beq.w */
        goto left;

    d0 = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x00C2u) + 3u)); /* 0x16BC0E */
    d2 = d0;                                          /* 0x16BC14 */
    d1 = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x004Au) - 3u)); /* 0x16BC16 */
    r->d[0] = d0;
    r->d[1] = d1;
    h_BD642(m, r);                                    /* 0x16BC1C */
    d0 = r->d[0];
    d3 = set_word(r->d[3], (uint16_t)d0);              /* 0x16BC22 move.w d0,d3 */
    d0 = set_word(d0, (uint16_t)(d0 - rd16(m, a4 + 0x004Au)));
    r->d[0] = d0;
    r->d[3] = d3;
    if ((int16_t)(d0 & 0xFFFFu) > 2)                  /* 0x16BC28 bgt.w */
        goto end;

    r->d[0] = d2;                                     /* 0x16BC30 */
    r->d[1] = d3;
    code = h_BD546(m, r);                             /* 0x16BC34 */
    if (code != EA_BIT)                               /* 0x16BC3A bge.w */
        goto end;

    d0 = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x00C2u) + 3u)); /* 0x16BC3E */
    d2 = d0;
    d1 = set_word(r->d[1], rd16(m, a4 + 0x004Au));     /* 0x16BC46 */
    r->d[0] = d0;
    r->d[1] = d1;
    h_BD8CE(m, r);                                    /* 0x16BC4A */
    d0 = r->d[0];
    wr16(m, a4 + 0x00CEu, (uint16_t)d0);              /* 0x16BC50 */
    r->d[0] = d2;                                     /* 0x16BC54 */
    r->d[1] = d0;
    code = h_BD546(m, r);                             /* 0x16BC58 */
    if (!(code == EA_HIT || code == EA_HIT2))         /* 0x16BC5E ble.w */
        goto end;

    wr32(m, a4 + 0x00C8u, r->a[0]);                   /* 0x16BC62 */
    d0 = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x00C2u) + 0x23u)); /* 0x16BC66 */
    d1 = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x004Au) - 3u)); /* 0x16BC6E */
    r->d[0] = d0;
    r->d[1] = d1;
    code = h_BD546(m, r);                             /* 0x16BC74 */
    if (code != EA_Z)                                 /* 0x16BC7A bne.b */
        goto L_bcb8;
    d0 = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x00C2u) + 0x23u)); /* 0x16BC7C */
    wr16(m, a5 + 0x4E18u, (uint16_t)d0);              /* 0x16BC84 */
    d1 = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x004Au) - 3u)); /* 0x16BC88 */
    d1 = set_word(d1, rd16(m, a4 + 0x004Au));         /* 0x16BC8E */
    r->d[0] = d0;
    r->d[1] = d1;
    h_BD642(m, r);                                    /* 0x16BC92 */
    d0 = r->d[0];
    if ((uint16_t)d0 == 0x7FFFu)                      /* 0x16BC98 beq */
        goto L_bcb8;
    d0 = set_word(d0, rd16(m, a5 + 0x4E18u));          /* 0x16BC9E */
    r->d[0] = d0;
    if ((int16_t)(d0 & 0xFFFFu) >=
        (int16_t)rd16(m, r->a[0] + 0x02u))            /* 0x16BCA2 bge */
        goto L_bcb8;
    wr16(m, a4 + 0x00C2u, rd16(m, r->a[0] + 0x02u));  /* 0x16BCA8 */
    wr16(m, a4 + 0x00C6u, rd16(m, r->a[0] + 0x06u));  /* 0x16BCAE */
    goto L_bd76;

L_bcb8:
    wr16(m, a4 + 0x00C2u, (uint16_t)(rd16(m, a4 + 0x00C2u) + 0x20u)); /* 0x16BCB8 */
    wr16(m, a4 + 0x00C6u, 0xFFFFu);                   /* 0x16BCBE */
    goto L_bd76;

left:
    d0 = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x00C0u) - 3u)); /* 0x16BCC8 */
    d2 = d0;
    d1 = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x004Au) - 3u)); /* 0x16BCD0 */
    d1 = set_word(d1, rd16(m, a4 + 0x004Au));          /* 0x16BCD6 */
    r->d[0] = d0;
    r->d[1] = d1;
    h_BD642(m, r);                                    /* 0x16BCDA */
    d0 = r->d[0];
    d3 = set_word(r->d[3], (uint16_t)d0);              /* 0x16BCE0 */
    d0 = set_word(d0, (uint16_t)(d0 - rd16(m, a4 + 0x004Au)));
    r->d[0] = d0;
    r->d[3] = d3;
    if ((int16_t)(d0 & 0xFFFFu) > 2)                  /* 0x16BCE6 bgt.w */
        goto end;

    r->d[0] = d2;                                     /* 0x16BCEE */
    r->d[1] = d3;
    code = h_BD546(m, r);                             /* 0x16BCF2 */
    if (code != EA_BIT)                               /* 0x16BCF8 bge.w */
        goto end;

    d0 = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x00C0u) - 3u)); /* 0x16BCFC */
    d2 = d0;
    d1 = set_word(r->d[1], rd16(m, a4 + 0x004Au));     /* 0x16BD04 */
    r->d[0] = d0;
    r->d[1] = d1;
    h_BD8CE(m, r);                                    /* 0x16BD08 */
    d0 = r->d[0];
    wr16(m, a4 + 0x00CEu, (uint16_t)d0);              /* 0x16BD0E */
    r->d[0] = d2;                                     /* 0x16BD12 */
    r->d[1] = d0;
    code = h_BD546(m, r);                             /* 0x16BD16 */
    if (!(code == EA_HIT || code == EA_HIT2))         /* 0x16BD1C ble.w */
        goto end;

    wr32(m, a4 + 0x00C8u, r->a[0]);                   /* 0x16BD20 */
    d0 = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x00C0u) - 0x23u)); /* 0x16BD24 */
    d1 = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x004Au) - 3u)); /* 0x16BD2C */
    r->d[0] = d0;
    r->d[1] = d1;
    code = h_BD546(m, r);                             /* 0x16BD32 */
    if (code != EA_Z)                                 /* 0x16BD38 bne.b */
        goto L_bd6a;
    d0 = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x00C0u) - 0x23u)); /* 0x16BD3A */
    wr16(m, a5 + 0x4E18u, (uint16_t)d0);              /* 0x16BD42 */
    d1 = set_word(r->d[1], rd16(m, a4 + 0x004Au));     /* 0x16BD46 */
    r->d[0] = d0;
    r->d[1] = d1;
    h_BD642(m, r);                                    /* 0x16BD4A */
    d0 = r->d[0];
    if ((uint16_t)d0 == 0x7FFFu)                      /* 0x16BD50 beq */
        goto L_bd6a;
    d0 = set_word(d0, rd16(m, a5 + 0x4E18u));          /* 0x16BD56 */
    r->d[0] = d0;
    if ((int16_t)(d0 & 0xFFFFu) <=
        (int16_t)rd16(m, r->a[0]))                    /* 0x16BD5A ble */
        goto L_bd6a;
    wr16(m, a4 + 0x00C0u, rd16(m, r->a[0]));          /* 0x16BD5E */
    wr16(m, a4 + 0x00C4u, rd16(m, r->a[0] + 0x04u));  /* 0x16BD62 */
    goto L_bd76;

L_bd6a:
    wr16(m, a4 + 0x00C0u, (uint16_t)(rd16(m, a4 + 0x00C0u) - 0x20u)); /* 0x16BD6A */
    wr16(m, a4 + 0x00C4u, 0xFFFFu);                   /* 0x16BD70 */

L_bd76:
    {
        uint32_t a0 = rd32(m, a4 + 0x0020u);          /* 0x16BD76 */
        r->a[3] = rd32(m, a0);                        /* 0x16BD7A movea.l (a0)+,a3 */
        a0 += 4u;
        wr32(m, a0 - 4u, 0u);                         /* 0x16BD7C clr.l -4(a0) */
        wr32(m, a4 + 0x0020u, a0);                    /* 0x16BD80 */
        r->a[0] = a0;
        push_long(m, r, 0x16BD88u);                   /* 0x16BD84 bsr.w */
        h_16AFE8(m, r);
    }

end:
    r->a[7] += 4u;                                    /* 0x16BD88 rts */
    return 0;
}
