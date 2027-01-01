/* ROM 0x089CD2: BG/scroll debug viewer coroutine (draws window, sprite/palette/info, polls D-pad/buttons, yields at trap #5, cleans up on exit). */
#include "pb_auto.h"

/* Push 68020 format-0 exception frame and branch to trap vector handler. */
static void trap_frame_089CD2(const f3mem_t *m, f3regs_t *r, uint16_t vec_off, uint32_t ret_pc, uint32_t handler_pc)
{
    uint16_t sr = (uint16_t)r->sr;

    push_word(m, r, vec_off);
    push_long(m, r, ret_pc);
    push_word(m, r, sr);
    r->sr = (uint16_t)((sr & 0x3FFFu) | 0x2000u);
    r->pc = handler_pc;
}

/* Helper 089F36 (not counted here): enqueue 4-bank palette transfers for entry D0.l via Pb_002E0E. */
static int sub_089F36(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = (r->d[0] - 1u) << 2;
    uint32_t a0 = rd32(m, a5 - 0x0414u);
    uint32_t a1 = rd32(m, a0 + d0);
    uint16_t d1w = rd16(m, a5 - 0x0400u);
    uint16_t d7w = rd16(m, a1);
    uint32_t d2;

    push_long(m, r, r->d[2]);
    a1 += 2u;
    r->d[0] = d0;
    r->a[0] = a0;
    do {
        d2 = rd32(m, a1);
        a1 += 4u;
        for (int k = 0; k < 4; k++) {
            r->d[1] = set_word(r->d[1], d1w);
            r->d[2] = d2;
            push_word(m, r, 0x0010u);
            push_word(m, r, d1w);
            push_long(m, r, d2);
            push_long(m, r, 0x00089F5Cu + (uint32_t)k * 0x1Au);
            if (Pb_002E0E(m, r) < 0) return -1;
            r->a[7] += 8u;
            d1w = (uint16_t)(d1w + 1u);
            {
                uint32_t res = d2 + 0x40u;
                r->sr &= ~0x001Fu;
                if (res < d2) r->sr |= 0x0011u;
                if (res == 0u) r->sr |= 0x0004u;
                if ((res & 0x80000000u) != 0u) r->sr |= 0x0008u;
                if (((d2 ^ res) & (0x40u ^ res) & 0x80000000u) != 0u) r->sr |= 0x0002u;
                d2 = res;
            }
        }
        d7w = (uint16_t)(d7w - 1u);
    } while (d7w != 0xFFFFu);

    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = d2;
    r->d[7] = set_word(r->d[7], d7w);
    r->a[1] = a1;
    r->d[2] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;
    return 0;
}

/* Helper 089F2E (not counted here): skip palette load if D0 == -(0x40C)(A5). */
static int sub_089F2E(const f3mem_t *m, f3regs_t *r)
{
    if (r->d[0] == rd32(m, r->a[5] - 0x040Cu)) {
        r->a[7] += 4u;
        return 0;
    }
    return sub_089F36(m, r);
}

/* Helper 089FC0 (not counted here): skip info redraw if D0 == -(0x40C)(A5). */
static int sub_089FC0(const f3mem_t *m, f3regs_t *r)
{
    if (r->d[0] == rd32(m, r->a[5] - 0x040Cu)) {
        r->a[7] += 4u;
        return 0;
    }
    return Pb_089FC8(m, r);
}

