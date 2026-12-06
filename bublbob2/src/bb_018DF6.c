/* ROM 0x018DF6: clear player A6's timer byte A5+0x26A[+0x7A] and dispatch
 * to the state handler selected by +0x58 via jump table 0x018E0E, storing
 * the handler in (A4).
 * Fixed: 0x0C932A's movem.l d0-d5/a0-a3 prologue/epilogue frame is written. */
#include "bb_auto.h"

/* ROM 0x0B2B20: decrement A5+0x6D3C (clamped to A5+0x6D40) when A5-0x326B == 2 */
static void h_0B2B20(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 - 0x326Bu) == 2u) {          /* 0x0B2B20-0x0B2B26 */
        int16_t v = (int16_t)(rd16(m, a5 + 0x6D3Cu) - 1u); /* 0x0B2B28 */
        int16_t minv = (int16_t)rd16(m, a5 + 0x6D40u);

        wr16(m, a5 + 0x6D3Cu, (uint16_t)v);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)v; /* 0x0B2B2C */
        if (v < minv)                          /* 0x0B2B30-0x0B2B34 bge */
            wr16(m, a5 + 0x6D3Cu, (uint16_t)minv); /* 0x0B2B36 */
    }
    r->a[7] += 4u;                             /* 0x0B2B3C rts */
}

/* ROM 0x017868: snapshot A5+0x1BA/0x1BE into A5+0x1B8/0x1BC */
static void h_017868(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr16(m, a5 + 0x1B8u, rd16(m, a5 + 0x1BAu)); /* 0x017868 */
    wr16(m, a5 + 0x1BCu, rd16(m, a5 + 0x1BEu)); /* 0x01786E */
    r->a[7] += 4u;                             /* 0x017874 rts */
}

/* ROM 0x0C932A: mark player A6 in A5+0x6ED0[0..3], clear slots whose
 * A5-0x3280[i] != 2, and set A5+0x6ED5 if bit 0 of A5+0x6EC5 is set. */
static void h_0C932A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint32_t sp = r->a[7] - 40u;               /* 0x0C932A movem.l d0-d5/a0-a3,-(a7) */
    uint32_t sv[10] = { r->d[0], r->d[1], r->d[2], r->d[3], r->d[4], r->d[5],
                        r->a[0], r->a[1], r->a[2], r->a[3] };
    uint16_t i;
    int k;

    for (k = 0; k < 10; k++)
        wr32(m, sp + 4u * (uint32_t)k, sv[k]);

    for (i = 0u; i < 4u; i++) {                /* 0x0C932E-0x0C934A */
        if (rd32(m, 0x000C9B78u + (uint32_t)i * 4u) == a6) {
            wr8(m, a5 + 0x6ED0u + i, 1u);      /* 0x0C933E */
            break;
        }
    }
    for (i = 0u; i < 4u; i++) {                /* 0x0C934E-0x0C9368 */
        if (rd8(m, a5 - 0x3280u + i) != 2u)
            wr8(m, a5 + 0x6ED0u + i, 0u);      /* 0x0C9362 */
    }
    if (rd8(m, a5 + 0x6EC5u) & 1u)             /* 0x0C936C-0x0C9372 */
        wr8(m, a5 + 0x6ED5u, 1u);              /* 0x0C9374 */
    for (k = 0; k < 10; k++)                   /* 0x0C937A movem.l (a7)+,d0-d5/a0-a3 */
        wr32(m, sp + 4u * (uint32_t)k, sv[k]);
    r->d[0] = sv[0]; r->d[1] = sv[1]; r->d[2] = sv[2]; r->d[3] = sv[3];
    r->d[4] = sv[4]; r->d[5] = sv[5];
    r->a[0] = sv[6]; r->a[1] = sv[7]; r->a[2] = sv[8]; r->a[3] = sv[9];
    r->a[7] = sp + 40u + 4u;                   /* 0x0C937C ; 0x0C937E rts */
}

/* 0x018FBE (no capture reaches it yet, not counted): fall-through from 0x018FB8 */
static int h_018FBE_tail(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint16_t d0 = rd16(m, a6 + 0x7Au);
    uint8_t idx = rd8(m, a5 + 0x266u + (uint32_t)(int32_t)(int16_t)d0);
    uint32_t dy = rd32(m, 0x0001BD44u + (uint32_t)idx * 4u);

    r->d[0] = dy;
    wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + dy);
    if (rd8(m, a6 + 2u) & 0x80u)
        return -1;
    r->a[7] += 4u;
    return 0;
}

