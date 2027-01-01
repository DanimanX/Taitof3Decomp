/* ROM 0x08D306: format and draw per-player start/continue prompt rows from D7 to A5-0x68A. */
#include "pb_auto.h"

/* partial 0x08D3C0 (not counted): append "ADD/INSERT n COIN(S) TO " or "PUSH START BUTTON TO " to buffer A0, updating length in D3.w. */
static int sub_08D3C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d4 = (uint16_t)r->d[5];
    uint16_t d6 = (uint16_t)r->d[6];

    if (rd8(m, a5 - 0x0690u) != 0u) {
        goto push_start;
    }

    r->d[4] = set_word(r->d[4], d4);
    if (d4 == 0u) {
        goto push_start;
    }
    if ((int16_t)d4 < 0) {
        d4 = d6;
        r->d[4] = set_word(r->d[4], d4);
    }

    r->a[2] = 0x00080890u;
    if (d4 == d6) {
        r->a[2] = 0x000808B4u;
    }
    d4 = (uint16_t)(d4 - 1u);
    r->d[4] = set_word(r->d[4], d4);

    push_word(m, r, 0u);
    push_long(m, r, r->a[0]);
    push_long(m, r, rd32(m, r->a[2] + (uint32_t)((int32_t)(int16_t)d4 * 4)));
    push_long(m, r, 0x0008D3F6u);
    if (Pb_005A16(m, r) != 0) {
        return -1;
    }
    r->a[7] += 10u;
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[0]));

    wr8(m, r->a[0], 0x20u);
    r->a[0] += 1u;
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 1u));
    goto append_to;

push_start:
    wr8(m, a5 - 0x0470u, 0xFFu);

    {
        static const struct { uint32_t str, ret; } parts[3] = {
            { 0x0008D494u, 0x0008D41Au },
            { 0x0008D49Au, 0x0008D430u },
            { 0x0008D4A1u, 0x0008D446u },
        };
        int i;
        for (i = 0; i < 3; i++) {
            push_word(m, r, 0u);
            push_long(m, r, r->a[0]);
            push_long(m, r, parts[i].str);
            push_long(m, r, parts[i].ret);
            if (Pb_005A16(m, r) != 0) {
                return -1;
            }
            r->a[7] += 10u;
            r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[0]));
        }
    }

append_to:
    push_word(m, r, 0u);
    push_long(m, r, r->a[0]);
    push_long(m, r, 0x0008D4A9u);
    push_long(m, r, 0x0008D45Cu);
    if (Pb_005A16(m, r) != 0) {
        return -1;
    }
    r->a[7] += 10u;
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[0]));
    r->a[7] += 4u;
    return 0;
}

/* partial 0x08D36C (not counted): format start prompt ("... START ") into buffer at A0, updating length in D3.w. */
static int sub_08D36C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    push_long(m, r, 0x0008D372u);
    if (Pb_0027E2(m, r) != 0) {
        return -1;
    }

    r->d[5] = set_word(r->d[5], (uint16_t)(int16_t)(int8_t)(uint8_t)r->d[0]);
    r->d[6] = set_word(r->d[6], rd16(m, a5 - 0x240Cu));

    push_long(m, r, 0x0008D37Eu);
    if (sub_08D3C0(m, r) != 0) {
        return -1;
    }

    push_word(m, r, 0u);
    push_long(m, r, r->a[0]);
    push_long(m, r, 0x0008D49Au);
    push_long(m, r, 0x0008D38Eu);
    if (Pb_005A16(m, r) != 0) {
        return -1;
    }
    r->a[7] += 10u;
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[0]));
    r->a[7] += 4u;
    return 0;
}