/* Helper 08A10A (not counted here): poll D-pad scroll and selection buttons. */
static int sub_08A10A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t pad = rd8(m, a5 - 0x06A8u);
    uint8_t btn;
    uint32_t d0, d1;

    if ((pad & 0x04u) != 0u) wr16(m, a5 - 0x0404u, (uint16_t)(rd16(m, a5 - 0x0404u) - 1u));
    if ((pad & 0x08u) != 0u) wr16(m, a5 - 0x0404u, (uint16_t)(rd16(m, a5 - 0x0404u) + 1u));
    if ((pad & 0x01u) != 0u) wr16(m, a5 - 0x0402u, (uint16_t)(rd16(m, a5 - 0x0402u) - 1u));
    if ((pad & 0x02u) != 0u) wr16(m, a5 - 0x0402u, (uint16_t)(rd16(m, a5 - 0x0402u) + 1u));

    btn = rd8(m, a5 - 0x06ACu);
    if ((btn & 0x10u) == 0u) {
        btn = rd8(m, a5 - 0x06ABu);
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | btn;

    if ((btn & 0x01u) != 0u) wr32(m, a5 - 0x0410u, rd32(m, a5 - 0x0410u) - 1u);
    if ((btn & 0x02u) != 0u) wr32(m, a5 - 0x0410u, rd32(m, a5 - 0x0410u) + 1u);
    if ((btn & 0x04u) != 0u) wr32(m, a5 - 0x0410u, rd32(m, a5 - 0x0410u) - 0x32u);
    if ((btn & 0x08u) != 0u) wr32(m, a5 - 0x0410u, rd32(m, a5 - 0x0410u) + 0x32u);

    d0 = rd32(m, a5 - 0x0408u);
    d1 = rd32(m, a5 - 0x0410u);
    if ((int32_t)d1 < 1) d1 = d0;
    if ((int32_t)d1 > (int32_t)d0) d1 = 1u;
    r->d[0] = d0;
    r->d[1] = d1;
    wr32(m, a5 - 0x0410u, d1);
    r->a[7] += 4u;
    return 0;
}

/* Helper 089D82 (not counted here): draw current entry sprite via Pb_002A70. */
static int sub_089D82(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = rd32(m, a5 - 0x041Cu);
    uint16_t d0w = rd16(m, a5 - 0x0404u);
    uint16_t d1w = rd16(m, a5 - 0x0402u);
    uint32_t d2 = (rd32(m, a5 - 0x0410u) - 1u) << 2;

    uint32_t ptr = rd32(m, a0 + d2);
    uint16_t d7 = rd16(m, ptr);

    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = d2;
    push_word(m, r, 0x0000u);
    push_word(m, r, 0x0100u);
    push_word(m, r, d1w);
    push_word(m, r, d0w);
    push_word(m, r, 0x0000u);
    push_long(m, r, ptr);
    push_long(m, r, 0x00089DBAu);
    if (Pb_002A70(m, r) < 0) return -1;
    r->a[7] += 14u;
    r->sr &= ~0x001Fu;
    if (d7 != 0u && (d7 >> 8) == 0u) {
        r->sr |= 0x0008u;
    }
    r->a[7] += 4u;
    return 0;
}

/* Helper 089D62 (not counted here): poll inputs and update info/palette/sprite. */
static int sub_089D62(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr32(m, a5 - 0x040Cu, rd32(m, a5 - 0x0410u));
    push_long(m, r, 0x00089D6Cu);
    if (sub_08A10A(m, r) < 0) return -1;
    r->d[0] = rd32(m, a5 - 0x0410u);
    push_long(m, r, 0x00089D74u);
    if (sub_089FC0(m, r) < 0) return -1;
    r->d[0] = rd32(m, a5 - 0x0410u);
    push_long(m, r, 0x00089D7Cu);
    if (sub_089F2E(m, r) < 0) return -1;
    push_long(m, r, 0x00089D80u);
    if (sub_089D82(m, r) < 0) return -1;
    r->a[7] += 4u;
    return 0;
}

/* Helper 08A1AC (not counted here): open test sub-menu if bit 6 of -(0x6AB)(A5) is set. */
static int sub_08A1AC(const f3mem_t *m, f3regs_t *r)
{
    if ((rd8(m, r->a[5] - 0x06ABu) & 0x40u) != 0u) {
        return -1;
    }
    r->a[7] += 4u;
    return 0;
}

