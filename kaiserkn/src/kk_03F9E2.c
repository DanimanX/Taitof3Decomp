/* ROM 0x03F9E2: initialize match/continue screen state and wait for player start or timer expiry. */
#include "kk_auto.h"

static int yield_frame(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t resume)
{
    push_word(m, r, frames);
    push_long(m, r, resume);
    r->pc = 0x000A86u;
    return 0;
}

/* ROM 0x001FC6: fill D1/2 words at A0 with D0.w. */
static int sKk_001FC6(const f3mem_t *m, f3regs_t *r)
{
    uint16_t fill = (uint16_t)(r->d[0] & 0xFFFFu);
    uint32_t d1 = r->d[1] >> 1;
    uint16_t cnt = (uint16_t)((d1 & 0xFFFFu) - 1u);
    uint32_t a0 = r->a[0];

    for (;;) {
        wr16(m, a0, fill);
        a0 += 2u;
        cnt = (uint16_t)(cnt - 1u);
        if (cnt == 0xFFFFu)
            break;
    }
    r->d[1] = (d1 & 0xFFFF0000u) | 0xFFFFu;
    r->a[0] = a0;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x001FC4: clear D1 bytes (D1/2 words) at A0. */
static int sKk_001FC4(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] &= 0xFFFF0000u;
    return sKk_001FC6(m, r);
}

