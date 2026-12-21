/* ROM 0x006360: update a paired throw, release the opponent's task, and
 * transfer control to the fighter jump state at 0x005D4A.
 * ROM 0x0063CA: Ghidra's separate entry for the displacement word ($0004) of the move.w $4(a1),d0 at 0x0063C8, mid-instruction inside this routine (covered by this translation).
 */
#include "kk_auto.h"

/* ROM 0x007C68: add D0.w to the opponent's throw counter. */
static void add_throw_counter(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[3] + 0xEAu;
    wr16(m, addr, (uint16_t)(rd16(m, addr) + r->d[0])); /* 0x007C68 */
    r->a[7] += 4u;                                    /* 0x007C6C rts */
}

/* ROM 0x00656A: count input changes and adjust the throw duration. */
static void update_throw_duration(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a4 = r->a[4];

    if (rd8(m, r->a[5] + 0x139Au) != 0u) {            /* 0x00656A..0x00656E */
        r->a[7] += 4u;                                /* 0x006626 rts */
        return;
    }

    if (rd8(m, a4 + 6u) == 0u) {                       /* 0x006572..0x006576 */
        uint16_t end = rd16(m, a4);                   /* 0x006578 */
        r->d[2] = set_word(r->d[2], end);
        for (unsigned i = 0; i < 3u && rd16(m, a2 + 0x62u) != end; ++i) { /* 0x00657C..0x006580, 0x00659C..0x0065A0, 0x0065BC..0x0065C0 */
            uint8_t mask = i == 0u ? 0x0Fu : (i == 1u ? 0x70u : 0xFFu);
            uint32_t offset = i == 2u ? 0x68u : 0x66u;
            uint8_t before = rd8(m, a2 + offset) & mask;      /* 0x006582/0x00658A, 0x0065A2/0x0065AA, 0x0065C2 */
            uint8_t after = rd8(m, a2 + offset + 1u) & mask;  /* 0x006586/0x00658E, 0x0065A6/0x0065AE, 0x0065C6 */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | before;
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | after;
            if (before != after) {                          /* 0x006592..0x006594, 0x0065B2..0x0065B4, 0x0065CA..0x0065CC */
                wr16(m, a2 + 0x62u, (uint16_t)(rd16(m, a2 + 0x62u) + 1u)); /* 0x006596, 0x0065B6, 0x0065CE */
                r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] - 1u)); /* 0x00659A, 0x0065BA, 0x0065D2 */
            }
        }
    }

    uint32_t opponent = rd32(m, a2 + 0x6Cu);
    for (unsigned i = 0; i < 3u; ++i) {
        uint8_t mask = i == 0u ? 0x0Fu : (i == 1u ? 0x70u : 0xFFu);
        uint32_t offset = i == 2u ? 0x68u : 0x66u;
        uint8_t before = rd8(m, opponent + offset) & mask;      /* 0x0065D4/0x0065E4, 0x0065F2/0x006602, 0x006610 */
        uint8_t after = rd8(m, opponent + offset + 1u) & mask;  /* 0x0065DC/0x0065E8, 0x0065FA/0x006606, 0x006618 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | before;
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | after;
        if (before != after)                                 /* 0x0065EC..0x0065EE, 0x00660A..0x00660C, 0x006620..0x006622 */
            r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] + 2u)); /* 0x0065F0, 0x00660E, 0x006624 */
    }

    r->a[7] += 4u;                                    /* 0x006626 rts */
}