int Pb_089CD2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00089D38u:
        goto L_089D38;
    default:
        break;
    }

    r->a[0] = 0x0008A2EEu;                          /* 0x089CD2 lea.l $8a2ee(pc), a0 */
    push_long(m, r, r->a[0]);                       /* 0x089CD6 move.l a0, -(a7) */
    push_word(m, r, 0x0003u);                       /* 0x089CD8 move.w #$3, -(a7) */
    push_word(m, r, 0x000Bu);                       /* 0x089CDC move.w #$b, -(a7) */
    push_word(m, r, 0x0012u);                       /* 0x089CE0 move.w #$12, -(a7) */
    push_long(m, r, 0x00089CEAu);                   /* 0x089CE4 jsr $5f96.l */
    if (Pb_005F96(m, r) < 0) return -1;
    r->a[7] += 10u;                                 /* 0x089CEA lea.l $a(a7), a7 */

    wr16(m, a5 - 0x0404u, 0x00A0u);                 /* 0x089CEE move.w #$a0, -$404(a5) */
    wr16(m, a5 - 0x0402u, 0x0000u);                 /* 0x089CF4 move.w #$0, -$402(a5) */
    wr32(m, a5 - 0x041Cu, 0x001D2830u);             /* 0x089CFA move.l #$1d2830, -$41c(a5) */
    wr32(m, a5 - 0x0418u, 0x001DAC30u);             /* 0x089D02 move.l #$1dac30, -$418(a5) */
    wr32(m, a5 - 0x0414u, 0x001E27D6u);             /* 0x089D0A move.l #$1e27d6, -$414(a5) */
    wr16(m, a5 - 0x0400u, 0x0100u);                 /* 0x089D12 move.w #$100, -$400(a5) */
    wr32(m, a5 - 0x0408u, 0x00000B1Fu);             /* 0x089D18 move.l #$b1f, -$408(a5) */
    r->d[0] = 1u;                                   /* 0x089D20 moveq #$1, d0 */
    wr32(m, a5 - 0x0410u, r->d[0]);                 /* 0x089D22 move.l d0, -$410(a5) */
    wr32(m, a5 - 0x040Cu, r->d[0]);                 /* 0x089D26 move.l d0, -$40c(a5) */

    push_long(m, r, 0x00089D2Eu);                   /* 0x089D2A bsr.w $89fc8 */
    if (Pb_089FC8(m, r) < 0) return -1;
    r->d[0] = rd32(m, a5 - 0x0410u);                /* 0x089D2E move.l -$410(a5), d0 */
    push_long(m, r, 0x00089D36u);                   /* 0x089D32 bsr.w $89f36 */
    if (sub_089F36(m, r) < 0) return -1;

L_089D36:
    trap_frame_089CD2(m, r, 0x0094u, 0x00089D38u, 0x00001108u); /* 0x089D36 trap #$5 */
    return 0;

L_089D38:
    push_long(m, r, 0x00089D3Cu);                   /* 0x089D38 bsr.w $89d62 */
    if (sub_089D62(m, r) < 0) return -1;
    push_long(m, r, 0x00089D40u);                   /* 0x089D3C bsr.w $8a1ac */
    if (sub_08A1AC(m, r) < 0) return -1;

    if ((rd8(m, a5 - 0x06ABu) & 0x20u) == 0u) {     /* 0x089D40..0x089D46 btst.b #$5, -$6ab(a5) ; beq.b $89d36 */
        r->sr |= 0x0004u;
        goto L_089D36;
    }
    r->sr &= ~0x0004u;

    r->a[0] = 0x0008A2EEu;                          /* 0x089D48 lea.l $8a2ee(pc), a0 */
    push_long(m, r, r->a[0]);                       /* 0x089D4C move.l a0, -(a7) */
    push_word(m, r, 0x000Bu);                       /* 0x089D4E move.w #$b, -(a7) */
    push_word(m, r, 0x0012u);                       /* 0x089D52 move.w #$12, -(a7) */
    push_long(m, r, 0x00089D5Cu);                   /* 0x089D56 jsr $604a.l */
    if (Pb_00604A(m, r) < 0) return -1;
    r->a[7] += 8u;                                  /* 0x089D5C lea.l $8(a7), a7 */

    r->pc = rd32(m, r->a[7]);                       /* 0x089D60 rts */
    r->a[7] += 4u;
    return 0;
}
