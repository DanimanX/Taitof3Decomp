/* ROM 0x04745C: if A4+0x1BE <= -0xE0, clear A4+0x1B0 and return; otherwise steer A4+0x1DC toward 0xC0<<8+0x80 via 0x03A982, compute velocity target via 0x04B638, ease A4+0x1CC/0x1D0, and continue at 0x04717C. */
#include "gl_auto.h"

/* ROM 0x025676: call 0x0256AA then tail-call 0x025930. */
static int sub_25676(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0002567Au);                  /* 0x025676 jsr $256aa(pc) */
    if (Gl_0256AA(m, r) < 0)
        return -1;
    return Gl_025930(m, r);                        /* 0x02567A bra.w $25930 */
}

/* ROM 0x04717C: shared frame tail (integrates velocity A4+0x1CC..0x1D4, runs hitboxes/mask, draws sprite/shadow via 0x0306E6/0x030446). */
static int tail_4717C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    r->d[0] = rd32(m, a4 + 0x1CCu);                /* 0x04717C movem.l $1cc(a4), d0-d2 */
    r->d[1] = rd32(m, a4 + 0x1D0u);
    r->d[2] = rd32(m, a4 + 0x1D4u);
    wr32(m, a4 + 0x1C0u, rd32(m, a4 + 0x1C0u) + r->d[0]); /* 0x047182 add.l d0, $1c0(a4) */
    wr32(m, a4 + 0x1C4u, rd32(m, a4 + 0x1C4u) + r->d[1]); /* 0x047186 add.l d1, $1c4(a4) */
    wr32(m, a4 + 0x1C8u, rd32(m, a4 + 0x1C8u) + r->d[2]); /* 0x04718A add.l d2, $1c8(a4) */

    if ((int16_t)rd16(m, a4 + 0x1B2u) < 0)         /* 0x04718E..0x047192 tst.w $1b2(a4) ; bmi $47286 */
        goto l_47286;
    if (rd32(m, a4 + 0x1C8u) != 0u)                /* 0x047196..0x04719A tst.l $1c8(a4) ; bne $4725a */
        goto l_4725A;
    if (rd8(m, a4 + 0x1BAu) == 0u) {               /* 0x04719E..0x0471A2 tst.b $1ba(a4) ; bne $471fc */
        r->d[2] = rd32(m, a4 + 0x1C0u);            /* 0x0471A4 */
        r->d[4] = rd32(m, a4 + 0x1C4u);            /* 0x0471A8 */
        r->d[3] = r->d[2];                         /* 0x0471AC */
        r->d[5] = r->d[4];                         /* 0x0471AE */
        r->d[2] -= 0x00000800u;                    /* 0x0471B0 */
        r->d[3] += 0x00000800u;                    /* 0x0471B6 */
        r->d[4] -= 0x00004800u;                    /* 0x0471BC */
        r->d[5] -= 0x00002000u;                    /* 0x0471C2 */
        push_long(m, r, 0x000471CEu);              /* 0x0471C8 jsr $25676.l */
        if (sub_25676(m, r) < 0)
            return -1;
        r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]); /* 0x0471CE move.w d1, d0 */
        if ((r->d[1] & 0xFFFFu) != 0u) {           /* 0x0471D0 beq.b $471fc */
            if (rd8(m, a4 + 0x6Fu) == 0u) {        /* 0x0471D2..0x0471D6 */
                r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x3FFFu)); /* 0x0471D8 */
                w = (uint16_t)(rd16(m, a4 + 0x1B2u) - (uint16_t)r->d[0]); /* 0x0471DC */
                wr16(m, a4 + 0x1B2u, w);
                if ((int16_t)w < 0)                /* 0x0471E0 (no capture reaches it yet, not counted) */
                    return -1;
                if ((int16_t)w <= 0x23)            /* 0x0471E4..0x0471EA (no capture reaches it yet, not counted) */
                    return -1;
            }
            if ((int16_t)rd16(m, a4 + 0x1B8u) < 0) /* 0x0471F0..0x0471F4 */
                wr16(m, a4 + 0x1B8u, 0x0001u);     /* 0x0471F6 */
        }
    }

    r->d[2] = rd32(m, a4 + 0x1C0u);                /* 0x0471FC */
    r->d[4] = rd32(m, a4 + 0x1C4u);                /* 0x047200 */
    r->d[3] = r->d[2];                             /* 0x047204 */
    r->d[5] = r->d[4];                             /* 0x047206 */
    r->d[2] -= 0x00001000u;                        /* 0x047208 */
    r->d[3] += 0x00001000u;                        /* 0x04720E */
    r->d[4] -= 0x00002000u;                        /* 0x047214 */
    r->d[5] += 0x00003800u;                        /* 0x04721A */
    push_long(m, r, 0x00047226u);                  /* 0x047220 jsr $25676.l */
    if (sub_25676(m, r) < 0)
        return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]); /* 0x047226 */
    if ((r->d[1] & 0xFFFFu) != 0u) {               /* 0x047228 beq.b $4725a */
        if (rd8(m, a4 + 0x6Fu) == 0u) {            /* 0x04722A..0x04722E */
            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x3FFFu)); /* 0x047230 */
            w = (uint16_t)(rd16(m, a4 + 0x1B2u) - (uint16_t)r->d[0]); /* 0x047234 */
            wr16(m, a4 + 0x1B2u, w);
            if ((int16_t)w < 0)                    /* 0x047238 (no capture reaches it yet, not counted) */
                return -1;
            if (rd8(m, a4 + 0x1BAu) == 0u && (int16_t)w <= 0x23) /* 0x04723C..0x047248 (no capture reaches it yet, not counted) */
                return -1;
        }
        if ((int16_t)rd16(m, a4 + 0x1B8u) < 0)     /* 0x04724E..0x047252 */
            wr16(m, a4 + 0x1B8u, 0x0001u);         /* 0x047254 */
    }

