/* ROM 0x006A32: dispatch AI attack/guard decision handler via 12-entry jump table at 0x006A56. */
#include "kk_auto.h"

/* ROM 0x007408: read input edge bits 6..4 of A2+0x66/0x67 into D0.w. */
static void sKk_007408(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0 = (uint16_t)((rd8(m, a2 + 0x66u) >> 4) & 7u); /* 0x007408..0x007414 */
    uint16_t d1 = (uint16_t)((rd8(m, a2 + 0x67u) >> 4) & 7u); /* 0x00740C..0x007418 */

    d0 ^= d1;                                      /* 0x00741C eor.w d1, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->a[7] += 4u;                                 /* 0x00741E rts */
}

/* ROM 0x007420: read input edge bits 2..0 of A2+0x68/0x69 into D0.w. */
static void sKk_007420(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0 = (uint16_t)(rd8(m, a2 + 0x68u) & 7u); /* 0x007420..0x007428 */
    uint16_t d1 = (uint16_t)(rd8(m, a2 + 0x69u) & 7u); /* 0x007424..0x00742C */

    d0 ^= d1;                                      /* 0x007430 eor.w d1, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->a[7] += 4u;                                 /* 0x007432 rts */
}

/* ROM 0x007434: remap D7.w via ROM table at 0x007440. */
static void sKk_007434(const f3mem_t *m, f3regs_t *r)
{
    int16_t idx = (int16_t)((uint16_t)r->d[7] * 2u); /* 0x007434 add.w d7, d7 */
    uint16_t v = rd16(m, 0x007440u + (uint32_t)(int32_t)idx) & 0x00FFu; /* 0x007436..0x00743A */

    r->d[7] = (r->d[7] & 0xFFFF0000u) | v;
    r->a[7] += 4u;                                 /* 0x00743E rts */
}

/* 0x007450 (not run in this copy, not counted here: validated in another file): check bit 2 of upper nibble of A2+0x66/0x67, else lower nibble of A2+0x68/0x69. */
static void sKk_007450(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0 = (uint16_t)((rd8(m, a2 + 0x66u) >> 4) & 4u); /* 0x007450..0x00745C */
    uint16_t d1 = (uint16_t)((rd8(m, a2 + 0x67u) >> 4) & 4u); /* 0x007454..0x007460 */

    d0 ^= d1;                                      /* 0x007464 eor.w d1, d0 */
    if (d0 != 0u) {                                /* 0x007466 bne.b $746a */
        d0 = (uint16_t)(rd8(m, a2 + 0x68u) & 4u);  /* 0x00746A..0x007472 */
        d1 = (uint16_t)(rd8(m, a2 + 0x69u) & 4u);  /* 0x00746E..0x007476 */
        d0 ^= d1;                                  /* 0x00747A eor.w d1, d0 */
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->a[7] += 4u;                                 /* 0x007468 / 0x00747C rts */
}

/* ROM 0x00747E: check upper-nibble bits 2..1 == 6 on A2+0x66 and 0 on A2+0x67. */
static void sKk_00747E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0 = (uint16_t)((rd8(m, a2 + 0x66u) >> 4) & 6u);
    uint16_t d1 = (uint16_t)(rd8(m, a2 + 0x67u) >> 4);

    if (d0 != 6u) {
        r->d[0] = 0u;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        r->a[7] += 4u;
        return;
    }
    d1 &= 6u;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    if (d1 != 0u) {
        r->d[0] = 0u;
        r->a[7] += 4u;
        return;
    }
    d0 ^= d1;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[7] += 4u;
}

/* 0x00749E (not run in this copy, not counted here: validated in another file): check lower-nibble bits 2..1 == 6 on A2+0x68 and 0 on A2+0x69. */
static void sKk_00749E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0 = (uint16_t)(rd8(m, a2 + 0x68u) & 6u);
    uint16_t d1 = (uint16_t)rd8(m, a2 + 0x69u);

    if (d0 != 6u) {
        r->d[0] = 0u;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        r->a[7] += 4u;
        return;
    }
    d1 &= 6u;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    if (d1 != 0u) {
        r->d[0] = 0u;
        r->a[7] += 4u;
        return;
    }
    d0 ^= d1;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[7] += 4u;
}

/* 0x0074BE (not run in this copy, not counted here: validated in another file): return -1 if opponent A2+0x6C is free for throw/super, else 0. */
static void sKk_0074BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = rd32(m, r->a[2] + 0x6Cu);        /* 0x0074BE movea.l $6c(a2), a3 */
    uint8_t f0 = rd8(m, a3);

    r->a[3] = a3;
    if ((f0 & 0x80u) != 0u ||                      /* 0x0074C2 btst.b #$7, $0(a3) */
        ((f0 & 0x10u) != 0u && rd16(m, a3 + 0x1Au) != 0u) || /* 0x0074CA..0x0074D6 */
        (f0 & 0x04u) != 0u ||                      /* 0x0074D8 btst.b #$2, $0(a3) */
        rd16(m, a3 + 0xA6u) != 0u) {               /* 0x0074E0 tst.w $a6(a3) */
        r->d[0] = 0u;                              /* 0x0074EA moveq #$0, d0 */
    } else {
        r->d[0] = 0xFFFFFFFFu;                     /* 0x0074E6 moveq #$ff, d0 */
    }
    r->a[7] += 4u;                                 /* 0x0074E8 / 0x0074EC rts */
}