int Bb_018DF6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], a6 = r->a[6];
    uint16_t d0 = rd16(m, a6 + 0x7Au);        /* 0x018DF6 move.w $7a(a6),d0 */
    uint32_t a0;

    wr8(m, a5 + 0x26Au + (uint32_t)(int32_t)(int16_t)d0, 0u); /* 0x018DFA */
    d0 = rd16(m, a6 + 0x58u);                  /* 0x018E02 move.w $58(a6),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    a0 = rd32(m, 0x00018E0Eu + (uint32_t)(int32_t)(int16_t)d0 * 4u); /* 0x018E06 */
    r->a[0] = a0;
    wr32(m, a4, a0);                           /* 0x018E0A move.l a0,(a4) */

    switch (a0) {                              /* 0x018E0C jmp (a0) */
    case 0x00018E32u: {                        /* 0x018E32: state 0 */
        uint16_t idx;
        int32_t dx, dy;
        uint32_t d1, d2;

        wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x40u)); /* 0x018E32 */
        wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x80u)); /* 0x018E38 */
        push_long(m, r, a6);                   /* 0x018E3E pea (a6) */
        push_word(m, r, 7u);                   /* 0x018E40 move.w #7,-(a7) */
        push_long(m, r, 0x00018E4Au);          /* 0x018E44 jsr 0x01B308 */
        Bb_01B308(m, r);
        r->a[7] += 6u;                         /* 0x018E4A adda.w #6,a7 */

        idx = rd16(m, a6 + 0x7Au);             /* 0x018E4E */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | idx;
        d1 = rd32(m, 0x0001A9C0u + (uint32_t)(int32_t)(int16_t)idx * 8u) - rd32(m, a6 + 6u); /* 0x018E52-0x018E58 */
        dx = (int16_t)(uint16_t)(d1 >> 16);    /* 0x018E5C swap d1 */
        d1 = (uint32_t)(dx * dx);              /* 0x018E5E muls.w d1,d1 */
        d2 = rd32(m, 0x0001A9C4u + (uint32_t)(int32_t)(int16_t)idx * 8u) - rd32(m, a6 + 0x0Au); /* 0x018E60-0x018E66 */
        dy = (int16_t)(uint16_t)(d2 >> 16);    /* 0x018E6A swap d2 */
        d2 = (uint32_t)(dy * dy);              /* 0x018E6C muls.w d2,d2 */
        d1 += d2;                              /* 0x018E6E add.l d2,d1 */
        r->d[1] = d1;
        r->d[2] = d2;
        wr32(m, a6 + 0x60u, d1);               /* 0x018E70 move.l d1,$60(a6) */
        if ((d1 - 0x3100u) & 0x80000000u)      /* 0x018E74-0x018E7A */
            wr16(m, a6 + 0x64u, 0u);
        else if ((d1 - 0x6400u) & 0x80000000u) /* 0x018E84-0x018E8A */
            wr16(m, a6 + 0x64u, 1u);
        else if ((d1 - 0xC400u) & 0x80000000u) /* 0x018E94-0x018E9A */
            wr16(m, a6 + 0x64u, 2u);
        else
            wr16(m, a6 + 0x64u, 3u);           /* 0x018EA4 */
        wr32(m, a4, 0x00018EB0u);              /* 0x018EAA move.l #$18eb0,(a4) */
        return Bb_018EB0(m, r);                /* falls through to 0x018EB0 */
    }
    case 0x00018F66u:                          /* 0x018F66: state 1 */
        push_long(m, r, 0x00018F6Cu);          /* 0x018F66 jsr 0x0B2B20 */
        h_0B2B20(m, r);
        wr8(m, a5 + 0x6A66u, 0xFFu);           /* 0x018F6C st.b $6a66(a5) */
        wr16(m, a5 + 0x1B4u, rd16(m, a5 + 0x1B6u)); /* 0x018F70 */
        push_long(m, r, 0x00018F7Au);          /* 0x018F76 bsr.w 0x017868 */
        h_017868(m, r);
        push_long(m, r, 0x00018F80u);          /* 0x018F7A jsr 0x0C932A */
        h_0C932A(m, r);
        wr32(m, a4, 0x00018F86u);              /* 0x018F80 */
        wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x80u)); /* 0x018F86 */
        push_long(m, r, a6);                   /* 0x018F8C pea (a6) */
        push_word(m, r, 6u);                   /* 0x018F8E move.w #6,-(a7) */
        push_long(m, r, 0x00018F98u);          /* 0x018F92 jsr 0x01B308 */
        Bb_01B308(m, r);
        r->a[7] += 6u;                         /* 0x018F98 adda.w #6,a7 */
        if (rd8(m, a6 + 2u) & 2u) {            /* 0x018F9C-0x018FA2 */
            wr32(m, a4, 0x00018FACu);          /* 0x018FA4 */
            r->a[7] += 4u;                     /* 0x018FAA rts */
            return 0;
        }
        wr32(m, a4, 0x00018FBEu);              /* 0x018FB8 */
        return h_018FBE_tail(m, r);
    case 0x00018F08u:                          /* 0x018F08: state 5 */
        push_long(m, r, a6);                   /* 0x018F08 pea (a6) */
        push_word(m, r, 8u);                   /* 0x018F0A move.w #8,-(a7) */
        push_long(m, r, 0x00018F14u);          /* 0x018F0E jsr 0x01B308 */
        Bb_01B308(m, r);
        r->a[7] += 6u;                         /* 0x018F14 adda.w #6,a7 */
        wr32(m, a4, 0x00018F20u);              /* 0x018F18 move.l #$18f20,(a4) */
        r->a[7] += 4u;                         /* 0x018F1E rts */
        return 0;
    default:
        return -1;
    }
}