int Pb_08D306(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d7, d3;

    for (;;) {
        r->d[3] = 0u;                               /* 0x08D306 moveq #$0, d3 */
        r->a[0] = 0x000808D8u;                      /* 0x08D308 lea.l $808d8.l, a0 */
        push_word(m, r, 0u);                        /* 0x08D30E clr.w -(a7) */
        push_long(m, r, 0x0040AF9Eu);               /* 0x08D310 move.l #$40af9e, -(a7) */
        d7 = (uint16_t)r->d[7];
        push_long(m, r, rd32(m, r->a[0] + (uint32_t)((int32_t)(int16_t)d7 * 4))); /* 0x08D316 move.l (a0, d7.w * 4), -(a7) */
        push_long(m, r, 0x0008D320u);               /* 0x08D31A jsr $5a16.l */
        if (Pb_005A16(m, r) != 0) {
            return -1;
        }
        r->a[7] += 10u;                             /* 0x08D320 lea.l $a(a7), a7 */
        d3 = (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[0]); /* 0x08D324 add.w d0, d3 */
        r->d[3] = set_word(r->d[3], d3);

        if ((rd8(m, 0x0041F85Eu) & (1u << (r->d[7] & 7u))) != 0u) { /* 0x08D326..0x08D32C btst.b d7, $41f85e.l ; beq.b $8d334 */
            push_long(m, r, 0x0008D332u);           /* 0x08D32E bsr.w $8d396 */
            if (Pb_08D396(m, r) != 0) {
                return -1;
            }
            /* 0x08D332 bra.b $8d338 */
        } else {
            push_long(m, r, 0x0008D338u);           /* 0x08D334 bsr.w $8d36c */
            if (sub_08D36C(m, r) != 0) {
                return -1;
            }
        }

        d3 = (uint16_t)(-(int16_t)(uint16_t)r->d[3]); /* 0x08D338 neg.w d3 */
        d3 = (uint16_t)(d3 + 0x0028u);              /* 0x08D33A addi.w #$28, d3 */
        d3 = (uint16_t)(d3 << 3);                   /* 0x08D33E lsl.w #$3, d3 */
        d3 = (uint16_t)(d3 >> 1);                   /* 0x08D340 lsr.w #$1, d3 */
        r->d[3] = set_word(r->d[3], d3);

        r->a[7] -= 16u;                             /* 0x08D342 movem.l d0-d2/a0, -(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);
        wr32(m, r->a[7] + 8u, r->d[2]);
        wr32(m, r->a[7] + 12u, r->a[0]);

        r->a[0] = a5 + 0x2F9Eu;                     /* 0x08D346 lea.l $2f9e(a5), a0 */
        r->d[0] = set_word(r->d[0], d3);            /* 0x08D34A move.w d3, d0 */
        r->d[1] = set_word(r->d[1], (uint16_t)r->d[2]); /* 0x08D34C move.w d2, d1 */
        r->d[2] = set_word(r->d[2], 0x0126u);       /* 0x08D34E move.w #$126, d2 */
        push_long(m, r, 0x0008D358u);               /* 0x08D352 jsr $8a8a8.l */
        if (Pb_08A8A8(m, r) != 0) {
            return -1;
        }

        r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x08D358 movem.l (a7)+, d0-d2/a0 */
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->d[2] = rd32(m, r->a[7] + 8u);
        r->a[0] = rd32(m, r->a[7] + 12u);
        r->a[7] += 16u;

        r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x0010u)); /* 0x08D35C addi.w #$10, d2 */
        r->a[1] += 1u;                              /* 0x08D360 addq.w #$1, a1 */
        d7 = (uint16_t)((uint16_t)r->d[7] + 1u);    /* 0x08D362 addq.w #$1, d7 */
        r->d[7] = set_word(r->d[7], d7);
        if ((int16_t)d7 >= (int16_t)rd16(m, a5 - 0x068Au)) { /* 0x08D364..0x08D368 cmp.w -$68a(a5), d7 ; blt.b $8d306 */
            break;
        }
    }

    r->a[7] += 4u;                                  /* 0x08D36A rts */
    return 0;
}
