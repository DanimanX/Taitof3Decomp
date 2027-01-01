/* ROM 0x0B6E12: update high-score name entry input, character cycling, confirmation, and filter. */
#include "pb_auto.h"

static uint32_t name_slot_addr(const f3mem_t *m, uint32_t base)
{
    uint16_t row = (uint16_t)(((uint16_t)rd8(m, 0x0041F870u) - 1u) << 4);
    uint16_t col = (uint16_t)((uint16_t)rd8(m, 0x0041F86Fu) + 5u);

    base += (uint32_t)(int32_t)(int16_t)row;
    base += (uint32_t)(int32_t)(int16_t)col;
    return base;
}

static void step_char_idx(const f3mem_t *m, int dir)
{
    uint8_t v = rd8(m, 0x0041F86Eu);

    if (dir > 0) {
        v = (uint8_t)(v + 1u);                          /* 0x0B6E82, 0x0B6EDC addi.b #1 */
        if (v >= 0x26u) {                               /* 0x0B6E8A, 0x0B6E92, 0x0B6EE4, 0x0B6EEC */
            wr8(m, 0x0041F86Eu, 0u);                    /* 0x0B6E94, 0x0B6EEE clr.b */
            return;                                     /* 0x0B6E9A, 0x0B6EF4 bra.b */
        }
        wr8(m, 0x0041F86Eu, v);
    } else {
        uint8_t prev = v;
        v = (uint8_t)(v - 1u);                          /* 0x0B6E9C, 0x0B6F1A subi.b #1 */
        if (prev == 0u) {                               /* 0x0B6EA4, 0x0B6F22 bcc.b */
            wr8(m, 0x0041F86Eu, 0x25u);                 /* 0x0B6EA6, 0x0B6F24 move.b #$25 */
            return;                                     /* 0x0B6EAE, 0x0B6F2C bra.b */
        }
        wr8(m, 0x0041F86Eu, v);
    }
}

static void held_repeat(const f3mem_t *m, int dir)
{
    uint8_t t = (uint8_t)(rd8(m, 0x0041F87Du) + 1u);    /* 0x0B6EB8, 0x0B6EF6 addi.b #1 */

    if (t < 0x1Eu) {                                    /* 0x0B6EC0, 0x0B6EC8, 0x0B6EFE, 0x0B6F06 */
        wr8(m, 0x0041F87Du, t);
        return;
    }
    wr8(m, 0x0041F87Du, 0x1Eu);                         /* 0x0B6ECA, 0x0B6F08 move.b #$1e */
    if ((rd8(m, 0x0041F84Cu) & 1u) == 0u)               /* 0x0B6ED2, 0x0B6EDA, 0x0B6F10, 0x0B6F18 */
        step_char_idx(m, dir);
}

/* ROM 0x0B6F58: sync the character index at 0x41F86E to the current letter in (A1). */
static int sub_0B6F58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint8_t ch;
    uint16_t d1;

    push_long(m, r, a1);                                /* 0x0B6F58 movem.l a1,-(a7) */
    a1 = name_slot_addr(m, a1);                         /* 0x0B6F5C..0x0B6F78 */

    ch = rd8(m, a1);                                    /* 0x0B6F7A */
    d1 = 0u;                                            /* 0x0B6F7C */
    for (;;) {
        /* DATA 0x0B6F2E-0x0B6F57: 42-byte name-entry character table read by 0x0B6F7E and 0x0B6FC6. */
        if (rd8(m, 0x000B6F2Eu + (uint32_t)(int32_t)(int16_t)d1) == ch) /* 0x0B6F7E..0x0B6F82 */
            break;
        d1++;                                           /* 0x0B6F84 */
        if (d1 < 0x0027u)                               /* 0x0B6F88..0x0B6F8C */
            continue;
        d1 = 0u;                                        /* 0x0B6F8E clr.w d1 */
        break;
    }

    wr8(m, 0x0041F86Eu, (uint8_t)d1);                   /* 0x0B6F90 */
    r->d[0] = (uint32_t)ch;
    r->d[1] = set_word(r->d[1], d1);
    r->a[1] = rd32(m, r->a[7]);                         /* 0x0B6F96 movem.l (a7)+,a1 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                      /* 0x0B6F9A rts */
    return 0;
}

/* ROM 0x0B6F9C: write the selected character from the character table into the name slot. */
static int sub_0B6F9C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t d0;
    uint16_t w;

    push_long(m, r, a1);                                /* 0x0B6F9C movem.l a1,-(a7) */
    a1 = name_slot_addr(m, a1);                         /* 0x0B6FA0..0x0B6FBC */

    w = (uint16_t)rd8(m, 0x0041F86Eu);                  /* 0x0B6FBE..0x0B6FC0 */
    d0 = (uint32_t)rd8(m, 0x000B6F2Eu + (uint32_t)(int32_t)(int16_t)w); /* 0x0B6FC6 */
    wr8(m, a1, (uint8_t)d0);                            /* 0x0B6FCC */

    r->d[0] = d0;
    r->a[1] = rd32(m, r->a[7]);                         /* 0x0B6FCE movem.l (a7)+,a1 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                      /* 0x0B6FD2 rts */
    return 0;
}