/* ROM 0x0025CA: mask D1/2 words at A0 with 0xFE00. */
static int sKk_0025CA(const f3mem_t *m, f3regs_t *r)
{
    uint16_t mask = 0xFE00u;
    uint32_t d1 = r->d[1] >> 1;
    uint16_t cnt = (uint16_t)((d1 & 0xFFFFu) - 1u);
    uint32_t a0 = r->a[0];

    r->d[0] = set_word(r->d[0], mask);
    for (;;) {
        wr16(m, a0, (uint16_t)(rd16(m, a0) & mask));
        a0 += 2u;
        cnt = (uint16_t)(cnt - 1u);
        if (cnt == 0xFFFFu)
            break;
    }
    r->d[1] = (d1 & 0xFFFF0000u) | 0xFFFFu;
    r->a[0] = a0;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0024D6: clear playfield 0 (0x610000) and line scroll 0 (0x62A000). */
static int sKk_0024D6(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00610000u;
    r->d[1] = 0x00001000u;
    push_long(m, r, 0x000024E8u);
    sKk_001FC4(m, r);
    r->a[0] = 0x0062A000u;
    r->d[1] = 0x00000200u;
    r->d[0] = set_word(r->d[0], 0x003Fu);
    return sKk_001FC6(m, r);
}

/* ROM 0x0024FE: clear playfield 1 (0x611000) and line scroll 1 (0x62A200). */
static int sKk_0024FE(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00611000u;
    r->d[1] = 0x00001000u;
    push_long(m, r, 0x00002510u);
    sKk_001FC4(m, r);
    r->a[0] = 0x0062A200u;
    r->d[1] = 0x00000200u;
    r->d[0] = set_word(r->d[0], 0x003Fu);
    return sKk_001FC6(m, r);
}

/* ROM 0x002526: clear playfield 2 (0x612000), line scroll 2 (0x62A400), and line RAM. */
static int sKk_002526(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00612000u;
    r->d[1] = 0x00001000u;
    push_long(m, r, 0x00002538u);
    sKk_001FC4(m, r);
    r->a[0] = 0x0062A400u;
    r->d[1] = 0x00000200u;
    r->d[0] = set_word(r->d[0], 0x003Fu);
    push_long(m, r, 0x0000254Eu);
    sKk_001FC6(m, r);
    r->a[0] = 0x00624400u;
    r->d[1] = 0x00000200u;
    push_long(m, r, 0x0000255Eu);
    sKk_0025CA(m, r);
    r->a[0] = (uint32_t)(0x00628400 + (int16_t)rd16(m, r->a[5] - 0x7EF8u));
    r->d[0] = set_word(r->d[0], 0x0080u);
    r->d[1] = 0x000001C0u;
    return sKk_001FC6(m, r);
}

/* ROM 0x002578: clear playfield 3 (0x613000), line scroll 3 (0x62A600), and line RAM. */
static int sKk_002578(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00613000u;
    r->d[1] = 0x00001000u;
    push_long(m, r, 0x0000258Au);
    sKk_001FC4(m, r);
    r->a[0] = 0x0062A600u;
    r->d[1] = 0x00000200u;
    r->d[0] = set_word(r->d[0], 0x003Fu);
    push_long(m, r, 0x000025A0u);
    sKk_001FC6(m, r);
    r->a[0] = 0x00624600u;
    r->d[1] = 0x00000200u;
    push_long(m, r, 0x000025B0u);
    sKk_0025CA(m, r);
    r->a[0] = (uint32_t)(0x00628600 + (int16_t)rd16(m, r->a[5] - 0x7EF8u));
    r->d[0] = set_word(r->d[0], 0x0080u);
    r->d[1] = 0x000001C0u;
    return sKk_001FC6(m, r);
}

/* ROM 0x00262A: clear playfields 0..3 and text layer. */
static int sKk_00262A(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0000262Eu);
    sKk_0024D6(m, r);
    push_long(m, r, 0x00002632u);
    sKk_0024FE(m, r);
    push_long(m, r, 0x00002636u);
    sKk_002526(m, r);
    push_long(m, r, 0x0000263Au);
    sKk_002578(m, r);
    push_long(m, r, 0x0000263Eu);
    if (Kk_0025DA(m, r) < 0)
        return -1;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x04CCD6 (inlined up to its first yield at 0x000A86): load palette table for stage A5+0x45AC and yield. */
static int s_04CCD6_to_yield(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2, a3;
    uint16_t d0w, d2w;

    push_long(m, r, r->a[3]);                                      /* 0x04CCD6 movem.l d2-d3/a2-a3, -(a7) */
    push_long(m, r, r->a[2]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    d0w = rd16(m, r->a[5] + 0x45ACu);                              /* 0x04CCDA move.w $45ac(a5), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    a2 = 0x0004CBDCu + (uint32_t)(int32_t)(int16_t)d0w * 8u;       /* 0x04CCDE lea.l $fefc(a16, d0.w*8), a2 (base 0x04CBDC) */
    r->a[2] = a2;
    r->d[2] = 0xFFFFFFFFu;                                         /* 0x04CCE4 moveq #$ff, d2 */
    a3 = a2 + (uint32_t)(int32_t)(int16_t)rd16(m, a2);             /* 0x04CCE6..0x04CCE8 movea.l a2, a3 ; adda.w (a3), a3 */
    r->a[3] = a3;
    r->d[0] = set_word(r->d[0], 0x0E00u);                          /* 0x04CCEA move.w #$e00, d0 */
    push_long(m, r, 0x0004CCF0u);                                  /* 0x04CCEE bsr.b $4cd1a */
    /* 0x04CD1A */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                   /* 0x04CD1A swap d0 */
    d0w = rd16(m, a3);                                             /* 0x04CD1C move.w (a3)+, d0 */
    a3 += 2u;
    r->a[3] = a3;
    r->d[0] = set_word(r->d[0], d0w);
    if ((int16_t)d0w < 0) {                                        /* 0x04CD1E bmi.b $4cd58 */
        /* 0x04CD58 (not counted: impossible, the first list of every stage has tiles) */
        return -1;
    }
    push_long(m, r, 0x0004CD24u);                                  /* 0x04CD20 jsr $2964.w */
    if (Kk_002964(m, r) < 0) {
        return -1;
    }
    d2w = (uint16_t)r->d[0];                                       /* 0x04CD24 move.w d0, d2 */
    d2w = (uint16_t)(d2w + 1u);                                    /* 0x04CD26 addq.w #$1, d2 */
    d2w = (uint16_t)(d2w >> 5);                                    /* 0x04CD28 lsr.w #$5, d2 */
    d2w = (uint16_t)(d2w - 1u);                                    /* 0x04CD2A subq.w #$1, d2 */
    r->d[2] = set_word(r->d[2], d2w);
    r->d[0] = set_word(r->d[0], 0x001Fu);                          /* 0x04CD2C move.w #$1f, d0 */
    push_word(m, r, 1u);                                           /* 0x04CD30 move.w #$1, -(a7) */
    push_long(m, r, 0x0004CD38u);                                  /* 0x04CD34 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}

/* 0x040040: a second player joins: raise A5+0x4560 and yield (the rest belongs to the join sequence) */
static int tail_040040(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, r->a[5] + 0x4560u, 0xFFu);                                   /* 0x040040 st $4560(a5) */
    push_word(m, r, 0x0001u);                                           /* 0x040044 move.w #$1,-(a7) */
    push_long(m, r, 0x0004004Cu); r->pc = 0x00000A86u; return 0;        /* 0x040048 jsr $a86.w */
}

/* 0x03FF26: leave the intro at once: reset the round flags, then the task-killing chain of 0x03FF6E */
static int tail_03FF26(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, r->a[5] + 0x4557u, 0u);                                      /* 0x03FF26 sf $4557(a5) */
    wr8(m, r->a[5] + 0x139Fu, 0u);                                      /* 0x03FF2A sf $139f(a5) */
    wr8(m, r->a[5] + 0x13A1u, 0u);                                      /* 0x03FF2E sf $13a1(a5) */
    wr8(m, r->a[5] + 0x45B0u, 0u);                                      /* 0x03FF32 sf $45b0(a5) */
    wr8(m, r->a[5] + 0x45B2u, 0u);                                      /* 0x03FF36 sf $45b2(a5) */
    if (rd8(m, r->a[5] + 0x45BAu) != 0u) goto L_03FF46;                 /* 0x03FF3A tst.b $45ba(a5); 0x03FF3E bne $3ff46 */
    if (rd8(m, r->a[5] + 0x4563u) == 0u) goto L_03FF60;                 /* 0x03FF40 tst.b $4563(a5); 0x03FF44 beq $3ff60 */
L_03FF46:
    r->d[5] = 0x0000003Eu;                                              /* 0x03FF46 moveq #$3e,d5 */
    if (rd8(m, r->a[5] - 0x7EFAu) == 0u) goto L_03FF52;                 /* 0x03FF48 tst.b -$7efa(a5); 0x03FF4C beq $3ff52 */
    r->d[5] = set_word(r->d[5], 0x01C0u);                               /* 0x03FF4E move.w #$1c0,d5 */
L_03FF52:
    r->a[0] = 0x0062B200u;                                              /* 0x03FF52 lea $62b200.l,a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[5];           /* 0x03FF58 adda.w d5,a0 */
    wr16(m, r->a[0], 0u);                                               /* 0x03FF5A clr.w (a0) */
    wr16(m, r->a[0] + 0x400u, 0u);                                      /* 0x03FF5C clr.w $400(a0) */
L_03FF60:
    push_long(m, r, 0x0003FF66u); if (Kk_00276A(m, r) < 0) return -1;   /* 0x03FF60 jsr $276a.l */
    push_word(m, r, 0x000Au);                                           /* 0x03FF66 move.w #$a,-(a7) */
    push_long(m, r, 0x0003FF6Eu);   /* 0x03FF6A jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->pc = 0x0003FF6Eu;
    return Kk_03FF6E(m, r);
}

int Kk_03F9E2(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x03FF26u: return tail_03FF26(m, r);
    case 0x0003F9E2u:
        goto L_03F9E2;
    case 0x0003FBEAu:
        goto L_03FBEA;
    case 0x0003FC0Eu:
        goto L_03FC0E;
    case 0x0003FC4Cu:
        goto L_03FC4C;
    case 0x0003FC8Eu:
        goto L_03FC8E;
    case 0x0003FEC8u:
        goto L_03FEC8;
    case 0x0003FE78u:
        goto L_03FE78;
    case 0x0003F9E6u:
        goto L_03F9E6;
    case 0x0003FA00u:
        goto L_03FA00;
    default:
        return -1;
    }

L_03F9E2:
    /* 0x03F9E2..0x03FA00 */
    wr8(m, a5 + 0x45B7u, 0u);
L_03F9E6:
    wr16(m, a5 + 0x45AEu, rd16(m, a5 + 0x45ACu));
    r->d[1] = set_word(r->d[1], rd16(m, a5 + 0x4554u));
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x13A6u));
    wr16(m, a5 + 0x4554u, (uint16_t)r->d[0]);
    if ((uint16_t)r->d[1] != (uint16_t)r->d[0])
        wr8(m, a5 + 0x4556u, 0xFFu);