/* ROM 0x0077F0: match directional command sequence in A2+0x70 ring buffer. */
static void sKk_0077F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t opp_x = rd32(m, rd32(m, a2 + 0x6Cu) + 4u);
    uint32_t self_x = rd32(m, a2 + 4u);
    uint32_t a0 = r->a[0], a1 = r->a[1];
    uint32_t d0;
    uint32_t d1 = r->d[1];
    uint16_t w;

    if ((int32_t)opp_x <= (int32_t)self_x)
        a1 = a0;

    d0 = 7u;
    a0 = rd32(m, a2 + 0x70u);
    if (rd8(m, a2) & 0x80u)
        d0 = (d0 & 0xFFFF0000u) | 0x000Bu;

    for (;;) {
        uint8_t b = (uint8_t)(~rd8(m, a0)) & 0x0Fu;
        d1 = (d1 & 0xFFFFFF00u) | b;
        if (b == rd8(m, a1))
            break;
        a0 += 1u;
        w = (uint16_t)((uint16_t)d0 - 1u);
        d0 = (d0 & 0xFFFF0000u) | w;
        if (w == 0xFFFFu) {
            r->d[0] = d0;
            r->d[1] = d1;
            r->a[0] = a0;
            r->a[1] = a1;
            r->a[7] += 4u;
            return;
        }
    }

    a0 += 1u;
    a1 += 1u;
    d0 = 9u;
    for (;;) {
        uint8_t b = (uint8_t)(~rd8(m, a0)) & 0x0Fu;
        d1 = (d1 & 0xFFFFFF00u) | b;
        if (b == rd8(m, a1)) {
            a0 += 1u;
            a1 += 1u;
            d0 = 9u;
            if ((int8_t)rd8(m, a1) < 0) {
                r->d[0] = d0;
                r->d[1] = d1;
                r->a[0] = a0;
                r->a[1] = a1;
                r->a[7] += 4u;
                return;
            }
            continue;
        }
        a0 += 1u;
        w = (uint16_t)((uint16_t)d0 - 1u);
        d0 = (d0 & 0xFFFF0000u) | w;
        if (w == 0xFFFFu) {
            r->d[0] = d0;
            r->d[1] = d1;
            r->a[0] = a0;
            r->a[1] = a1;
            r->a[7] += 4u;
            return;
        }
    }
}

/* ROM 0x007882: shared charge-move checker (D1=forward bit, D2=back bit). */
static void sKk_007882(const f3mem_t *m, f3regs_t *r, uint32_t d1, uint32_t d2)
{
    uint32_t a2 = r->a[2];
    uint32_t a0;
    uint32_t d3 = r->d[3];
    uint32_t d4 = r->d[4];
    uint16_t d0 = (uint16_t)r->d[0];
    uint16_t w;

    if (rd8(m, a2 + 2u) & 0x80u) {
        r->d[0] = 0xFFFFFFFFu;
        r->d[1] = d1;
        r->d[2] = d2;
        r->a[7] += 4u;
        return;
    }

    d4 = (d4 & 0xFFFF0000u) | 7u;
    a0 = rd32(m, a2 + 0x70u);
    for (;;) {
        uint8_t b = (uint8_t)(~rd8(m, a0));
        d3 = (d3 & 0xFFFFFF00u) | b;
        if ((d3 >> (d2 & 31u)) & 1u)
            break;
        a0 += 1u;
        w = (uint16_t)((uint16_t)d4 - 1u);
        d4 = (d4 & 0xFFFF0000u) | w;
        if (w == 0xFFFFu) {
            r->d[0] = 0xFFFFFFFFu;
            r->d[1] = d1;
            r->d[2] = d2;
            r->d[3] = d3;
            r->d[4] = d4;
            r->a[0] = a0;
            r->a[7] += 4u;
            return;
        }
    }

    a0 += 0x0Au;
    d0 = (uint16_t)(d0 - 0x0Au);
    for (;;) {
        uint8_t b = (uint8_t)(~rd8(m, a0));
        d3 = (d3 & 0xFFFFFF00u) | b;
        if (((d3 >> (d1 & 31u)) & 1u) == 0u) {
            r->d[0] = 0xFFFFFFFFu;
            r->d[1] = d1;
            r->d[2] = d2;
            r->d[3] = d3;
            r->d[4] = d4;
            r->a[0] = a0;
            r->a[7] += 4u;
            return;
        }
        a0 += 1u;
        d0 = (uint16_t)(d0 - 1u);
        if (d0 == 0xFFFFu) {
            r->d[0] = 1u;
            r->d[1] = d1;
            r->d[2] = d2;
            r->d[3] = d3;
            r->d[4] = d4;
            r->a[0] = a0;
            r->a[7] += 4u;
            return;
        }
    }
}

/* ROM 0x007864: check down-up charge input. */
static void sKk_007864(const f3mem_t *m, f3regs_t *r)
{
    sKk_007882(m, r, 1u, 0u);
}

/* ROM 0x0078CC: shared mash/rotate counter over 60 ring-buffer entries. */
static void sKk_0078CC(const f3mem_t *m, f3regs_t *r, uint32_t a0)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t d3, d4, d5;
    uint16_t d0;

    r->a[0] = a0;
    if (rd8(m, a5 + 0x139Au) != 0u || (rd8(m, a2 + 2u) & 0x80u) != 0u) {
        r->d[0] = 0xFFFFFFFFu;
        r->a[7] += 4u;
        return;
    }

    d5 = (r->d[5] & 0xFFFF0000u) | (uint16_t)r->d[0]; /* 0x0078DA move.w d0, d5 */
    d3 = 0u;                                       /* 0x0078DC moveq #$0, d3 */
    d4 = 0u;                                       /* 0x0078DE moveq #$0, d4 */
    d0 = 0x003Bu;                                  /* 0x0078E0 move.w #$3b, d0 */
    for (;;) {
        uint8_t b = (uint8_t)((~rd8(m, a0)) & (uint8_t)d1); /* 0x0078E4..0x0078E8 */
        a0 += 1u;
        d2 = (d2 & 0xFFFFFF00u) | b;
        if (b != (uint8_t)d3) {                    /* 0x0078EA..0x0078EC */
            d4 = (d4 & 0xFFFF0000u) | (uint16_t)((uint16_t)d4 + 1u); /* 0x0078EE */
            if ((int16_t)(uint16_t)d4 >= (int16_t)(uint16_t)d5) /* 0x0078F0..0x0078F2 */
                break;
            d3 = (d3 & 0xFFFFFF00u) | b;           /* 0x0078F4 move.b d2, d3 */
        }
        d0 = (uint16_t)(d0 - 1u);                  /* 0x0078F6 dbra d0, $78e4 */
        if (d0 == 0xFFFFu)
            break;
    }

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->a[0] = a0;
    r->a[7] += 4u;                                 /* 0x0078FA rts */
}

/* 0x0078C0: check directional transitions in A2+0x70 buffer. */
static void sKk_0078C0(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1w = (uint16_t)((uint16_t)r->d[1] << 4); /* 0x0078C0 lsl.w #$4, d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
    sKk_0078CC(m, r, rd32(m, r->a[2] + 0x70u));     /* 0x0078C2..0x0078C6 */
}

/* 0x0078C8 (not run in this copy, not counted here: validated in another file): check button transitions in A2+0x74 buffer. */
static void sKk_0078C8(const f3mem_t *m, f3regs_t *r)
{
    sKk_0078CC(m, r, rd32(m, r->a[2] + 0x74u));     /* 0x0078C8 */
}

