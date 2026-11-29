/* ROM 0x0A44AA: detect a join, update the player flags and enqueue the event. */
#include "ea_auto.h"

/* divu.w #imm,dn */
static void h_divu(const f3mem_t *m, uint32_t *dn, uint16_t divisor)
{
    (void)m;
    uint32_t q = *dn / divisor;
    uint32_t rm = *dn % divisor;
    if (q > 0xFFFFu)
        return;                                  /* overflow: Dn unchanged */
    *dn = (rm << 16) | q;
}

static void format_decimal(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    uint32_t a6, a0, d5, d7;
    uint32_t d4;
    uint16_t d1, d2, d3;

    push_long(m, r, r->a[6]);                    /* 0x0007A6+4 link.w a6,#$0 */
    a6 = r->a[7];
    push_movem(m, r, 0x01BEu);                   /* movem.l d1-d5/d7/a0,-(a7) */
    d7 = rd32(m, a6 + 0x08u);                    /* move.l $8(a6),d7 */
    a0 = rd32(m, a6 + 0x0Cu);                    /* movea.l $c(a6),a0 */
    d1 = rd16(m, a6 + 0x10u);                    /* move.w $10(a6),d1 */
    d2 = rd16(m, a6 + 0x12u);                    /* move.w $12(a6),d2 */

    h_divu(m, &d7, 0x2710u);                     /* divu.w #$2710,d7 */
    d5 = d7 & 0xFFFFu;                           /* clr.l d5 ; move.w d7,d5 */
    d7 &= 0xFFFF0000u;                           /* clr.w d7 */
    d7 = (d7 << 16) | (d7 >> 16);                /* swap d7 */
    d3 = 8;                                      /* moveq #$8,d3 */
    d4 = 1000;                                   /* move.l #$3e8,d4 */

L_DIV:
    h_divu(m, &d5, d4);                          /* divu.w d4,d5 */
    if ((uint16_t)d5 > 0u)                       /* cmpi.w #$0,d5 ; bhi */
        goto L_EMIT;
    if (d3 <= 1)                                 /* cmpi.w #$1,d3 ; ble */
        goto L_EMIT;
    d3--;                                        /* subq.w #$1,d3 */
    if (d3 != 4) {                               /* cmpi.w #$4,d3 ; bne */
        h_divu(m, &d4, 10u);                     /* divu.w #$a,d4 */
        d4 &= 0xFFFFu;                           /* andi.l #$ffff,d4 */
        d5 &= 0xFFFF0000u;                       /* clr.w d5 */
        d5 = (d5 << 16) | (d5 >> 16);            /* swap d5 */
        goto L_DIV;
    }
    d4 = 1000;                                   /* move.l #$3e8,d4 */
    d5 = d7;                                     /* move.l d7,d5 */
    goto L_DIV;

L_EMIT:
    d2 = (uint16_t)(d2 - d3);                    /* sub.w d3,d2 */
    while ((int16_t)d2 > 0) {                    /* cmpi.w #$0,d2 ; ble */
        wr8(m, a0, (uint8_t)d1); a0++;           /* move.b d1,(a0)+ */
        d2--;                                    /* subq.w #$1,d2 */
    }

L_DIGIT:
    d5 = (d5 & 0xFFFF0000u) | ((uint16_t)(d5 | 0x30u));  /* ori.w #$30,d5 */
    wr8(m, a0, (uint8_t)d5); a0++;               /* move.b d5,(a0)+ */
    if (d3 <= 1)                                 /* cmpi.w #$1,d3 ; ble */
        goto L_END;
    d3--;                                        /* subq.w #$1,d3 */
    if (d3 != 4) {                               /* cmpi.w #$4,d3 ; bne */
        h_divu(m, &d4, 10u);                     /* divu.w #$a,d4 */
        d4 &= 0xFFFFu;
        d5 &= 0xFFFF0000u;
        d5 = (d5 << 16) | (d5 >> 16);
    } else {
        d4 = 1000;                               /* move.l #$3e8,d4 */
        d5 = d7;                                 /* move.l d7,d5 */
    }
    h_divu(m, &d5, d4);                          /* divu.w d4,d5 */
    goto L_DIGIT;

L_END:
    wr8(m, a0, 0u);                              /* move.b #$0,(a0)+ */
    a0++;

    /* movem.l (a7)+,d1-d5/d7/a0 ; unlk a6 ; rts */
    r->d[1] = rd32(m, a6 - 28u);
    r->d[2] = rd32(m, a6 - 24u);
    r->d[3] = rd32(m, a6 - 20u);
    r->d[4] = rd32(m, a6 - 16u);
    r->d[5] = rd32(m, a6 - 12u);
    r->d[7] = rd32(m, a6 - 8u);
    r->a[0] = rd32(m, a6 - 4u);
    r->a[6] = rd32(m, a6);                       /* unlk */
    r->a[7] = sp + 4u;                           /* rts pops the caller's PC */
}