l_4725A:
    r->a[0] = a4 + 0x01D8u;                        /* 0x04725A lea.l $1d8(a4), a0 */
    push_long(m, r, 0x00047264u);                  /* 0x04725E jsr $307f8.l */
    if (Gl_0307F8(m, r) < 0)
        return -1;
    if ((r->d[1] & 0xFFFFu) != 0u) {               /* 0x047264 beq.b $47286 */
        if (rd8(m, a4 + 0x6Fu) == 0u) {            /* 0x047266..0x04726A */
            r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]); /* 0x04726C */
            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x3FFFu)); /* 0x04726E */
            w = (uint16_t)(rd16(m, a4 + 0x1B2u) - (uint16_t)r->d[0]); /* 0x047272 */
            wr16(m, a4 + 0x1B2u, w);
            if ((int16_t)w < 0)                    /* 0x047276 (no capture reaches it yet, not counted) */
                return -1;
        }
        if ((int16_t)rd16(m, a4 + 0x1B8u) < 0)     /* 0x04727A..0x04727E */
            wr16(m, a4 + 0x1B8u, 0x0001u);         /* 0x047280 */
    }

l_47286:
    r->d[3] = 0x0000002Au;                         /* 0x047286 moveq #$2a, d3 */
    if (rd32(m, a4 + 0x1C8u) != 0u)                /* 0x047288..0x04728C */
        r->d[3] = 0x00000030u;                     /* 0x04728E moveq #$30, d3 */
    if ((int16_t)rd16(m, a4 + 0x1B8u) >= 0) {      /* 0x047290..0x047294 */
        w = (uint16_t)(rd16(m, a4 + 0x1B8u) - 1u); /* 0x047296 */
        wr16(m, a4 + 0x1B8u, w);
        if ((int16_t)w >= 0)                       /* 0x04729A */
            r->d[3] = 0x00000002u;                 /* 0x04729C */
    }

    r->a[0] = 0x000C1438u;                         /* 0x04729E lea.l $c1438.l, a0 */
    r->d[0] = rd32(m, a4 + 0x1C0u);                /* 0x0472A4 movem.l $1c0(a4), d0-d1 */
    r->d[1] = rd32(m, a4 + 0x1C4u);
    r->d[2] = rd32(m, a4 + 0x1C8u);                /* 0x0472AA move.l $1c8(a4), d2 */
    if (r->d[2] == 0u) {                           /* 0x0472AE bne.b $472b8 */
        push_long(m, r, 0x000472B6u);              /* 0x0472B0 jsr $2d904.l */
        if (Gl_02D904(m, r) < 0)
            return -1;
    } else {
        /* 0x0472B8..0x0472BC (no capture reaches it yet, not counted) */
        push_long(m, r, 0x000472BEu);
        if (Gl_029AB2(m, r) < 0)
            return -1;
    }

    r->a[0] = 0x000C1426u;                         /* 0x0472BE lea.l $c1426.l, a0 */
    r->d[5] = 0u;                                  /* 0x0472C4 moveq #$0, d5 */
    if (rd8(m, a4 + 0x1BAu) != 0u)                 /* 0x0472C6..0x0472CA */
        r->d[5] = 1u;                              /* 0x0472CC moveq #$1, d5 */
    r->d[0] = rd32(m, a4 + 0x1C0u);                /* 0x0472CE movem.l $1c0(a4), d0-d1 */
    r->d[1] = rd32(m, a4 + 0x1C4u);
    r->d[2] = rd32(m, a4 + 0x1C8u);                /* 0x0472D4 move.l $1c8(a4), d2 */
    if (r->d[2] == 0u) {                           /* 0x0472D8 bne.b $472e2 */
        push_long(m, r, 0x000472E0u);              /* 0x0472DA jsr $2db44.l */
        if (Gl_02DB44(m, r) < 0)
            return -1;
    } else {
        /* 0x0472E2..0x0472EC (no capture reaches it yet, not counted) */
        r->d[2] += 0x00000100u;
        push_long(m, r, 0x000472EEu);
        if (Gl_029BD8(m, r) < 0)
            return -1;
    }

    wr16(m, a4 + 0x1BCu, (uint16_t)r->d[0]);       /* 0x0472EE movem.w d0-d1, $1bc(a4) */
    wr16(m, a4 + 0x1BEu, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x1BBu, (uint8_t)r->d[4]);         /* 0x0472F4 move.b d4, $1bb(a4) */

    w = rd16(m, a4 + 0x1B2u);                      /* 0x0472F8 move.w $1b2(a4), d2 */
    r->d[2] = set_word(r->d[2], w);
    if ((int16_t)w < 0) {                          /* 0x0472FC bmi.b $4732c */
        /* 0x04732C (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }

    r->a[0] = a4 + 0x01D8u;                        /* 0x0472FE lea.l $1d8(a4), a0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x1BCu); /* 0x047302 movem.w $1bc(a4), d0-d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x1BEu);
    r->d[5] = rd32(m, a4 + 0x1C0u);                /* 0x047308 movem.l $1c0(a4), d5-d7 */
    r->d[6] = rd32(m, a4 + 0x1C4u);
    r->d[7] = rd32(m, a4 + 0x1C8u);
    if (r->d[7] == 0u) {                           /* 0x04730E..0x047310 tst.l d7 ; bne */
        /* Gl_0306E6 in gunlock/src overwrites bits 31..8 of D1 on move.b (a0),d1 / move.b 2(a0),d1; preserve them per 68k semantics. */
        uint32_t d1_hi = r->d[1] & 0xFFFFFF00u;
        int rc = Gl_0306E6(m, r);                  /* 0x047312 jmp $306e6.l */
        r->d[1] = d1_hi | (r->d[1] & 0xFFu);
        return rc;
    }

    /* 0x047318..0x04732A (no capture reaches it yet, not counted) */
    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);
    r->d[2] = set_word(r->d[2], 0x0002u);
    r->d[3] = set_word(r->d[3], 0x0006u);
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x1BBu);
    return Gl_030446(m, r);
}