/* ROM 0x007904: match directional sequence + hold count in A2+0x70 ring buffer. */
static void sKk_007904(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t opp_x = rd32(m, rd32(m, a2 + 0x6Cu) + 4u);
    uint32_t a0 = r->a[0], a1 = r->a[1];
    uint32_t d0 = opp_x;
    uint32_t d1 = r->d[1];
    uint16_t w;

    if ((int32_t)opp_x <= (int32_t)rd32(m, a2 + 4u))
        a1 = a0;

    d0 = (d0 & 0xFFFF0000u) | 9u;
    a0 = rd32(m, a2 + 0x70u);
    for (;;) {
        uint8_t b = (uint8_t)(~rd8(m, a0)) & 0x0Fu;
        d1 = (d1 & 0xFFFFFF00u) | b;
        if (b == rd8(m, a1))
            break;
        a0 += 1u;
        w = (uint16_t)((uint16_t)d0 - 1u);
        d0 = (d0 & 0xFFFF0000u) | w;
        if (w == 0xFFFFu) {
            r->d[0] = d0;
            r->d[1] = d1;
            r->a[0] = a0;
            r->a[1] = a1;
            r->a[7] += 4u;
            return;
        }
    }

    a0 += 1u;
    a1 += 1u;
    d0 = 9u;
    for (;;) {
        uint8_t b = (uint8_t)(~rd8(m, a0)) & 0x0Fu;
        d1 = (d1 & 0xFFFFFF00u) | b;
        if (b == rd8(m, a1)) {
            a0 += 1u;
            a1 += 1u;
            d0 = 9u;
            if ((int8_t)rd8(m, a1) < 0)
                break;
            continue;
        }
        a0 += 1u;
        w = (uint16_t)((uint16_t)d0 - 1u);
        d0 = (d0 & 0xFFFF0000u) | w;
        if (w == 0xFFFFu) {
            r->d[0] = d0;
            r->d[1] = d1;
            r->a[0] = a0;
            r->a[1] = a1;
            r->a[7] += 4u;
            return;
        }
    }

    a0 += 0x0Au;
    a1 += 1u;
    d0 = (uint32_t)rd8(m, a1);
    a1 += 1u;
    w = (uint16_t)((uint16_t)d0 - 0x0Bu);
    d0 = (d0 & 0xFFFF0000u) | w;
    for (;;) {
        uint8_t b = (uint8_t)(~rd8(m, a0)) & 0x0Fu;
        d1 = (d1 & 0xFFFFFF00u) | b;
        if (b != rd8(m, a1)) {
            r->d[0] = 0xFFFFFFFFu;
            r->d[1] = d1;
            r->a[0] = a0;
            r->a[1] = a1;
            r->a[7] += 4u;
            return;
        }
        a0 += 1u;
        w = (uint16_t)((uint16_t)d0 - 1u);
        d0 = (d0 & 0xFFFF0000u) | w;
        if (w == 0xFFFFu) {
            r->d[0] = 0u;
            r->d[1] = d1;
            r->a[0] = a0;
            r->a[1] = a1;
            r->a[7] += 4u;
            return;
        }
    }
}

/* 0x00798C (not run in this copy, not counted here: validated in another file): match directional sequence + bit-test hold in A2+0x70 ring buffer. */
static void sKk_00798C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t opp_x = rd32(m, rd32(m, a2 + 0x6Cu) + 4u);
    uint32_t a0 = r->a[0], a1 = r->a[1];
    uint32_t d0 = opp_x;
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint16_t w;

    if ((int32_t)opp_x <= (int32_t)rd32(m, a2 + 4u))
        a1 = a0;

    d0 = (d0 & 0xFFFF0000u) | 9u;
    a0 = rd32(m, a2 + 0x70u);
    for (;;) {
        uint8_t b = (uint8_t)(~rd8(m, a0)) & 0x0Fu;
        d1 = (d1 & 0xFFFFFF00u) | b;
        if (b == rd8(m, a1))
            break;
        a0 += 1u;
        w = (uint16_t)((uint16_t)d0 - 1u);
        d0 = (d0 & 0xFFFF0000u) | w;
        if (w == 0xFFFFu) {
            r->d[0] = d0;
            r->d[1] = d1;
            r->a[0] = a0;
            r->a[1] = a1;
            r->a[7] += 4u;
            return;
        }
    }

    a0 += 1u;
    a1 += 1u;
    d0 = 9u;
    for (;;) {
        uint8_t b = (uint8_t)(~rd8(m, a0)) & 0x0Fu;
        d1 = (d1 & 0xFFFFFF00u) | b;
        if (b == rd8(m, a1)) {
            a0 += 1u;
            a1 += 1u;
            d0 = 9u;
            if ((int8_t)rd8(m, a1) < 0)
                break;
            continue;
        }
        a0 += 1u;
        w = (uint16_t)((uint16_t)d0 - 1u);
        d0 = (d0 & 0xFFFF0000u) | w;
        if (w == 0xFFFFu) {
            r->d[0] = d0;
            r->d[1] = d1;
            r->a[0] = a0;
            r->a[1] = a1;
            r->a[7] += 4u;
            return;
        }
    }

    a0 += 0x0Au;                                   /* 0x0079E8 adda.w #$a, a0 */
    a1 += 1u;                                      /* 0x0079EC addq.w #$1, a1 */
    d0 = (uint32_t)rd8(m, a1);                     /* 0x0079EE..0x0079F0 */
    a1 += 1u;
    d2 = (d2 & 0xFFFFFF00u) | rd8(m, a1);          /* 0x0079F2 move.b (a1), d2 */
    w = (uint16_t)((uint16_t)d0 - 0x0Bu);          /* 0x0079F4 subi.w #$b, d0 */
    d0 = (d0 & 0xFFFF0000u) | w;
    for (;;) {
        uint8_t b = (uint8_t)(~rd8(m, a0)) & 0x0Fu; /* 0x0079F8..0x0079FC */
        d1 = (d1 & 0xFFFFFF00u) | b;
        if (((d1 >> (d2 & 31u)) & 1u) == 0u) {     /* 0x007A00..0x007A02 */
            r->d[0] = 0xFFFFFFFFu;                 /* 0x007A0E moveq #$ff, d0 */
            r->d[1] = d1;
            r->d[2] = d2;
            r->a[0] = a0;
            r->a[1] = a1;
            r->a[7] += 4u;                         /* 0x007A10 rts */
            return;
        }
        a0 += 1u;                                  /* 0x007A04 addq.w #$1, a0 */
        w = (uint16_t)((uint16_t)d0 - 1u);         /* 0x007A06 dbra d0, $79f8 */
        d0 = (d0 & 0xFFFF0000u) | w;
        if (w == 0xFFFFu) {
            r->d[0] = 0u;                          /* 0x007A0A moveq #$0, d0 */
            r->d[1] = d1;
            r->d[2] = d2;
            r->a[0] = a0;
            r->a[1] = a1;
            r->a[7] += 4u;                         /* 0x007A0C rts */
            return;
        }
    }
}