/* 0x00077C: enqueue a byte in the 128-byte ring. */
static void queue_byte(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t head = rd16(m, a5 - 0x7F80u);

    r->a[0] = a5 - 0x8000u;
    wr8(m, r->a[0] + (int16_t)head, rd8(m, r->a[7] + 4u));
    head = (uint16_t)(head + 1u);
    if (head == 0x80u)
        head = 0u;
    r->d[0] = head != rd16(m, a5 - 0x7F7Eu);
    if (r->d[0])
        wr16(m, a5 - 0x7F80u, head);
    r->a[7] += 4u;
}

static void push_byte(const f3mem_t *m, f3regs_t *r, uint8_t byte)
{
    r->a[7] -= 2u;
    wr8(m, r->a[7], byte);
}

/* 0x000722: format a field and pack the ASCII pairs for the queue. */
static void queue_decimal(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[6]);
    r->a[6] = r->a[7];
    push_long(m, r, r->d[2]);
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] + 12u) * 2u);
    push_word(m, r, (uint16_t)r->d[0]);
    push_word(m, r, 0x30u);
    push_long(m, r, r->a[5] - 0x7F7Cu);
    push_long(m, r, rd32(m, r->a[6] + 8u));
    push_long(m, r, 0x000742u);
    format_decimal(m, r);
    r->a[7] += 12u;

    /* 0x000746 */
    r->a[0] = r->a[5] - 0x7F7Cu;
    r->d[2] = set_word(r->d[2], rd16(m, r->a[6] + 12u) - 1u);
    do {
        uint8_t high = (uint8_t)(rd8(m, r->a[0]++) - 0x30u);
        uint8_t low = (uint8_t)(rd8(m, r->a[0]++) - 0x30u);
        uint8_t packed = (uint8_t)((high << 4) | low);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | packed;
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | low;
        push_long(m, r, r->a[0]);
        push_byte(m, r, packed);
        push_long(m, r, 0x00076Au);
        queue_byte(m, r);
        r->a[0] = rd32(m, r->a[7] + 2u);
        r->a[7] += 6u;
        r->d[2] = set_word(r->d[2], r->d[2] - 1u);
    } while ((uint16_t)r->d[2] != 0xFFFFu);

    /* 0x000774 */
    r->d[2] = rd32(m, r->a[7]);
    r->a[7] = r->a[6];
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 8u;
}

/* 0x00046A / 0x00049E: the packet layouts differ only in opcode and PCs. */
static void queue_join(const f3mem_t *m, f3regs_t *r, int joined)
{
    push_long(m, r, r->a[6]);
    r->a[6] = r->a[7];
    uint8_t opcode = rd8(m, r->a[6] + 8u) | (joined ? 0xA8u : 0xB0u);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | opcode;
    push_byte(m, r, opcode);
    push_long(m, r, joined ? 0x00047Cu : 0x0004B0u);
    queue_byte(m, r);
    r->a[7] += 2u;

    /* 0x00047E / 0x0004B2 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[6] + 10u);
    push_word(m, r, 2u);
    push_long(m, r, r->d[0]);
    push_long(m, r, joined ? 0x00048Eu : 0x0004C2u);
    queue_decimal(m, r);
    r->a[7] += 6u;

    /* 0x000490 / 0x0004C4 */
    push_byte(m, r, 0xFFu);
    push_long(m, r, joined ? 0x000498u : 0x0004CCu);
    queue_byte(m, r);
    r->a[7] = r->a[6];
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 8u;
}