int Gl_04745C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int16_t y = (int16_t)rd16(m, a4 + 0x1BEu);     /* 0x04745C cmpi.w #$ff20, $1be(a4) */
    int32_t dx, dy;

    if (y <= (int16_t)0xFF20u) {                   /* 0x047462 ble.b $474a0 */
        wr16(m, a4 + 0x1B0u, 0u);                  /* 0x0474A0 clr.w $1b0(a4) */
        r->a[7] += 4u;                             /* 0x0474A4 rts */
        return 0;
    }

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x1DCu)); /* 0x047464 move.w $1dc(a4), d0 */
    r->d[1] = set_word(r->d[1], 0x0400u);          /* 0x047468 move.w #$400, d1 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | 0xC0u;     /* 0x04746C move.b #$c0, d2 */
    push_long(m, r, 0x00047476u);                  /* 0x047470 jsr $3a982.l */
    if (Gl_03A982(m, r) < 0)
        return -1;

    wr16(m, a4 + 0x1DCu, (uint16_t)r->d[0]);       /* 0x047476 move.w d0, $1dc(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x1DCu); /* 0x04747A move.b $1dc(a4), d0 */
    r->d[1] = set_word(r->d[1], 0x0180u);          /* 0x04747E move.w #$180, d1 */
    push_long(m, r, 0x00047488u);                  /* 0x047482 jsr $4b638.l */
    if (Gl_04B638(m, r) < 0)
        return -1;

    dx = (int32_t)(r->d[0] - rd32(m, a4 + 0x1CCu)) >> 4; /* 0x047488, 0x047490 */
    dy = (int32_t)(r->d[1] - rd32(m, a4 + 0x1D0u)) >> 4; /* 0x04748C, 0x047492 */
    r->d[0] = (uint32_t)dx;
    r->d[1] = (uint32_t)dy;
    wr32(m, a4 + 0x1CCu, rd32(m, a4 + 0x1CCu) + r->d[0]); /* 0x047494 add.l d0, $1cc(a4) */
    wr32(m, a4 + 0x1D0u, rd32(m, a4 + 0x1D0u) + r->d[1]); /* 0x047498 add.l d1, $1d0(a4) */

    return tail_4717C(m, r);                       /* 0x04749C bra.w $4717c */
}