/* 0x006BBC (jump-table entry 0) */
static int Kk_006BBC_h(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if ((int16_t)rd16(m, a2 + 0x60u) <= 0x22) {
        push_long(m, r, 0x00006BC8u);
        sKk_00747E(m, r);
        if ((uint16_t)r->d[0] != 0u) {
            r->a[0] = 0x00006AE5u;
            r->a[1] = 0x00006AECu;
            push_long(m, r, 0x00006BD6u);
            sKk_0077F0(m, r);
            if ((int16_t)(uint16_t)r->d[0] >= 0) {
                wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u);
                wr16(m, a2 + 0x58u, 0x0043u);
                r->a[7] += 4u;
                return 0;
            }
        }
    }

    push_long(m, r, 0x00006BECu);
    sKk_007408(m, r);
    if ((uint16_t)r->d[0] != 0u) {
        r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)r->d[0];
        if ((int8_t)rd8(m, rd32(m, a2 + 0x2Cu) + 1u) >= 0) {
            r->a[0] = 0x00006ACFu;
            r->a[1] = 0x00006AD3u;
            push_long(m, r, 0x00006C08u);
            sKk_0077F0(m, r);
            if ((int16_t)(uint16_t)r->d[0] >= 0) {
                wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u);
                wr16(m, a2 + 0x58u, 0x002Eu);
                push_long(m, r, 0x00006C1Cu);
                sKk_007434(m, r);
                wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7]));
                r->a[7] += 4u;
                return 0;
            }
        }
        r->a[0] = 0x00006A70u;
        r->a[1] = 0x00006A75u;
        push_long(m, r, 0x00006C2Eu);
        sKk_0077F0(m, r);
        if ((int16_t)(uint16_t)r->d[0] >= 0) {
            wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u);
            wr16(m, a2 + 0x58u, 0x0038u);
            push_long(m, r, 0x00006C42u);
            sKk_007434(m, r);
            wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7]));
            r->a[7] += 4u;
            return 0;
        }
        r->a[0] = 0x00006A7Au;
        r->a[1] = 0x00006A80u;
        push_long(m, r, 0x00006C54u);
        sKk_0077F0(m, r);
        if ((int16_t)(uint16_t)r->d[0] >= 0) {
            wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u);
            wr16(m, a2 + 0x58u, 0x003Du);
            push_long(m, r, 0x00006C6Au);
            sKk_007434(m, r);
            wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7]));
        }
        r->a[7] += 4u;
        return 0;
    }

    push_long(m, r, 0x00006C74u);
    sKk_007420(m, r);
    if ((uint16_t)r->d[0] != 0u) {
        r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)r->d[0];
        r->a[0] = 0x00006A86u;
        r->a[1] = 0x00006A8Au;
        push_long(m, r, 0x00006C86u);
        sKk_0077F0(m, r);
        if ((int16_t)(uint16_t)r->d[0] >= 0) {
            wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u);
            wr16(m, a2 + 0x58u, 0x0033u);
            push_long(m, r, 0x00006C9Cu);
            sKk_007434(m, r);
            wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7]));
        }
    }
    r->a[7] += 4u;
    return 0;
}

/* 0x006CA2 (jump-table entry 1) */
static int Kk_006CA2_h(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if ((int16_t)rd16(m, a2 + 0x60u) <= 0x22 &&
        (int8_t)rd8(m, rd32(m, a2 + 0x2Cu) + 1u) >= 0 &&
        (int8_t)rd8(m, rd32(m, a2 + 0x30u) + 1u) >= 0) {
        push_long(m, r, 0x00006CC2u);
        sKk_00747E(m, r);
        if ((uint16_t)r->d[0] != 0u) {
            r->a[0] = 0x00006AF3u;
            r->a[1] = 0x00006AF9u;
            push_long(m, r, 0x00006CD0u);
            sKk_007904(m, r);
            if ((int16_t)(uint16_t)r->d[0] >= 0) {
                wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u);
                wr16(m, a2 + 0x58u, 0x0042u);
                r->a[7] += 4u;
                return 0;
            }
        }
    }

    push_long(m, r, 0x00006CE6u);
    sKk_007408(m, r);
    if ((uint16_t)r->d[0] != 0u) {
        uint16_t d7w = (uint16_t)r->d[0];
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
        if ((int8_t)rd8(m, rd32(m, a2 + 0x2Cu) + 1u) >= 0 &&
            (int8_t)rd8(m, rd32(m, a2 + 0x30u) + 1u) >= 0) {
            uint16_t d0 = rd16(m, 0x006B7Cu + (uint32_t)((int32_t)(int16_t)d7w * 2)) & 0x00FFu;
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
            if (d0 == 0u)
                goto L_6D5A;
            push_long(m, r, 0x00006D10u);
            sKk_007864(m, r);
            if ((int16_t)(uint16_t)r->d[0] >= 0) {
                wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u);
                wr16(m, a2 + 0x58u, 0x002Eu);
                push_long(m, r, 0x00006D26u);
                sKk_007434(m, r);
                wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7]));
                r->a[7] += 4u;
                return 0;
            }
        }
        {
            uint16_t d0 = rd16(m, 0x006B7Cu + (uint32_t)((int32_t)(int16_t)d7w * 2)) & 0x00FFu;
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
            if (d0 != 0u) {
                push_long(m, r, 0x00006D3Eu);
                if (Kk_00786A(m, r) < 0)
                    return -1;
                if ((int16_t)(uint16_t)r->d[0] >= 0) {
                    wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u);
                    wr16(m, a2 + 0x58u, 0x0033u);
                    push_long(m, r, 0x00006D54u);
                    sKk_007434(m, r);
                    wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7]));
                    r->a[7] += 4u;
                    return 0;
                }
            }
        }
        r->a[7] += 4u;
        return 0;
    }