/* ROM 0x000C34: remove the opponent's task by ID and allocate its replacement. */
static int replace_task(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, rd16(m, r->a[7] + 4u));            /* 0x000C34 */
    push_long(m, r, 0x000C3Cu);                        /* 0x000C38 */
    if (Kk_000B56(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                    /* 0x000C3C */
    return Kk_000C3E(m, r);                            /* 0x000C3E fall through */
}

/* ROM 0x006506: advance the paired pose record when the current one expires. */
static int advance_pose(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t end = rd16(m, r->a[4]);                   /* 0x006506 */
    r->d[0] = set_word(r->d[0], end);
    if ((int16_t)end <= (int16_t)rd16(m, a2 + 0x62u)) { /* 0x00650A..0x00650E */
        r->a[1] += 0xEu;                              /* 0x006510 */
        r->d[7] = 0u;                                 /* 0x006514 */
        wr8(m, a2 + 3u, rd8(m, a2 + 3u) & ~1u);       /* 0x006516 */
        if ((int16_t)rd16(m, r->a[1]) < 0)             /* 0x00651C..0x00651E */
            /* 0x006520 (no capture reaches it yet, not counted) */
            r->a[1] = rd32(m, r->a[1] + 2u);          /* 0x006520 */
    }
    return Kk_00631A(m, r);                            /* 0x006524..0x006566 same pose selection as 0x00631A */
}

static int grapple_frame(const f3mem_t *m, f3regs_t *r, uint32_t a2, uint32_t a3)
{
    uint8_t event = rd8(m, r->a[4] + 6u);
    if ((uint16_t)r->d[7] == 0u && event == 1u) {       /* 0x006432..0x00643C */
        /* 0x00643E (no capture reaches it yet, not counted) */
        r->a[0] = r->a[4];                            /* 0x00643E */
        push_long(m, r, r->a[1]);                     /* 0x006440 */
        r->a[1] = rd32(m, a2 + 0x6Cu);                /* 0x006444 */
        push_long(m, r, 0x00644Eu);                   /* 0x006448 */
        if (Kk_03CF3E(m, r) < 0)
            return -1;
        r->a[1] = rd32(m, r->a[7]);                   /* 0x00644E */
        r->a[7] += 4u;
        r->d[7] = UINT32_MAX;                         /* 0x006452 */
        if (rd8(m, r->a[5] + 0x139Au) == 0u &&         /* 0x006454..0x006458 */
            (int16_t)rd16(m, a3 + 0x60u) < 0) {       /* 0x00645A..0x00645E */
            wr16(m, a2 + 0x64u, 0x1Eu);              /* 0x006460 */
            wr8(m, r->a[5] + 0x139Au, 0xFFu);         /* 0x006466 */
            r->d[6] = 0u;                             /* 0x00646A */
        }
    }

    if ((rd8(m, a2 + 3u) & 1u) == 0u &&               /* 0x00646C..0x006472 */
        rd8(m, r->a[4] + 6u) == 2u) {                 /* 0x006474..0x00647A */
        /* 0x00647C (no capture reaches it yet, not counted) */
        uint8_t facing = rd8(m, a2 + 0xCu) & 1u;
        uint16_t fighter = (uint16_t)(rd16(m, a3 + 0x14u) - 6u + rd16(m, a2 + 0xB4u));
        uint16_t x = rd16(m, a2 + 0xB0u);
        r->d[0] = ((uint32_t)facing << 16) | fighter;  /* 0x00647C..0x00648C */
        if (facing == 0u)                            /* 0x006494..0x00649A */
            x = (uint16_t)-x;                        /* 0x00649C */
        r->d[2] = set_word(r->d[2], (uint16_t)(x + rd16(m, a2 + 4u))); /* 0x006490, 0x00649E */
        r->d[3] = set_word(r->d[3], (uint16_t)(rd16(m, a2 + 8u) + rd16(m, a2 + 0xB2u))); /* 0x0064A2..0x0064A6 */
        push_long(m, r, r->a[1]);                     /* 0x0064AA */
        push_long(m, r, 0x0064B4u);                   /* 0x0064AE */
        if (Kk_03D3EE(m, r) < 0)
            return -1;
        r->a[1] = rd32(m, r->a[7]);                   /* 0x0064B4 */
        r->a[7] += 4u;
        wr8(m, a2 + 3u, rd8(m, a2 + 3u) | 1u);        /* 0x0064B8 */
        push_long(m, r, r->d[0]);                     /* 0x0064BE */
        r->d[0] = set_word(r->d[0], rd16(m, a2 + 0xBEu)); /* 0x0064C2 */
        push_long(m, r, 0x0064CCu);                   /* 0x0064C6 */
        if (Kk_007C16(m, r) < 0)
            return -1;
        r->d[0] = rd32(m, r->a[7]);                   /* 0x0064CC */
        r->a[7] += 4u;
        r->d[0] = set_word(r->d[0], 8u);              /* 0x0064D0 */
        push_long(m, r, 0x0064D8u);                   /* 0x0064D4 */
        add_throw_counter(m, r);
        r->d[0] = set_word(r->d[0], 5u);              /* 0x0064D8 */
        push_long(m, r, 0x0064E0u);                   /* 0x0064DC */
        /* 0x007C6E (no capture reaches it yet, not counted) */
        wr16(m, a3 + 0xECu, (uint16_t)(rd16(m, a3 + 0xECu) + r->d[0]));
        r->a[7] += 4u;
        push_long(m, r, 0x0064E4u);                   /* 0x0064E0 */
        if (Kk_007BC2(m, r) < 0)
            return -1;
    }

    wr32(m, a2 + 8u, 0u);                             /* 0x0064E4 */
    push_long(m, r, 0x0064ECu);                        /* 0x0064E8 */
    if (advance_pose(m, r) < 0)
        return -1;
    wr16(m, a2 + 8u, rd16(m, r->a[1] + 0xCu));         /* 0x0064EC */
    push_long(m, r, 0x0064F6u);                        /* 0x0064F2 */
    if (Kk_007B8A(m, r) < 0)
        return -1;

    push_long(m, r, r->a[3]);                          /* 0x0064F6 movem.l d6/a1/a3,-(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[6]);
    push_long(m, r, 0x0064FEu);                        /* 0x0064FA */
    if (Kk_0066DE(m, r) < 0)
        return -1;
    r->d[6] = rd32(m, r->a[7]);                        /* 0x0064FE movem.l (a7)+,d6/a1/a3 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[3] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    return 0;
}

int Kk_006360(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2], a3 = r->a[3];
    uint32_t a5 = r->a[5];

    push_long(m, r, 0x006364u);                        /* 0x006360 */
    if (Kk_0066D0(m, r) < 0)
        return -1;
    push_long(m, r, r->d[0]);                          /* 0x006364 */
    r->d[0] = set_word(r->d[0], rd16(m, a3 + 0x14u));  /* 0x006368 */
    push_long(m, r, 0x006372u);                        /* 0x00636C */
    if (Kk_007C2E(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7]);                        /* 0x006372 */
    r->a[7] += 4u;

    wr8(m, a3, rd8(m, a3) | 4u);                       /* 0x006376 */
    wr8(m, a3 + 1u, rd8(m, a3 + 1u) & ~0x10u);         /* 0x00637C */
    wr8(m, a2 + 2u, rd8(m, a2 + 2u) | 4u);            /* 0x006382 */
    wr8(m, a3 + 2u, rd8(m, a3 + 2u) & ~0x10u);         /* 0x006388 */
    wr32(m, a3 + 4u, rd32(m, a2 + 4u));                /* 0x00638E */
    wr32(m, a2 + 0x34u, 0u);                           /* 0x006394 */
    wr32(m, a2 + 0x38u, 0u);                           /* 0x006398 */
    wr32(m, a2 + 0x3Cu, 0u);                           /* 0x00639C */
    wr32(m, a2 + 0x40u, 0u);                           /* 0x0063A0 */
    wr16(m, a2 + 0x62u, 0u);                           /* 0x0063A4 */
    wr16(m, a2 + 0x1Eu, 0u);                           /* 0x0063A8 */
    r->d[6] = 0u;                                     /* 0x0063AC */
    r->d[7] = 0u;                                     /* 0x0063AE */
    r->d[0] = set_word(r->d[0], 0x1Eu);                /* 0x0063B0 */
    push_long(m, r, 0x0063B8u);                        /* 0x0063B4 */
    add_throw_counter(m, r);

    for (;;) {                                        /* 0x006502 bra.w $63b8 */
        push_long(m, r, 0x0063BCu);                    /* 0x0063B8 */
        update_throw_duration(m, r);
        if (rd16(m, a2 + 0x5Eu) != 0u ||               /* 0x0063BC..0x0063C0 */
            (int16_t)(uint16_t)r->d[6] >= 0x50)        /* 0x0063C2..0x0063C6 */
            break;
        if (grapple_frame(m, r, a2, a3) < 0)
            return -1;
    }

    uint16_t x = rd16(m, r->a[1] + 4u);                /* 0x0063C8 */
    if ((rd8(m, a2 + 0xCu) & 1u) == 0u)                /* 0x0063CC..0x0063D2 */
        x = (uint16_t)-x;                              /* 0x0063D4 */
    x = (uint16_t)(x + rd16(m, a2 + 4u));              /* 0x0063D6 */
    r->d[0] = set_word(r->d[0], x);
    wr16(m, a3 + 4u, x);                               /* 0x0063DA */
    push_long(m, r, a3);                               /* 0x0063DE */
    push_word(m, r, rd16(m, a3 + 0x14u));              /* 0x0063E0 */
    push_long(m, r, 0x0063E8u);                        /* 0x0063E4 */
    if (replace_task(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                    /* 0x0063E8 */

    r->d[2] = rd32(m, r->a[4] - 4u);                   /* 0x0063EA */
    r->a[4] -= r->d[2] != 0u ? 0x1Au : 0x10u;         /* 0x0063EE..0x0063F6 */
    push_long(m, r, 0x0063FEu);                        /* 0x0063FA */
    if (Kk_00631A(m, r) < 0)
        return -1;
    wr8(m, a2 + 2u, rd8(m, a2 + 2u) & ~4u);           /* 0x0063FE */
    wr8(m, a2 + 3u, rd8(m, a2 + 3u) & ~1u);           /* 0x006404 */
    wr16(m, a2 + 0x1Cu, rd16(m, a2 + 0xBCu));          /* 0x00640A */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));          /* 0x006410 */
    wr8(m, a5 + 0x3C25u, 0xFFu);                      /* 0x006416 */
    wr16(m, a2 + 0x5Eu, 0u);                          /* 0x00641A */
    r->d[0] = set_word(r->d[0], rd16(m, a3 + 0x56u));  /* 0x00641E */
    r->d[1] = set_word(r->d[1], rd16(m, a3 + 0x0Cu));  /* 0x006422 */
    r->d[2] = set_word(r->d[2], rd16(m, a3 + 4u));     /* 0x006426 */
    push_long(m, r, 0x00642Eu);                        /* 0x00642A */
    if (Kk_0075CC(m, r) < 0)
        return -1;
    r->pc = 0x005D4Au;                                /* 0x00642E jmp $5d4a(pc) */
    return 0;
}
