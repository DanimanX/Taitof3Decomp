/* ROM 0x02808E: aim at nearest active player (clamped) and store velocity in A4+0x20/A4+0x24 */
#include "gl_auto.h"

/* ROM 0x03A8F0: pick nearest active player slot (A1 = -0x34EC(A5) or -0x33EC(A5)) */
static int sub_03A8F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t flg = rd8(m, a5 - 0x34EEu);            /* 0x03A8F0 move.b -$34ee(a5),d4 */
    uint16_t d4w;

    r->d[4] = (r->d[4] & 0xFFFFFF00u) | flg;
    if (flg == 0u || (flg & 2u) == 0u) {           /* 0x03A8F4..0x03A8FA */
        r->a[1] = a5 - 0x34ECu;                    /* 0x03A92A lea.l -$34ec(a5),a1 */
        r->a[7] += 4u;
        return 0;
    }
    if ((flg & 1u) == 0u) {                        /* 0x03A8FC..0x03A900 (no capture reaches it yet, not counted) */
        r->a[1] = a5 - 0x33ECu;                    /* 0x03A930 */
        r->a[7] += 4u;
        return 0;
    }

    r->a[7] -= 8u;                                 /* 0x03A902 (no capture reaches it yet, not counted) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    r->d[2] = rd32(m, a5 - 0x34E4u);
    r->d[3] = rd32(m, a5 - 0x34E0u);
    push_long(m, r, 0x0003A912u);
    Gl_00B7B6(m, r);
    d4w = (uint16_t)r->d[1];
    r->d[4] = set_word(r->d[4], d4w);
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[2] = rd32(m, a5 - 0x33E4u);
    r->d[3] = rd32(m, a5 - 0x33E0u);
    push_long(m, r, 0x0003A924u);
    Gl_00B7B6(m, r);
    if ((uint16_t)r->d[1] <= d4w) {
        r->a[1] = a5 - 0x33ECu;
        r->a[7] += 4u;
        return 0;
    }
    r->d[1] = set_word(r->d[1], d4w);
    r->a[1] = a5 - 0x34ECu;
    r->a[7] += 4u;
    return 0;
}

static int trig_lookup(const f3mem_t *m, f3regs_t *r, uint32_t tbl_base)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0x00FFu);

    r->a[0] = tbl_base;                            /* lea.l tbl(pc),a0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, tbl_base + (uint32_t)idx * 2u);
    r->a[7] += 4u;                                 /* rts */
    return 0;
}

int Gl_02808E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a1;
    int32_t d2, d3, d0, d1;

    r->d[0] = rd32(m, a4 + 4u);                    /* 0x02808E movem.l $4(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 8u);
    push_long(m, r, 0x0002809Au);                  /* 0x028094 jsr $3a8f0.l */
    if (sub_03A8F0(m, r) < 0) {
        return -1;
    }

    r->d[0] = rd32(m, a4 + 4u);                    /* 0x02809A movem.l $4(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 8u);
    a1 = r->a[1];
    d2 = (int32_t)rd32(m, a1 + 8u);                /* 0x0280A0 movem.l $8(a1),d2-d3 */
    d3 = (int32_t)rd32(m, a1 + 0x0Cu);

    if (d3 >= 0x00006000) {                        /* 0x0280A6..0x0280AC */
        d3 = 0x00006000;                           /* 0x0280AE */
    }
    if (d3 <= -0x00006000) {                       /* 0x0280B4..0x0280BA */
        d3 = -0x00006000;                          /* 0x0280BC */
    }
    d2 -= (int32_t)rd32(m, a5 - 0x2968u);          /* 0x0280C2 sub.l -$2968(a5),d2 */
    if (d2 >= 0x00003000) {                        /* 0x0280C6..0x0280CC */
        d2 = 0x00003000;                           /* 0x0280CE */
    }
    if (d2 <= -0x00003000) {                       /* 0x0280D4..0x0280DA */
        d2 = -0x00003000;                          /* 0x0280DC */
    }
    d2 += (int32_t)rd32(m, a5 - 0x2968u);          /* 0x0280E2 add.l -$2968(a5),d2 */
    r->d[2] = (uint32_t)d2;
    r->d[3] = (uint32_t)d3;

    push_long(m, r, 0x000280ECu);                  /* 0x0280E6 jsr $afa4.l */
    Gl_00AFA4(m, r);

    r->d[2] = set_word(r->d[2], (uint16_t)r->d[0]); /* 0x0280EC move.w d0,d2 */
    push_long(m, r, 0x000280F4u);                  /* 0x0280EE jsr $9e5e.l */
    trig_lookup(m, r, 0x00009F76u);
    d0 = (int32_t)r->d[0] >> 5;                    /* 0x0280F4 asr.l #$5,d0 */
    d1 = d0 >> 2;                                  /* 0x0280F6..0x0280F8 */
    d0 -= d1;                                      /* 0x0280FA sub.l d1,d0 */
    wr32(m, a4 + 0x20u, (uint32_t)d0);             /* 0x0280FC move.l d0,$20(a4) */

    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]); /* 0x028100 move.w d2,d0 */
    push_long(m, r, 0x00028108u);                  /* 0x028102 jsr $9e4e.l */
    trig_lookup(m, r, 0x00009EF6u);
    d0 = (int32_t)r->d[0] >> 5;                    /* 0x028108 asr.l #$5,d0 */
    d1 = d0 >> 2;                                  /* 0x02810A..0x02810C */
    d0 -= d1;                                      /* 0x02810E sub.l d1,d0 */
    r->d[0] = (uint32_t)d0;
    r->d[1] = (uint32_t)d1;
    wr32(m, a4 + 0x24u, (uint32_t)d0);             /* 0x028110 move.l d0,$24(a4) */
    r->a[7] += 4u;                                 /* 0x028114 rts */
    return 0;
}