L_6D5A:
    push_long(m, r, 0x00006D5Eu);
    sKk_007420(m, r);
    if ((uint16_t)r->d[0] != 0u) {
        uint16_t d7w = (uint16_t)r->d[0];
        uint16_t d0;
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
        d0 = rd16(m, 0x006B8Cu + (uint32_t)((int32_t)(int16_t)d7w * 2)) & 0x00FFu;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        if (d0 != 0u) {
            push_long(m, r, 0x00006D76u);
            if (Kk_00786A(m, r) < 0)
                return -1;
            if ((int16_t)(uint16_t)r->d[0] >= 0) {
                wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u);
                wr16(m, a2 + 0x58u, 0x0038u);
                push_long(m, r, 0x00006D8Cu);
                sKk_007434(m, r);
                wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7]));
                r->a[7] += 4u;
                return 0;
            }
        }
        d0 = rd16(m, 0x006B7Cu + (uint32_t)((int32_t)(int16_t)d7w * 2)) & 0x00FFu;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        if (d0 != 0u) {
            push_long(m, r, 0x00006DA4u);
            sKk_007864(m, r);
            if ((int16_t)(uint16_t)r->d[0] >= 0) {
                wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u);
                wr16(m, a2 + 0x58u, 0x003Du);
                push_long(m, r, 0x00006DBAu);
                sKk_007434(m, r);
                wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7]));
            }
        }
    }
    r->a[7] += 4u;
    return 0;
}

/* 0x006DC0 (jump-table entry 2) */
static int Kk_006DC0_h(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if ((int16_t)rd16(m, a2 + 0x60u) <= 0x22) {
        push_long(m, r, 0x00006DCCu);
        sKk_007450(m, r);
        if ((uint16_t)r->d[0] != 0u) {
            push_long(m, r, 0x00006DD2u);
            if (Kk_007722(m, r) < 0)
                return -1;
            if ((int16_t)(uint16_t)r->d[0] <= 0x54) {
                push_long(m, r, 0x00006DDCu);
                sKk_0074BE(m, r);
                if ((uint16_t)r->d[0] != 0u) {
                    r->a[0] = 0x00006AFFu;
                    r->a[1] = 0x00006B04u;
                    push_long(m, r, 0x00006DEAu);
                    sKk_0077F0(m, r);
                    if ((int16_t)(uint16_t)r->d[0] >= 0) {
                        wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u);
                        wr16(m, a2 + 0x58u, 0x0046u);
                        r->a[7] += 4u;
                        return 0;
                    }
                }
            }
        }
    }

    push_long(m, r, 0x00006E00u);
    sKk_007408(m, r);
    if ((uint16_t)r->d[0] != 0u) {
        r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)r->d[0];
        if ((int8_t)rd8(m, rd32(m, a2 + 0x2Cu) + 1u) >= 0) {
            r->a[0] = 0x00006ACFu;
            r->a[1] = 0x00006AD3u;
            push_long(m, r, 0x00006E1Au);
            sKk_0077F0(m, r);
            if ((int16_t)(uint16_t)r->d[0] >= 0) {
                wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u);
                wr16(m, a2 + 0x58u, 0x002Eu);
                push_long(m, r, 0x00006E2Eu);
                sKk_007434(m, r);
                wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7]));
                r->a[7] += 4u;
                return 0;
            }
        }
    }

    push_long(m, r, 0x00006E38u);
    sKk_007420(m, r);
    if ((uint16_t)r->d[0] != 0u) {
        r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)r->d[0];
        r->a[0] = 0x00006AD3u;
        r->a[1] = 0x00006ACFu;
        push_long(m, r, 0x00006E4Au);
        sKk_0077F0(m, r);
        if ((int16_t)(uint16_t)r->d[0] >= 0) {
            wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u);
            wr16(m, a2 + 0x58u, 0x0036u);
            push_long(m, r, 0x00006E60u);
            sKk_007434(m, r);
            wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7]));
        }
    }
    r->a[7] += 4u;
    return 0;
}

/* 0x006E66 (jump-table entry 3) */
static int Kk_006E66_h(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if ((int16_t)rd16(m, a2 + 0x60u) <= 0x22) {
        push_long(m, r, 0x00006E72u);
        sKk_007450(m, r);
        if ((uint16_t)r->d[0] != 0u) {
            r->a[0] = 0x00006B09u;
            r->a[1] = 0x00006B10u;
            push_long(m, r, 0x00006E80u);
            sKk_0077F0(m, r);
            if ((int16_t)(uint16_t)r->d[0] >= 0) {
                wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u);
                wr16(m, a2 + 0x58u, 0x0043u);
                r->a[7] += 4u;
                return 0;
            }
        }
    }

    push_long(m, r, 0x00006E96u);
    sKk_007408(m, r);
    if ((uint16_t)r->d[0] != 0u) {
        r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)r->d[0];
        if ((int8_t)rd8(m, rd32(m, a2 + 0x2Cu) + 1u) >= 0) {
            r->a[0] = 0x00006A8Eu;
            r->a[1] = 0x00006A94u;
            push_long(m, r, 0x00006EB2u);
            sKk_0077F0(m, r);
            if ((int16_t)(uint16_t)r->d[0] >= 0) {
                wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u);
                wr16(m, a2 + 0x58u, 0x002Eu);
                push_long(m, r, 0x00006EC6u);
                sKk_007434(m, r);
                wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7]));
                r->a[7] += 4u;
                return 0;
            }
        }
        r->a[0] = 0x00006A86u;
        r->a[1] = 0x00006A8Au;
        push_long(m, r, 0x00006ED8u);
        sKk_0077F0(m, r);
        if ((int16_t)(uint16_t)r->d[0] >= 0) {
            wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u);
            wr16(m, a2 + 0x58u, 0x0038u);
            push_long(m, r, 0x00006EECu);
            sKk_007434(m, r);
            wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7]));
            r->a[7] += 4u;
            return 0;
        }
        r->a[0] = 0x00006A94u;
        r->a[1] = 0x00006A8Eu;
        push_long(m, r, 0x00006EFEu);
        sKk_0077F0(m, r);
        if ((int16_t)(uint16_t)r->d[0] >= 0) {
            wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u);
            wr16(m, a2 + 0x58u, 0x003Du);
            push_long(m, r, 0x00006F14u);
            sKk_007434(m, r);
            wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7]));
        }
        r->a[7] += 4u;
        return 0;
    }

    push_long(m, r, 0x00006F1Eu);
    sKk_007420(m, r);
    if ((uint16_t)r->d[0] != 0u) {
        r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)r->d[0];
        r->a[0] = 0x00006A8Eu;
        r->a[1] = 0x00006A94u;
        push_long(m, r, 0x00006F30u);
        sKk_0077F0(m, r);
        if ((int16_t)(uint16_t)r->d[0] >= 0) {
            wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u);
            wr16(m, a2 + 0x58u, 0x0033u);
            push_long(m, r, 0x00006F46u);
            sKk_007434(m, r);
            wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7]));
        }
    }
    r->a[7] += 4u;
    return 0;
}