L_03FA00:
    wr16(m, a5 + 0x13A4u, 0u);
    /* 0x03FA04..0x03FA34 */
    wr8(m, a5 + 0x455Cu, 0u);
    wr8(m, a5 + 0x455Du, 0u);
    wr8(m, a5 + 0x4560u, 0u);
    wr8(m, a5 + 0x455Eu, 0u);
    wr8(m, a5 + 0x4562u, 0u);
    wr8(m, a5 + 0x4563u, 0u);
    wr8(m, a5 + 0x4564u, 0u);
    wr8(m, a5 + 0x45B5u, 0u);
    wr8(m, a5 + 0x45B8u, 0u);
    wr8(m, a5 + 0x45B9u, 0u);
    wr8(m, a5 + 0x45BAu, 0u);
    wr16(m, a5 - 0x1E96u, 0u);
    wr16(m, a5 - 0x1E90u, 0u);
    /* 0x03FA38..0x03FA4A */
    r->d[7] = 0x10u;
    do {
        push_long(m, r, 0x0003F642u);
        push_word(m, r, 0x0015u);
        push_long(m, r, 0x0003FA48u);
        if (Kk_000C56(m, r) < 0)
            return -1;
        r->a[7] += 6u;
        r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));
    } while ((uint16_t)r->d[7] != 0xFFFFu);
    /* 0x03FA4E..0x03FA56 */
    push_word(m, r, 0x0015u);
    push_long(m, r, 0x0003FA56u);
    r->pc = 0x000B98u;
    if (Kk_000B98(m, r) < 0)
        return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;
    /* 0x03FA58..0x03FA9A */
    wr8(m, a5 + 0x455Fu, 0u);
    if (rd8(m, a5 + 0x13CCu) != 0u) {
        r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x139Fu));
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a5 + 0x139Bu);
        if ((uint16_t)r->d[0] != 0u) {
            if ((uint16_t)r->d[0] <= 0x00FFu && rd8(m, a5 + 0x13A1u) != 0u) {
                wr8(m, a5 + 0x455Fu, 0xFFu);
            } else {
                r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x13A1u));
                r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a5 + 0x139Cu);
                if ((uint16_t)r->d[0] != 0u && (uint16_t)r->d[0] <= 0x00FFu && rd8(m, a5 + 0x139Fu) != 0u)
                    wr8(m, a5 + 0x455Fu, 0xFFu);
            }
        }
    }
    /* 0x03FA9C..0x03FB0D */
    wr8(m, a5 + 0x4558u, 0u);
    if (rd8(m, a5 + 0x139Fu) != 0u) {
        wr8(m, a5 + 0x455Au, 0u);
        wr16(m, a5 + 0x454Cu, 0u);
        if (rd8(m, a5 + 0x45B0u) != 0u)
            wr16(m, a5 + 0x454Cu, rd16(m, a5 + 0x4550u));
        wr8(m, a5 + 0x4558u, 1u);
    } else if (rd8(m, a5 + 0x139Bu) != 0u) {
        wr8(m, a5 + 0x4558u, 1u);
    } else {
        wr8(m, a5 + 0x455Au, 0u);
        if ((int8_t)rd8(m, a5 + 0x4557u) >= 0) {
            wr8(m, a5 + 0x4558u, 0xFFu);
            r->d[1] = set_word(r->d[1], rd16(m, a5 + 0x13A6u));
            r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x456Cu + (uint32_t)((int16_t)r->d[1] * 2)));
            wr16(m, a5 + 0x454Cu, rd16(m, 0x0003F32Cu + (uint32_t)((int16_t)r->d[0] * 2)));
            if (rd8(m, a5 + 0x4556u) != 0u && (uint16_t)r->d[1] <= 9u) {
                r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));
                if ((uint16_t)r->d[1] == 0u) {
                    wr16(m, a5 + 0x454Cu, 0u);
                } else {
                    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x456Cu + (uint32_t)((int16_t)r->d[1] * 2)));
                    wr16(m, a5 + 0x454Cu, rd16(m, 0x0003F32Cu + (uint32_t)((int16_t)r->d[0] * 2)));
                }
            }
        }
    }
    /* 0x03FB0E..0x03FB83 */
    wr8(m, a5 + 0x4559u, 0u);
    if (rd8(m, a5 + 0x13A1u) != 0u) {
        wr8(m, a5 + 0x455Bu, 0u);
        wr16(m, a5 + 0x454Eu, 1u);
        if (rd8(m, a5 + 0x45B2u) != 0u)
            wr16(m, a5 + 0x454Eu, rd16(m, a5 + 0x4552u));
        wr8(m, a5 + 0x4559u, 1u);
    } else if (rd8(m, a5 + 0x139Cu) != 0u) {
        wr8(m, a5 + 0x4559u, 1u);
    } else {
        wr8(m, a5 + 0x455Bu, 0u);
        if ((int8_t)rd8(m, a5 + 0x4557u) >= 0) {
            wr8(m, a5 + 0x4559u, 0xFFu);
            r->d[1] = set_word(r->d[1], rd16(m, a5 + 0x13A6u));
            r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x456Cu + (uint32_t)((int16_t)r->d[1] * 2)));
            wr16(m, a5 + 0x454Eu, rd16(m, 0x0003F32Cu + (uint32_t)((int16_t)r->d[0] * 2)));
            if (rd8(m, a5 + 0x4556u) != 0u && (uint16_t)r->d[1] <= 9u) {
                r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));
                if ((uint16_t)r->d[1] == 0u) {
                    wr16(m, a5 + 0x454Eu, 1u);
                } else {
                    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x456Cu + (uint32_t)((int16_t)r->d[1] * 2)));
                    wr16(m, a5 + 0x454Eu, rd16(m, 0x0003F32Cu + (uint32_t)((int16_t)r->d[0] * 2)));
                }
            }
        }
    }
    /* 0x03FB84..0x03FBCD */
    wr8(m, a5 + 0x4561u, 0u);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, a5 + 0x139Fu) | rd8(m, a5 + 0x13A1u));
    if ((uint8_t)r->d[0] == 0u) {
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a5 + 0x139Bu);
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a5 + 0x139Cu);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[1] | r->d[2]);
        if ((uint8_t)r->d[0] != 0u) {
            if ((uint8_t)r->d[1] != 0u && (uint8_t)r->d[2] != 0u) {
                wr8(m, a5 + 0x4561u, 0xFFu);
            } else if ((int8_t)rd8(m, a5 + 0x4558u) < 0 || (int8_t)rd8(m, a5 + 0x4559u) < 0) {
                if (rd8(m, a5 + 0x4556u) == 0u || rd16(m, a5 + 0x13A6u) == 0x000Cu)
                    wr8(m, a5 + 0x4561u, 0xFFu);
                else
                    wr8(m, a5 + 0x4561u, 1u);
            }
        }
    }
    /* 0x03FBCE..0x03FBE6 */
    push_long(m, r, 0x0003FBD2u);
    if (Kk_0026BA(m, r) < 0)
        return -1;
    push_long(m, r, 0x0003FBD6u);
    if (sKk_00262A(m, r) < 0)
        return -1;
    push_long(m, r, 0x0003FBDAu);
    if (Kk_00268E(m, r) < 0)
        return -1;
    push_long(m, r, 0x0003FBDEu);
    if (Kk_0003D2(m, r) < 0)
        return -1;
    wr8(m, a5 - 0x7EA0u, 0u);
    return yield_frame(m, r, 1u, 0x0003FBEAu);