/* 0x000B1E / 0x000B24: deduct the credit or update the split counter. */
static void deduct_credit(const f3mem_t *m, f3regs_t *r, int joined)
{
    uint32_t a5 = r->a[5];
    uint32_t credit = a5 - 0x7F70u;
    uint16_t cost = rd16(m, a5 - 0x7F5Eu);

    if (joined)
        r->d[0] = set_word(r->d[0], cost);
    if (!joined || !cost) {
        wr16(m, credit, rd16(m, credit) - 1u);
    } else {
        /* 0x000B2A */
        uint32_t counter = a5 - 0x7F6Eu;
        uint16_t balance = rd16(m, counter);
        if ((int16_t)cost > (int16_t)balance) {
            wr16(m, credit, rd16(m, credit) - 1u);
            uint16_t delta = rd16(m, a5 - 0x7F5Cu) - cost;
            r->d[0] = set_word(r->d[0], delta);
            wr16(m, counter, balance + delta);
        } else {
            wr16(m, counter, balance - cost);
        }
        r->sr &= 0xF0FFu;
    }
    r->a[7] += 4u;
}

/* 0x0A478E: check the requested player bit and credit state. */
static void check_join_credit(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    if (!(rd8(m, a5 - 0x6105u) & (1u << (r->d[1] & 7u)))) {
        if (rd8(m, a5 - 0x7F2Du))
            goto free_play;
        /* 0x0A479A */
        push_long(m, r, 0x0A47A0u);
        if (rd16(m, a5 - 0x7F5Eu) == 0u) {
            r->d[0] = (r->d[0] & 0xFFFFFF00u)
                    | (rd16(m, a5 - 0x7F70u) ? 0u : 0xFFu);
        } else if (rd16(m, a5 - 0x7F70u)) {
            r->d[0] = 0u;
        } else {
            uint16_t need = rd16(m, a5 - 0x7F6Eu);
            r->d[0] = need ? set_word(r->d[0], rd16(m, a5 - 0x7F5Cu) - need)
                           : UINT32_MAX;
        }
        r->a[7] += 4u;
    } else {
        /* 0x0A47A4 */
        r->d[0] = set_word(r->d[0], 0xFFFFu);
        if (rd8(m, a5 - 0x7F2Eu)) {
            if (rd8(m, a5 - 0x7F2Du))
                goto free_play;
            push_long(m, r, 0x0A47BAu);
            uint16_t cost = rd16(m, a5 - 0x7F5Eu);
            if (!cost) {
                r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x7F70u) ? 0u : 0xFFu);
            } else {
                uint16_t need = rd16(m, a5 - 0x7F6Eu);
                r->d[0] = (int16_t)cost <= (int16_t)need || rd16(m, a5 - 0x7F70u)
                        ? 0u : set_word(r->d[0], cost - need);
            }
            r->a[7] += 4u;
        }
    }
    /* 0x0A47A0 / 0x0A47BA */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)r->d[0];
    r->a[7] += 4u;
    return;

free_play: /* 0x0A47BE */
    r->d[0] = set_word(r->d[0], 0u);
    r->d[1] = set_word(r->d[1], 0u);
    r->a[7] += 4u;
}

/* 0x0069F4 call frame. The RTS consumes the pushed PC. */
static void copy_text(const f3mem_t *m, f3regs_t *r, uint16_t palette,
                      uint32_t dst, uint32_t src, uint32_t ret)
{
    uint32_t sp = r->a[7];
    push_word(m, r, palette);
    push_long(m, r, dst);
    push_long(m, r, src);
    push_long(m, r, ret);
    Ea_0069F4(m, r);
    r->a[7] = sp;
}