/* 0x006F4C (jump-table entry 4) */
static int Kk_006F4C_h(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if ((int16_t)rd16(m, a2 + 0x60u) <= 0x22 &&
        (int8_t)rd8(m, rd32(m, a2 + 0x2Cu) + 1u) >= 0) {
        push_long(m, r, 0x00006F62u);
        sKk_00747E(m, r);
        if ((uint16_t)r->d[0] != 0u) {
            r->a[0] = 0x00006B17u;
            r->a[1] = 0x00006B1Fu;
            push_long(m, r, 0x00006F70u);
            sKk_0077F0(m, r);
            if ((int16_t)(uint16_t)r->d[0] >= 0) {
                wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u);
                wr16(m, a2 + 0x58u, 0x0043u);
                r->a[7] += 4u;
                return 0;
            }
        }
    }

    push_long(m, r, 0x00006F86u);
    sKk_007408(m, r);
    if ((uint16_t)r->d[0] != 0u) {
        r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)r->d[0];
        r->a[0] = 0x00006A9Au;
        r->a[1] = 0x00006A9Fu;
        push_long(m, r, 0x00006F98u);
        sKk_0077F0(m, r);
        if ((int16_t)(uint16_t)r->d[0] >= 0) {
            wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u);
            wr16(m, a2 + 0x58u, 0x0033u);
            push_long(m, r, 0x00006FACu);
            sKk_007434(m, r);
            wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7]));
            r->a[7] += 4u;
            return 0;
        }
        r->a[0] = 0x00006AA4u;
        r->a[1] = 0x00006AA8u;
        push_long(m, r, 0x00006FBEu);
        sKk_0077F0(m, r);
        if ((int16_t)(uint16_t)r->d[0] >= 0) {
            wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u);
            wr16(m, a2 + 0x58u, 0x002Eu);
            push_long(m, r, 0x00006FD2u);
            sKk_007434(m, r);
            wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7]));
            r->a[7] += 4u;
            return 0;
        }
        if ((int8_t)rd8(m, rd32(m, a2 + 0x2Cu) + 1u) >= 0) {
            r->a[0] = 0x00006AACu;
            r->a[1] = 0x00006AB3u;
            push_long(m, r, 0x00006FEEu);
            sKk_0077F0(m, r);
            if ((int16_t)(uint16_t)r->d[0] >= 0) {
                wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u);
                wr16(m, a2 + 0x58u, 0x003Du);
                push_long(m, r, 0x00007002u);
                sKk_007434(m, r);
                wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7]));
                r->a[7] += 4u;
                return 0;
            }
        }
        r->a[0] = 0x00006A70u;
        r->a[1] = 0x00006A75u;
        push_long(m, r, 0x00007014u);
        sKk_0077F0(m, r);
        if ((int16_t)(uint16_t)r->d[0] >= 0) {
            wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u);
            wr16(m, a2 + 0x58u, 0x0038u);
            push_long(m, r, 0x00007028u);
            sKk_007434(m, r);
            wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7]));
        }
    }
    r->a[7] += 4u;
    return 0;
}

/* 0x00702E (jump-table entry 5) */
static int Kk_00702E_h(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if ((int16_t)rd16(m, a2 + 0x60u) <= 0x22) {
        push_long(m, r, 0x0000703Au);
        sKk_00749E(m, r);
        if ((uint16_t)r->d[0] != 0u) {
            r->a[0] = 0x00006B27u;
            r->a[1] = 0x00006B2Fu;
            push_long(m, r, 0x00007048u);
            sKk_007904(m, r);
            if ((int16_t)(uint16_t)r->d[0] >= 0) {
                wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u);
                wr16(m, a2 + 0x58u, 0x0049u);
                r->a[7] += 4u;
                return 0;
            }
        }
    }

    push_long(m, r, 0x0000705Eu);
    sKk_007408(m, r);
    if ((uint16_t)r->d[0] != 0u) {
        uint16_t d7w = (uint16_t)r->d[0];
        uint16_t d0;
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
        d0 = rd16(m, 0x006B7Cu + (uint32_t)((int32_t)(int16_t)d7w * 2)) & 0x00FFu;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        if (d0 != 0u) {
            push_long(m, r, 0x00007074u);
            sKk_007864(m, r);
            if ((int16_t)(uint16_t)r->d[0] >= 0) {
                wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u);
                wr16(m, a2 + 0x58u, 0x002Eu);
                push_long(m, r, 0x00007088u);
                sKk_007434(m, r);
                wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7]));
                r->a[7] += 4u;
                return 0;
            }
        }
        if (rd16(m, rd32(m, a2 + 0x2Cu) + 0x58u) == 0u) {
            d0 = rd16(m, 0x006BACu + (uint32_t)((int32_t)(int16_t)d7w * 2)) & 0x00FFu;
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
            if (d0 != 0u) {
                push_long(m, r, 0x000070ACu);
                if (Kk_00786A(m, r) < 0)
                    return -1;
                if ((int16_t)(uint16_t)r->d[0] >= 0) {
                    wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u);
                    wr16(m, a2 + 0x58u, 0x003Eu);
                    push_long(m, r, 0x000070C0u);
                    sKk_007434(m, r);
                    wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7]));
                    r->a[7] += 4u;
                    return 0;
                }
                goto L_0070C6;                                     /* 0x0070AC..0x0070AE tst.w d0 ; bmi.b $70c6 */
            }
        }
        r->a[7] += 4u;
        return 0;
    }

