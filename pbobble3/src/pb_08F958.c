/* ROM 0x08F958: step the game-over / countdown script pointer at A5+0x2FD6 using timer A5+0x2FDA and opcode jump table 0x08F988. */
#include "pb_auto.h"

int Pb_08F958(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0;
    uint16_t cnt;
    uint16_t idx;
    uint32_t target;

    wr8(m, a5 + 0x2FE2u, 0u);                           /* 0x08F958 clr.b $2fe2(a5) */
    d0 = rd32(m, a5 + 0x2FD6u);                         /* 0x08F95C move.l $2fd6(a5), d0 */
    r->d[0] = d0;
    wr8(m, a5 + 0x2FE3u, (d0 != 0u) ? 0xFFu : 0u);      /* 0x08F960 sne.b $2fe3(a5) */
    if (d0 == 0u) {                                     /* 0x08F964 beq.b $8f982 */
        /* 0x08F982 (no capture reaches it yet, not counted) */
        wr8(m, a5 + 0x2FE1u, 0u);
        r->a[7] += 4u;
        return 0;
    }

    cnt = (uint16_t)(rd16(m, a5 + 0x2FDAu) - 1u);       /* 0x08F966 subq.w #$1, $2fda(a5) */
    wr16(m, a5 + 0x2FDAu, cnt);
    if ((int16_t)cnt >= 0) {                            /* 0x08F96A bpl.b $8f980 */
        r->a[7] += 4u;                                  /* 0x08F980 rts */
        return 0;
    }

    r->a[0] = d0;                                       /* 0x08F96C movea.l d0, a0 */
    wr8(m, a5 + 0x2FE1u, 0u);                           /* 0x08F96E clr.b $2fe1(a5) */
    idx = rd16(m, r->a[0]);                             /* 0x08F972 move.w (a0)+, d0 */
    r->a[0] += 2u;
    r->d[0] = set_word(r->d[0], idx);

    target = rd32(m, 0x0008F988u + (uint32_t)((int32_t)(int16_t)idx * 4)); /* 0x08F974 jsr ([$8f988, pc, d0.w * 4]) */
    push_long(m, r, 0x0008F97Au);
    switch (target) {
    case 0x0008F99Cu:
        /* 0x08F99C (no capture reaches it yet, not counted) */
        r->a[0] = 0u;
        r->a[7] += 4u;
        break;
    case 0x0008F9A0u:                                   /* 0x08F9A0 move.w (a0)+, $2fda(a5) ; rts */
        wr16(m, a5 + 0x2FDAu, rd16(m, r->a[0]));
        r->a[0] += 2u;
        r->a[7] += 4u;
        break;
    case 0x0008F9A6u: {
        /* 0x08F9A6 (no capture reaches it yet, not counted) */
        uint16_t v = rd16(m, r->a[0]);
        r->a[0] += 2u;
        r->d[0] = set_word(r->d[0], v);
        wr8(m, a5 + 0x2FE1u, (uint8_t)v);
        wr16(m, a5 + 0x2FDAu, rd16(m, r->a[0]));
        r->a[0] += 2u;
        r->a[7] += 4u;
        break;
    }
    case 0x0008F9B2u: {
        /* 0x08F9B2 (no capture reaches it yet, not counted) */
        uint16_t v = rd16(m, r->a[0]);
        r->a[0] += 2u;
        r->d[0] = set_word(r->d[0], v);
        wr8(m, a5 + 0x2FE1u, (uint8_t)v);
        wr8(m, a5 + 0x2FE2u, (uint8_t)v);
        wr16(m, a5 + 0x2FDAu, rd16(m, r->a[0]));
        r->a[0] += 2u;
        r->a[7] += 4u;
        break;
    }
    case 0x0008F9C2u:                                   /* 0x08F9C2 st.b $2fe0(a5) ; clr.w $2fda(a5) ; rts */
        wr8(m, a5 + 0x2FE0u, 0xFFu);
        wr16(m, a5 + 0x2FDAu, 0u);
        r->a[7] += 4u;
        break;
    default:
        return -1;
    }

    wr32(m, a5 + 0x2FD6u, r->a[0]);                     /* 0x08F97C move.l a0, $2fd6(a5) */
    r->a[7] += 4u;                                      /* 0x08F980 rts */
    return 0;
}