L_03FBEA:
    /* 0x03FBEA..0x03FC0A */
    r->a[7] += 2u;
    push_long(m, r, 0x0003FBF2u);
    if (Kk_00276A(m, r) < 0)
        return -1;
    push_word(m, r, 0x0009u);
    push_long(m, r, 0x0003FBFAu);
    if (Kk_000CD2(m, r) < 0)
        return -1;
    r->a[7] += 2u;
    push_word(m, r, 0x0005u);
    push_long(m, r, 0x0003FC04u);
    if (Kk_000CD2(m, r) < 0)
        return -1;
    r->a[7] += 2u;
    return yield_frame(m, r, 1u, 0x0003FC0Eu);

L_03FC0E:
    /* 0x03FC0E..0x03FC48 */
    r->a[7] += 2u;
    push_long(m, r, 0x000402C6u);
    push_word(m, r, 0x000Au);
    push_long(m, r, 0x0003FC1Eu);
    if (Kk_000CDC(m, r) < 0)
        return -1;
    r->a[7] += 6u;
    r->d[0] = 0x00F000F0u;
    r->d[1] = set_word(r->d[1], 0x006Fu);
    r->a[0] = 0x00626200u + (int16_t)rd16(m, a5 - 0x7EF8u);
    do {
        wr32(m, r->a[0], r->d[0]);
        r->a[0] += 4u;
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));
    } while ((uint16_t)r->d[1] != 0xFFFFu);
    push_word(m, r, 0x0016u);
    push_long(m, r, 0x0003FC42u);
    if (Kk_000C4C(m, r) < 0)
        return -1;
    r->a[7] += 2u;
    return yield_frame(m, r, 1u, 0x0003FC4Cu);