L_0070C6:
    push_long(m, r, 0x000070CAu);
    sKk_007420(m, r);
    if ((uint16_t)r->d[0] != 0u) {
        uint16_t d7w = (uint16_t)r->d[0];
        uint16_t d0;
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0028u;
        push_long(m, r, 0x000070D8u);
        sKk_007864(m, r);
        if ((int16_t)(uint16_t)r->d[0] >= 0) {
            wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u);
            wr16(m, a2 + 0x58u, 0x0038u);
            r->a[7] += 4u;
            return 0;
        }
        if (rd16(m, rd32(m, a2 + 0x30u) + 0x5Au) == 0u) {
            d0 = rd16(m, 0x006B7Cu + (uint32_t)((int32_t)(int16_t)d7w * 2)) & 0x00FFu;
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
            if (d0 != 0u) {
                push_long(m, r, 0x00007106u);
                if (Kk_00786A(m, r) < 0)
                    return -1;
                if ((int16_t)(uint16_t)r->d[0] >= 0) {
                    wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u);
                    wr16(m, a2 + 0x58u, 0x0043u);
                    push_long(m, r, 0x0000711Au);
                    sKk_007434(m, r);
                    wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7]));
                    r->a[7] += 4u;
                    return 0;
                }
            }
        }
        d0 = rd16(m, 0x006B6Cu + (uint32_t)((int32_t)(int16_t)d7w * 2)) & 0x00FFu;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        if (d0 != 0u) {
            r->d[1] = (r->d[1] & 0xFFFF0000u) | d7w;
            push_long(m, r, 0x00007134u);
            sKk_0078C8(m, r);
            if ((int16_t)(uint16_t)r->d[0] >= 0) {
                wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u);
                wr16(m, a2 + 0x58u, 0x0039u);
                push_long(m, r, 0x0000714Au);
                sKk_007434(m, r);
                wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7]));
            }
        }
    }
    r->a[7] += 4u;
    return 0;
}

/* 0x007150 (jump-table entry 6) */
static int Kk_007150_h(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if ((int16_t)rd16(m, a2 + 0x60u) <= 0x22) {
        push_long(m, r, 0x0000715Cu);
        sKk_00747E(m, r);
        if ((uint16_t)r->d[0] != 0u) {
            r->a[0] = 0x00006B47u;
            r->a[1] = 0x00006B4Fu;
            push_long(m, r, 0x0000716Au);
            sKk_007904(m, r);
            if ((int16_t)(uint16_t)r->d[0] >= 0) {
                wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u);
                wr16(m, a2 + 0x58u, 0x0042u);
                r->a[7] += 4u;
                return 0;
            }
        }
    }

    push_long(m, r, 0x00007180u);
    sKk_007408(m, r);
    if ((uint16_t)r->d[0] != 0u) {
        uint16_t d7w = (uint16_t)r->d[0];
        uint16_t d0;
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
        d0 = rd16(m, 0x006B9Cu + (uint32_t)((int32_t)(int16_t)d7w * 2)) & 0x00FFu;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        if (d0 != 0u) {
            push_long(m, r, 0x00007196u);
            sKk_007864(m, r);
            if ((int16_t)(uint16_t)r->d[0] >= 0) {
                wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u);
                wr16(m, a2 + 0x58u, 0x003Du);
                push_long(m, r, 0x000071AAu);
                sKk_007434(m, r);
                wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7]));
                r->a[7] += 4u;
                return 0;
            }
        }
        r->a[0] = 0x00006ABAu;
        r->a[1] = 0x00006ABFu;
        push_long(m, r, 0x000071BCu);
        sKk_00798C(m, r);
        if ((int16_t)(uint16_t)r->d[0] >= 0) {
            wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u);
            wr16(m, a2 + 0x58u, 0x0043u);
            r->a[7] += 4u;
            return 0;
        }
        d0 = rd16(m, 0x006B7Cu + (uint32_t)((int32_t)(int16_t)d7w * 2)) & 0x00FFu;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        if (d0 != 0u) {
            push_long(m, r, 0x000071DEu);
            if (Kk_00786A(m, r) < 0)
                return -1;
            if ((int16_t)(uint16_t)r->d[0] >= 0) {
                wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u);
                wr16(m, a2 + 0x58u, 0x0038u);
                push_long(m, r, 0x000071F2u);
                sKk_007434(m, r);
                wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7]));
                r->a[7] += 4u;
                return 0;
            }
        }
        d0 = rd16(m, 0x006B6Cu + (uint32_t)((int32_t)(int16_t)d7w * 2)) & 0x00FFu;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        if (d0 != 0u) {
            r->d[1] = (r->d[1] & 0xFFFF0000u) | d7w;
            push_long(m, r, 0x0000720Cu);
            sKk_0078C0(m, r);
            if ((int16_t)(uint16_t)r->d[0] >= 0) {
                wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u);
                wr16(m, a2 + 0x58u, 0x0033u);
                push_long(m, r, 0x00007222u);
                sKk_007434(m, r);
                wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7]));
            }
        }
        r->a[7] += 4u;
        return 0;
    }

    push_long(m, r, 0x0000722Cu);
    sKk_007420(m, r);
    if ((uint16_t)r->d[0] != 0u) {
        uint16_t d7w = (uint16_t)r->d[0];
        uint16_t d0;
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
        d0 = rd16(m, 0x006BACu + (uint32_t)((int32_t)(int16_t)d7w * 2)) & 0x00FFu;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        if (d0 != 0u) {
            push_long(m, r, 0x00007244u);
            if (Kk_00786A(m, r) < 0)
                return -1;
            if ((int16_t)(uint16_t)r->d[0] >= 0) {
                wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u);
                wr16(m, a2 + 0x58u, 0x002Eu);
                push_long(m, r, 0x0000725Au);
                sKk_007434(m, r);
                wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7]));
            }
        }
    }
    r->a[7] += 4u;
    return 0;
}