/* ROM 0x0B7012: replace forbidden 3-letter names (table at 0x0B7088) with "PB3". */
static int sub_0B7012(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0, a1;
    uint16_t cnt;
    uint8_t d1 = (uint8_t)r->d[1];

    r->a[7] = sp - 12u;                                 /* 0x0B7012 movem.l d0/a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    wr32(m, r->a[7] + 8u, r->a[1]);

    a1 = 0x0041EFF0u;                                   /* 0x0B7016 */
    if (rd16(m, 0x0041F76Cu) != 1u) {                   /* 0x0B701C..0x0B7024 */
        a1 = 0x0041F040u;                               /* 0x0B7026 */
    }

    cnt = (uint16_t)((((uint16_t)rd8(m, 0x0041F870u) - 1u) << 4) + 5u); /* 0x0B702C..0x0B703A */
    a1 += (uint32_t)(int32_t)(int16_t)cnt;              /* 0x0B703E */

    a0 = 0x000B7088u;                                   /* 0x0B7040 */
    cnt = (uint16_t)(rd16(m, a0) - 1u);                 /* 0x0B7046..0x0B7048 */
    a0 += 2u;

    do {
        d1 = rd8(m, a0);                                /* 0x0B704C */
        if (d1 == rd8(m, a1)) {                         /* 0x0B704E..0x0B7050 */
            d1 = rd8(m, a0 + 1u);                       /* 0x0B7052 */
            if (d1 == rd8(m, a1 + 1u)) {                /* 0x0B7056..0x0B705A */
                d1 = rd8(m, a0 + 2u);                   /* 0x0B705C */
                if (d1 == rd8(m, a1 + 2u)) {            /* 0x0B7060..0x0B7064 */
                    wr8(m, a1, 0x50u);                  /* 0x0B7066 */
                    wr8(m, a1 + 1u, 0x42u);             /* 0x0B706A */
                    wr8(m, a1 + 2u, 0x33u);             /* 0x0B7070 */
                    break;                              /* 0x0B7076 */
                }
            }
        }
        a0 += 4u;                                       /* 0x0B7078 */
        cnt--;                                          /* 0x0B707E dbra */
    } while (cnt != 0xFFFFu);

    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1;
    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x0B7082 movem.l (a7)+,d0/a0-a1 */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;                                  /* 0x0B7086 rts */
    return 0;
}

int Pb_0B6E12(const f3mem_t *m, f3regs_t *r)
{
    uint8_t edge, held;

    if (rd8(m, 0x0041F85Eu) == 1u) {                    /* 0x0B6E12..0x0B6E1A */
        wr8(m, 0x0041F832u, rd8(m, 0x00407955u));       /* 0x0B6E1C */
        wr8(m, 0x0041F831u, rd8(m, 0x00407954u));       /* 0x0B6E26 */
        goto L_0B6E46;                                  /* 0x0B6E30 bra.b $b6e46 */
    } else {
        wr8(m, 0x0041F832u, rd8(m, 0x00407959u));       /* 0x0B6E32 */
        wr8(m, 0x0041F831u, rd8(m, 0x00407958u));       /* 0x0B6E3C */
    }

L_0B6E46:
    edge = rd8(m, 0x0041F832u);
    if ((edge & 0x10u) != 0u) {                         /* 0x0B6E46..0x0B6E4E */
        uint8_t pos;

        push_long(m, r, 0x000B6FEEu);                   /* 0x0B6FEC bsr.b $b6f9c */
        sub_0B6F9C(m, r);

        pos = (uint8_t)(rd8(m, 0x0041F86Fu) + 1u);      /* 0x0B6FEE */
        wr8(m, 0x0041F86Fu, pos);
        if (pos >= 3u) {                                /* 0x0B6FF6..0x0B6FFE */
            push_long(m, r, 0x000B7004u);               /* 0x0B7000 bsr.w $b7012 */
            sub_0B7012(m, r);
            r->d[0] = set_word(r->d[0], 1u);            /* 0x0B7004 */
            r->a[7] += 4u;                              /* 0x0B7008 rts */
            return 0;
        }
        push_long(m, r, 0x000B700Eu);                   /* 0x0B700A bsr.w $b6f58 */
        sub_0B6F58(m, r);
        r->d[0] = set_word(r->d[0], 0u);                /* 0x0B700E */
        r->a[7] += 4u;                                  /* 0x0B7010 rts */
        return 0;
    }

    if ((edge & 0x08u) != 0u) {                         /* 0x0B6E52..0x0B6E5A */
        step_char_idx(m, 1);
    } else if ((edge & 0x04u) != 0u) {                  /* 0x0B6E5C..0x0B6E64 */
        step_char_idx(m, -1);
    }

    held = rd8(m, 0x0041F831u);
    if ((held & 0x08u) != 0u) {                         /* 0x0B6E66..0x0B6E6E */
        held_repeat(m, 1);
    } else if ((held & 0x04u) != 0u) {                  /* 0x0B6E70..0x0B6E78 */
        held_repeat(m, -1);
    } else {
        wr8(m, 0x0041F87Du, 0u);                        /* 0x0B6E7A */
        goto L_0B6EB0;                                  /* 0x0B6E80 bra.b $b6eb0 */
    }

L_0B6EB0:
    push_long(m, r, 0x000B6EB4u);                       /* 0x0B6EB0 bsr.w $b6f9c */
    sub_0B6F9C(m, r);

    r->d[0] = set_word(r->d[0], 0u);                    /* 0x0B6EB4, 0x0B700E */
    r->a[7] += 4u;                                      /* 0x0B7010 rts */
    return 0;
}