L_03FC4C:
    /* 0x03FC4C..0x03FC8A */
    r->a[7] += 2u;
    wr16(m, a5 + 0x40DAu, 0x029Fu);
    wr16(m, a5 + 0x40E0u, 0x3300u);
    r->a[0] = 0x00620800u;
    r->d[0] = set_word(r->d[0], 0x000Bu);
    push_long(m, r, 0x0003FC6Au);
    if (Kk_029DA8(m, r) < 0)
        return -1;
    wr8(m, a5 + 0x40D8u, 0x0Bu);
    push_long(m, r, 0x0003FC76u);
    if (Kk_0439CC(m, r) < 0)
        return -1;
    push_long(m, r, 0x0003F4C2u);
    push_word(m, r, 0x0003u);
    push_long(m, r, 0x0003FC84u);
    if (Kk_000C56(m, r) < 0)
        return -1;
    r->a[7] += 6u;
    return yield_frame(m, r, 1u, 0x0003FC8Eu);

L_03FC8E:
    /* 0x03FC8E..0x03FCC5 */
    r->a[7] += 2u;
    push_word(m, r, 0x000Fu);
    push_long(m, r, 0x0003FC98u);
    if (Kk_000C4C(m, r) < 0)
        return -1;
    r->a[7] += 2u;
    wr8(m, a5 + 0x4565u, 0u);
    if (rd8(m, a5 + 0x139Bu) == 0u) {
        push_word(m, r, 0x0011u);
        push_long(m, r, 0x0003FCACu);
        if (Kk_000BEA(m, r) < 0)
            return -1;
        r->a[7] += 2u;
    }
    if (rd8(m, a5 + 0x139Cu) == 0u) {
        push_word(m, r, 0x0012u);
        push_long(m, r, 0x0003FCBCu);
        if (Kk_000BEA(m, r) < 0)
            return -1;
        r->a[7] += 2u;
    }
    r->a[2] = a5 + 0x31CCu;
    r->a[3] = a5 + 0x33CCu;
    goto L_03FCC6;

L_03FE78:
    r->a[7] += 2u;                                                      /* 0x03FE78 addq.l #2,a7 */
    goto L_03FCC6;                                                      /* 0x03FE7A bra $3fcc6 */