/* 0x007260 (jump-table entry 7) */
static int Kk_007260_h(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if ((int16_t)rd16(m, a2 + 0x60u) <= 0x22) {
        push_long(m, r, 0x0000726Cu);
        sKk_007450(m, r);
        if ((uint16_t)r->d[0] != 0u) {
            push_long(m, r, 0x00007272u);
            if (Kk_007722(m, r) < 0)
                return -1;
            if ((int16_t)(uint16_t)r->d[0] <= 0x54) {
                push_long(m, r, 0x0000727Cu);
                sKk_0074BE(m, r);
                if ((uint16_t)r->d[0] != 0u) {
                    r->a[0] = 0x00006B37u;
                    r->a[1] = 0x00006B3Fu;
                    push_long(m, r, 0x0000728Au);
                    sKk_0077F0(m, r);
                    if ((int16_t)(uint16_t)r->d[0] >= 0) {
                        wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u);
                        wr16(m, a2 + 0x58u, 0x0042u);
                        r->a[7] += 4u;
                        return 0;
                    }
                }
            }
        }
    }

    push_long(m, r, 0x000072A0u);
    sKk_007420(m, r);
    if ((uint16_t)r->d[0] != 0u) {
        r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)r->d[0];
        r->a[0] = 0x00006AC7u;
        r->a[1] = 0x00006ACBu;
        push_long(m, r, 0x000072B2u);
        sKk_0077F0(m, r);
        if ((int16_t)(uint16_t)r->d[0] >= 0) {
            wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u);
            wr16(m, a2 + 0x58u, 0x003Du);
            push_long(m, r, 0x000072C8u);
            sKk_007434(m, r);
            wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7]));
            r->a[7] += 4u;
            return 0;
        }
        r->a[0] = 0x00006A9Fu;
        r->a[1] = 0x00006A9Au;
        push_long(m, r, 0x000072DAu);
        sKk_0077F0(m, r);
        if ((int16_t)(uint16_t)r->d[0] >= 0) {
            wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u);
            wr16(m, a2 + 0x58u, 0x0033u);
            push_long(m, r, 0x000072F0u);
            sKk_007434(m, r);
            wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7]));
            r->a[7] += 4u;
            return 0;
        }
        r->a[0] = 0x00006AC4u;
        r->a[1] = 0x00006AC4u;
        push_long(m, r, 0x00007302u);
        sKk_0077F0(m, r);
        if ((int16_t)(uint16_t)r->d[0] >= 0) {
            wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u);
            wr16(m, a2 + 0x58u, 0x0038u);
            push_long(m, r, 0x00007318u);
            sKk_007434(m, r);
            wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7]));
            r->a[7] += 4u;
            return 0;
        }
        r->a[0] = 0x00006A8Eu;
        r->a[1] = 0x00006A94u;
        push_long(m, r, 0x0000732Au);
        sKk_0077F0(m, r);
        if ((int16_t)(uint16_t)r->d[0] >= 0) {
            wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u);
            wr16(m, a2 + 0x58u, 0x002Eu);
            push_long(m, r, 0x00007340u);
            sKk_007434(m, r);
            wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7]));
        }
    }
    r->a[7] += 4u;
    return 0;
}

/* 0x007346 (jump-table entry 10) */
static int Kk_007346_h(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if ((int16_t)rd16(m, a2 + 0x60u) <= 0x22) {
        push_long(m, r, 0x00007352u);
        sKk_00747E(m, r);
        if ((uint16_t)r->d[0] != 0u) {
            r->a[0] = 0x00006B57u;
            r->a[1] = 0x00006B61u;
            push_long(m, r, 0x00007360u);
            sKk_0077F0(m, r);
            if ((int16_t)(uint16_t)r->d[0] >= 0) {
                wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u);
                wr16(m, a2 + 0x58u, 0x003Au);
                r->a[7] += 4u;
                return 0;
            }
        }
    }

    push_long(m, r, 0x00007376u);
    sKk_007408(m, r);
    if ((uint16_t)r->d[0] != 0u) {
        uint16_t d7w = (uint16_t)r->d[0];
        uint16_t d0;
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
        if ((int8_t)rd8(m, rd32(m, a2 + 0x2Cu) + 1u) >= 0) {
            r->a[0] = 0x00006ACFu;
            r->a[1] = 0x00006AD3u;
            push_long(m, r, 0x00007392u);
            sKk_0077F0(m, r);
            if ((int16_t)(uint16_t)r->d[0] >= 0) {
                wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u);
                wr16(m, a2 + 0x58u, 0x002Eu);
                push_long(m, r, 0x000073A6u);
                sKk_007434(m, r);
                wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7]));
                r->a[7] += 4u;
                return 0;
            }
        }
        r->a[0] = 0x00006AD7u;
        r->a[1] = 0x00006ADEu;
        push_long(m, r, 0x000073B8u);
        sKk_0077F0(m, r);
        if ((int16_t)(uint16_t)r->d[0] >= 0) {
            wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u);
            wr16(m, a2 + 0x58u, 0x0038u);
            push_long(m, r, 0x000073CCu);
            sKk_007434(m, r);
            if ((int16_t)(uint16_t)r->d[7] >= 3)
                wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + 1u));
            r->a[7] += 4u;
            return 0;
        }
        d0 = rd16(m, 0x006B6Cu + (uint32_t)((int32_t)(int16_t)d7w * 2)) & 0x00FFu;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        if (d0 != 0u) {
            r->d[1] = (r->d[1] & 0xFFFF0000u) | d7w;
            push_long(m, r, 0x000073ECu);
            sKk_0078C0(m, r);
            if ((int16_t)(uint16_t)r->d[0] >= 0) {
                wr8(m, a2 + 1u, rd8(m, a2 + 1u) | 0x20u);
                wr16(m, a2 + 0x58u, 0x0033u);
                push_long(m, r, 0x00007402u);
                sKk_007434(m, r);
                wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7]));
            }
        }
    }
    r->a[7] += 4u;
    return 0;
}

int Kk_006A32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    int16_t idx;
    uint16_t off;

    if (rd8(m, a5 + 0x139Au) != 0u ||              /* 0x006A32..0x006A36 */
        (int16_t)rd16(m, a2 + 0x64u) >= 12 ||      /* 0x006A38..0x006A3E */
        (rd8(m, a2) & 0x80u) != 0u) {              /* 0x006A40..0x006A46 */
        r->a[7] += 4u;                             /* 0x006A6E rts */
        return 0;
    }

    idx = (int16_t)rd16(m, a2 + 0x56u);            /* 0x006A48 move.w $56(a2), d0 */
    off = rd16(m, 0x006A56u + (uint32_t)((int32_t)(int16_t)(idx * 2))); /* 0x006A4C..0x006A4E */ /* DATA 0x006A56-0x006A6D: 12-word jump table of 0x006A52 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | off;

    switch (idx) {                                 /* 0x006A52 jmp $6a56(pc, d0.w) */
    case 0: return Kk_006BBC_h(m, r);
    case 1: return Kk_006CA2_h(m, r);
    case 2: return Kk_006DC0_h(m, r);
    case 3: return Kk_006E66_h(m, r);
    case 4: return Kk_006F4C_h(m, r);
    case 5: return Kk_00702E_h(m, r);
    case 6: return Kk_007150_h(m, r);
    case 7: return Kk_007260_h(m, r);
    case 8:
    case 9:
    case 11:
        r->a[7] += 4u;                             /* 0x006A6E rts */
        return 0;
    case 10: return Kk_007346_h(m, r);
    default:
        return -1;
    }
}