/* 0x0A46E6 / 0x0A473A: tail paths for the two start buttons. */
static void update_start_text(const f3mem_t *m, f3regs_t *r, unsigned player)
{
    uint32_t a5 = r->a[5];
    push_movem(m, r, 0x000Fu);
    r->d[2] = player ? 0x61C0A8u : 0x61C086u;
    push_long(m, r, player ? 0x0A4748u : 0x0A46F4u);

    /* 0x0A4A1C */
    copy_text(m, r, 5u, r->d[2], 0x0A4E3Au, 0x0A4A2Eu);
    wr16(m, a5 - 0x6100u, 0x3Cu);
    wr16(m, a5 - 0x60FEu, 0u);
    r->a[7] += 4u;

    /* 0x0A46F4 / 0x0A4748 */
    if ((int16_t)rd16(m, a5 - 0x6104u) >= 0) {
        uint32_t dst = player ? 0x61C0C6u : 0x61C082u;
        for (unsigned i = 0; i < 4; ++i)
            wr16(m, dst + 2u * i, 0x6FCu + i);
        copy_text(m, r, 3u, player ? 0x61C144u : 0x61C100u, 0x0A4ED8u,
                  player ? 0x0A4784u : 0x0A4730u);
    }
    for (unsigned i = 0; i < 4; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    r->a[7] += 20u;
}

/* 0x0A468C */
static void detect_start(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (!(rd8(m, a5 - 0x6105u) & 1u)) {
        r->d[1] = set_word(r->d[1], 2u);
        push_long(m, r, 0x0A469Cu);
        check_join_credit(m, r);
        if (!(uint8_t)r->d[1]) {
            r->d[3] = set_word(r->d[3], 0u);
            r->d[2] = set_word(r->d[2], 0u);
            if (!(rd8(m, a5 - 0x7F48u) & 0x80u)) {
                update_start_text(m, r, 0u);
                return;
            }
        }
        r->d[3] = set_word(r->d[3], 0xFFFFu);
    }
    /* 0x0A46B4 */
    if (!(rd8(m, a5 - 0x7F32u) & 1u) && !(rd8(m, a5 - 0x6105u) & 2u)) {
        r->d[1] = set_word(r->d[1], 3u);
        push_long(m, r, 0x0A46CCu);
        check_join_credit(m, r);
        if (!(uint8_t)r->d[1]) {
            r->d[3] = set_word(r->d[3], 1u);
            r->d[2] = set_word(r->d[2], 1u);
            if (!(rd8(m, a5 - 0x7F44u) & 0x80u)) {
                update_start_text(m, r, 1u);
                return;
            }
        }
        r->d[3] = set_word(r->d[3], 0xFFFFu);
    }
    r->a[7] += 4u;
}

/* 0x0A4C70 */
static void clear_join_text(const f3mem_t *m, f3regs_t *r)
{
    push_movem(m, r, 3u);
    copy_text(m, r, 8u, 0x61C820u, 0x0A4D58u, 0x0A4C8Au);
    copy_text(m, r, 8u, 0x61C8A0u, 0x0A4D58u, 0x0A4CA4u);
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 12u;
}

int Ea_0A44AA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t flags = a5 - 0x6105u;

    /* 0x0A44AA */
    push_long(m, r, 0x0A44AEu);
    detect_start(m, r);
    if ((int16_t)r->d[3] < 0)
        goto done;

    /* 0x0A44B2 */
    wr8(m, a5 - 0x7854u, rd8(m, a5 - 0x7854u) & 0xF7u);
    wr8(m, flags, rd8(m, flags) | (1u << (r->d[3] & 7u)));
    wr32(m, a5 - 0x60F8u, rd32(m, a5 - 0x60F8u) + 0xE10u);
    push_long(m, r, 0x0A44C8u);
    clear_join_text(m, r);
    if (rd8(m, a5 - 0x7F2Du))
        goto done;

    /* 0x0A44CE */
    r->d[3] = set_word(r->d[3], r->d[3] + 2u);
    int joined = (rd8(m, flags) & (1u << (r->d[3] & 7u))) != 0;
    push_long(m, r, joined ? 0x0A44F6u : 0x0A44DCu);
    deduct_credit(m, r, joined);
    if (joined)
        wr16(m, a5 - 0x7850u, 0u);
    r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x6102u) + 1u);
    push_word(m, r, (uint16_t)r->d[0]);
    push_byte(m, r, (uint8_t)r->d[2]);
    push_long(m, r, joined ? 0x0A450Au : 0x0A44ECu);
    queue_join(m, r, joined);
    r->a[7] += 4u;

done: /* 0x0A44EE / 0x0A450C */
    r->a[7] += 4u;
    return 0;
}