L_03FCC6:
    if (rd8(m, r->a[5] + 0x139Bu) != 0u) goto L_03FD6E;                 /* 0x03FCC6 tst.b $139b(a5); 0x03FCCA bne $3fd6e */
    if (rd8(m, r->a[5] + 0x139Fu) == 0u) goto L_03FD6E;                 /* 0x03FCCE tst.b $139f(a5); 0x03FCD2 beq $3fd6e */
    if ((rd8(m, r->a[5] + 0x4565u) & 0x01u) != 0u) goto L_03FCF2;       /* 0x03FCD6 btst #0,$4565(a5); 0x03FCDC bne $3fcf2 */
    push_word(m, r, 0x0011u);                                           /* 0x03FCDE move.w #$11,-(a7) */
    push_long(m, r, 0x0003FCE6u);   /* 0x03FCE2 jsr $b98.w */
    r->pc = 0x000B98u;
    if (Kk_000B98(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                      /* 0x03FCE6 addq.l #2,a7 */
    push_long(m, r, 0x0003FCECu); if (Kk_0433C4(m, r) < 0) return -1;   /* 0x03FCE8 jsr $433c4(pc) */
    wr8(m, r->a[5] + 0x4565u, (uint8_t)(rd8(m, r->a[5] + 0x4565u) | 0x01u)); /* 0x03FCEC bset #0,$4565(a5) */
L_03FCF2:
    wr8(m, r->a[5] + 0x139Bu, 0xFFu);                                   /* 0x03FCF2 st $139b(a5) */
    if (rd8(m, r->a[5] + 0x45B0u) != 0u) goto L_03FD36;                 /* 0x03FCF6 tst.b $45b0(a5); 0x03FCFA bne $3fd36 */
    wr32(m, r->a[2] + 0xE0u, 0u);                                       /* 0x03FCFC clr.l $e0(a2) */
    wr8(m, r->a[2] + 0xF2u, 0u);                                        /* 0x03FD00 sf $f2(a2) */
    wr8(m, r->a[2] + 0xF3u, 0u);                                        /* 0x03FD04 sf $f3(a2) */
    wr8(m, r->a[2] + 0xF4u, 0u);                                        /* 0x03FD08 sf $f4(a2) */
    if (rd8(m, r->a[5] + 0x139Cu) != 0u) goto L_03FD24;                 /* 0x03FD0C tst.b $139c(a5); 0x03FD10 bne $3fd24 */
    push_word(m, r, rd16(m, r->a[5] + 0x13A6u));                        /* 0x03FD12 move.w $13a6(a5),-(a7) */
    r->a[7] -= 2u; wr8(m, r->a[7], 0x00u);                              /* 0x03FD16 move.b #$0,-(a7) */
    push_long(m, r, 0x0003FD20u); if (Kk_09744C(m, r) < 0) return -1;   /* 0x03FD1A jsr $9744c.l */
    r->a[7] += 4u;                                                      /* 0x03FD20 addq.l #4,a7 */
    goto L_03FD54;                                                      /* 0x03FD22 bra $3fd54 */
L_03FD24:
    push_word(m, r, rd16(m, r->a[5] + 0x13A6u));                        /* 0x03FD24 move.w $13a6(a5),-(a7) */
    r->a[7] -= 2u; wr8(m, r->a[7], 0x00u);                              /* 0x03FD28 move.b #$0,-(a7) */
    push_long(m, r, 0x0003FD32u); if (Kk_0974B4(m, r) < 0) return -1;   /* 0x03FD2C jsr $974b4.l */
    r->a[7] += 4u;                                                      /* 0x03FD32 addq.l #4,a7 */
    goto L_03FD4C;                                                      /* 0x03FD34 bra $3fd4c */
L_03FD36:
    push_word(m, r, rd16(m, r->a[5] + 0x13A6u));                        /* 0x03FD36 move.w $13a6(a5),-(a7) */
    r->a[7] -= 2u; wr8(m, r->a[7], 0x00u);                              /* 0x03FD3A move.b #$0,-(a7) */
    push_long(m, r, 0x0003FD44u); if (Kk_097480(m, r) < 0) return -1;   /* 0x03FD3E jsr $97480.l */
    r->a[7] += 4u;                                                      /* 0x03FD44 addq.l #4,a7 */
    if (rd8(m, r->a[5] + 0x139Cu) == 0u) goto L_03FD50;                 /* 0x03FD46 tst.b $139c(a5); 0x03FD4A beq $3fd50 */
L_03FD4C:
    wr32(m, r->a[3] + 0xE0u, rd32(m, r->a[3] + 0xE0u) + 0x00000001u);   /* 0x03FD4C addq.l #1,$e0(a3) */
L_03FD50:
    wr32(m, r->a[2] + 0xE0u, rd32(m, r->a[2] + 0xE0u) + 0x00000001u);   /* 0x03FD50 addq.l #1,$e0(a2) */
L_03FD54:
    if (rd8(m, r->a[5] + 0x4557u) == 0u) goto L_03FD60;                 /* 0x03FD54 tst.b $4557(a5); 0x03FD58 beq $3fd60 */
    if (rd8(m, r->a[5] + 0x455Bu) == 0u) goto L_03FD6E;                 /* 0x03FD5A tst.b $455b(a5); 0x03FD5E beq $3fd6e */
L_03FD60:
    if ((int8_t)rd8(m, r->a[5] + 0x455Fu) < 0) goto L_03FD6E;           /* 0x03FD60 tst.b $455f(a5); 0x03FD64 bmi $3fd6e */
    if (rd8(m, r->a[5] + 0x139Cu) != 0u) return tail_040040(m, r);      /* 0x03FD66 tst.b $139c(a5); 0x03FD6A bne $40040 */
L_03FD6E:
    if (rd8(m, r->a[5] + 0x139Cu) != 0u) goto L_03FE16;                 /* 0x03FD6E tst.b $139c(a5); 0x03FD72 bne $3fe16 */
    if (rd8(m, r->a[5] + 0x13A1u) == 0u) goto L_03FE16;                 /* 0x03FD76 tst.b $13a1(a5); 0x03FD7A beq $3fe16 */
    if ((rd8(m, r->a[5] + 0x4565u) & 0x02u) != 0u) goto L_03FD9A;       /* 0x03FD7E btst #1,$4565(a5); 0x03FD84 bne $3fd9a */
    push_word(m, r, 0x0012u);                                           /* 0x03FD86 move.w #$12,-(a7) */
    push_long(m, r, 0x0003FD8Eu);   /* 0x03FD8A jsr $b98.w */
    r->pc = 0x000B98u;
    if (Kk_000B98(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                      /* 0x03FD8E addq.l #2,a7 */
    push_long(m, r, 0x0003FD94u); if (Kk_0433E2(m, r) < 0) return -1;   /* 0x03FD90 jsr $433e2(pc) */
    wr8(m, r->a[5] + 0x4565u, (uint8_t)(rd8(m, r->a[5] + 0x4565u) | 0x02u)); /* 0x03FD94 bset #1,$4565(a5) */
L_03FD9A:
    wr8(m, r->a[5] + 0x139Cu, 0xFFu);                                   /* 0x03FD9A st $139c(a5) */
    if (rd8(m, r->a[5] + 0x45B2u) != 0u) goto L_03FDDE;                 /* 0x03FD9E tst.b $45b2(a5); 0x03FDA2 bne $3fdde */
    wr32(m, r->a[3] + 0xE0u, 0u);                                       /* 0x03FDA4 clr.l $e0(a3) */
    wr8(m, r->a[3] + 0xF2u, 0u);                                        /* 0x03FDA8 sf $f2(a3) */
    wr8(m, r->a[3] + 0xF3u, 0u);                                        /* 0x03FDAC sf $f3(a3) */
    wr8(m, r->a[3] + 0xF4u, 0u);                                        /* 0x03FDB0 sf $f4(a3) */
    if (rd8(m, r->a[5] + 0x139Bu) != 0u) goto L_03FDCC;                 /* 0x03FDB4 tst.b $139b(a5); 0x03FDB8 bne $3fdcc */
    push_word(m, r, rd16(m, r->a[5] + 0x13A6u));                        /* 0x03FDBA move.w $13a6(a5),-(a7) */
    r->a[7] -= 2u; wr8(m, r->a[7], 0x01u);                              /* 0x03FDBE move.b #$1,-(a7) */
    push_long(m, r, 0x0003FDC8u); if (Kk_09744C(m, r) < 0) return -1;   /* 0x03FDC2 jsr $9744c.l */
    r->a[7] += 4u;                                                      /* 0x03FDC8 addq.l #4,a7 */
    goto L_03FDFC;                                                      /* 0x03FDCA bra $3fdfc */
L_03FDCC:
    push_word(m, r, rd16(m, r->a[5] + 0x13A6u));                        /* 0x03FDCC move.w $13a6(a5),-(a7) */
    r->a[7] -= 2u; wr8(m, r->a[7], 0x01u);                              /* 0x03FDD0 move.b #$1,-(a7) */
    push_long(m, r, 0x0003FDDAu); if (Kk_0974B4(m, r) < 0) return -1;   /* 0x03FDD4 jsr $974b4.l */
    r->a[7] += 4u;                                                      /* 0x03FDDA addq.l #4,a7 */
    goto L_03FDF4;                                                      /* 0x03FDDC bra $3fdf4 */
L_03FDDE:
    push_word(m, r, rd16(m, r->a[5] + 0x13A6u));                        /* 0x03FDDE move.w $13a6(a5),-(a7) */
    r->a[7] -= 2u; wr8(m, r->a[7], 0x01u);                              /* 0x03FDE2 move.b #$1,-(a7) */
    push_long(m, r, 0x0003FDECu); if (Kk_097480(m, r) < 0) return -1;   /* 0x03FDE6 jsr $97480.l */
    r->a[7] += 4u;                                                      /* 0x03FDEC addq.l #4,a7 */
    if (rd8(m, r->a[5] + 0x139Bu) == 0u) goto L_03FDF8;                 /* 0x03FDEE tst.b $139b(a5); 0x03FDF2 beq $3fdf8 */
L_03FDF4:
    wr32(m, r->a[2] + 0xE0u, rd32(m, r->a[2] + 0xE0u) + 0x00000001u);   /* 0x03FDF4 addq.l #1,$e0(a2) */
L_03FDF8:
    wr32(m, r->a[3] + 0xE0u, rd32(m, r->a[3] + 0xE0u) + 0x00000001u);   /* 0x03FDF8 addq.l #1,$e0(a3) */
L_03FDFC:
    if (rd8(m, r->a[5] + 0x4557u) == 0u) goto L_03FE08;                 /* 0x03FDFC tst.b $4557(a5); 0x03FE00 beq $3fe08 */
    if (rd8(m, r->a[5] + 0x455Au) == 0u) goto L_03FE16;                 /* 0x03FE02 tst.b $455a(a5); 0x03FE06 beq $3fe16 */
L_03FE08:
    if ((int8_t)rd8(m, r->a[5] + 0x455Fu) < 0) goto L_03FE16;           /* 0x03FE08 tst.b $455f(a5); 0x03FE0C bmi $3fe16 */
    if (rd8(m, r->a[5] + 0x139Bu) != 0u) return tail_040040(m, r);      /* 0x03FE0E tst.b $139b(a5); 0x03FE12 bne $40040 */
L_03FE16:
    wr8(m, r->a[5] + 0x455Fu, 0u);                                      /* 0x03FE16 sf $455f(a5) */
    if (rd8(m, r->a[5] + 0x455Eu) != 0u) goto L_03FE7E;                 /* 0x03FE1A tst.b $455e(a5); 0x03FE1E bne $3fe7e */
    if (rd8(m, r->a[5] + 0x4564u) == 0u) goto L_03FE70;                 /* 0x03FE22 tst.b $4564(a5); 0x03FE26 beq $3fe70 */
    if (rd8(m, r->a[5] + 0x139Bu) == 0u) goto L_03FE4C;                 /* 0x03FE28 tst.b $139b(a5); 0x03FE2C beq $3fe4c */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x138Eu));            /* 0x03FE2E move.w $138e(a5),d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x03FE32 swap d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x138Au));            /* 0x03FE34 move.w $138a(a5),d0 */
    r->d[1] = r->d[0];                                                  /* 0x03FE38 move.l d0,d1 */
    r->d[1] = (r->d[1] >> 8) | (r->d[1] << 24);                         /* 0x03FE3A ror.l #8,d1 */
    r->d[1] = ~r->d[1];                                                 /* 0x03FE3C not.l d1 */
    r->d[0] = r->d[0] | r->d[1];                                        /* 0x03FE3E or.l d1,d0 */
    r->d[0] = ~r->d[0];                                                 /* 0x03FE40 not.l d0 */
    r->d[0] = r->d[0] & 0x000700F0u;                                    /* 0x03FE42 andi.l #$700f0,d0 */
    if (r->d[0] != 0u) return tail_03FF26(m, r);                        /* 0x03FE48 bne $3ff26 */
L_03FE4C:
    if (rd8(m, r->a[5] + 0x139Cu) == 0u) goto L_03FE70;                 /* 0x03FE4C tst.b $139c(a5); 0x03FE50 beq $3fe70 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x1390u));            /* 0x03FE52 move.w $1390(a5),d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x03FE56 swap d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x138Cu));            /* 0x03FE58 move.w $138c(a5),d0 */
    r->d[1] = r->d[0];                                                  /* 0x03FE5C move.l d0,d1 */
    r->d[1] = (r->d[1] >> 8) | (r->d[1] << 24);                         /* 0x03FE5E ror.l #8,d1 */
    r->d[1] = ~r->d[1];                                                 /* 0x03FE60 not.l d1 */
    r->d[0] = r->d[0] | r->d[1];                                        /* 0x03FE62 or.l d1,d0 */
    r->d[0] = ~r->d[0];                                                 /* 0x03FE64 not.l d0 */
    r->d[0] = r->d[0] & 0x000700F0u;                                    /* 0x03FE66 andi.l #$700f0,d0 */
    if (r->d[0] != 0u) return tail_03FF26(m, r);                        /* 0x03FE6C bne $3ff26 */
L_03FE70:
    push_word(m, r, 0x0001u);                                           /* 0x03FE70 move.w #$1,-(a7) */
    push_long(m, r, 0x0003FE78u); r->pc = 0x00000A86u; return 0;        /* 0x03FE74 jsr $a86.w */
L_03FE7E:
    if (rd8(m, r->a[5] + 0x4563u) != 0u) return tail_03FF26(m, r);      /* 0x03FE7E tst.b $4563(a5); 0x03FE82 bne $3ff26 */
    wr8(m, r->a[5] + 0x4557u, 0u);                                      /* 0x03FE86 sf $4557(a5) */
    wr8(m, r->a[5] + 0x139Fu, 0u);                                      /* 0x03FE8A sf $139f(a5) */
    wr8(m, r->a[5] + 0x13A1u, 0u);                                      /* 0x03FE8E sf $13a1(a5) */
    wr8(m, r->a[5] + 0x45B0u, 0u);                                      /* 0x03FE92 sf $45b0(a5) */
    wr8(m, r->a[5] + 0x45B2u, 0u);                                      /* 0x03FE96 sf $45b2(a5) */
    push_long(m, r, 0x0003FEA0u); if (Kk_00276A(m, r) < 0) return -1;   /* 0x03FE9A jsr $276a.l */
    push_word(m, r, 0x000Au);                                           /* 0x03FEA0 move.w #$a,-(a7) */
    push_long(m, r, 0x0003FEA8u);   /* 0x03FEA4 jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                      /* 0x03FEA8 addq.l #2,a7 */
    push_word(m, r, 0x0014u);                                           /* 0x03FEAA move.w #$14,-(a7) */
    push_long(m, r, 0x0003FEB2u);   /* 0x03FEAE jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                      /* 0x03FEB2 addq.l #2,a7 */
    push_word(m, r, 0x0016u);                                           /* 0x03FEB4 move.w #$16,-(a7) */
    push_long(m, r, 0x0003FEBCu);   /* 0x03FEB8 jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                                      /* 0x03FEBC addq.l #2,a7 */
    wr8(m, r->a[5] + 0x45B5u, 0xFFu);                                   /* 0x03FEBE st $45b5(a5) */
    push_long(m, r, 0x0003FEC8u); push_long(m, r, 0x000509DEu); return s_04CCD6_to_yield(m, r);   /* 0x03FEC2 jsr $509d8.l */
L_03FEC8:                                                              /* $509d8 has returned */
    r->d[0] = 0u;                                                       /* 0x03FEC8 moveq #$0,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[5] + 0x32B4u);      /* 0x03FECA move.b $32b4(a5),d0 */
    wr16(m, r->a[5] + 0x3224u, rd16(m, 0x0003FEEAu + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u)); /* 0x03FECE move.w $3feea(pc,d0.w*2),$3224(a5) */
    ;                                                                   /* 0x03FED4 nop */
    ;                                                                   /* 0x03FED6 nop */
    r->d[0] = 0u;                                                       /* 0x03FED8 moveq #$0,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[5] + 0x34B4u);      /* 0x03FEDA move.b $34b4(a5),d0 */
    wr16(m, r->a[5] + 0x3424u, rd16(m, 0x0003FEEAu + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u)); /* 0x03FEDE move.w $3feea(pc,d0.w*2),$3424(a5) */
    ;                                                                   /* 0x03FEE4 nop */
    ;                                                                   /* 0x03FEE6 nop */
    goto L_03FF02;                                           /* 0x03FEE8 bra $3ff02 */
    /* DATA 0x03FEEA-0x03FF01: twelve words indexed by the character id at 0x03FECE and 0x03FEDE */
L_03FF02:
    push_word(m, r, 0x000Eu);                                           /* 0x03FF02 move.w #$e,-(a7) */
    push_long(m, r, 0x0003FF0Au); if (Kk_000BEA(m, r) < 0) return -1;   /* 0x03FF06 jsr $bea.w */
    r->a[7] += 2u;                                                      /* 0x03FF0A addq.l #2,a7 */
    push_long(m, r, 0x000401A6u);                                       /* 0x03FF0C move.l #$401a6,-(a7) */
    push_word(m, r, 0x0003u);                                           /* 0x03FF12 move.w #$3,-(a7) */
    push_long(m, r, 0x0003FF1Au); if (Kk_000CDC(m, r) < 0) return -1;   /* 0x03FF16 jsr $cdc.w */
    r->a[7] += 6u;                                                      /* 0x03FF1A addq.l #6,a7 */
    wr8(m, r->a[5] + 0x45B4u, 0u);                                      /* 0x03FF1C sf $45b4(a5) */
    wr8(m, r->a[5] + 0x45B6u, 0u);                                      /* 0x03FF20 sf $45b6(a5) */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;                                       /* 0x03FF24 rts */
}
