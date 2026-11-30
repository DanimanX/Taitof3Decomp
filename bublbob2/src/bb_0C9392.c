/* ROM 0x0C9392: attract/HUD character set-up by active players. Builds the
 * list of active players (A5-0x3280+i == 2) at A5+0x6EA6 (0xFF-terminated;
 * none active -> 0,1 and count 2). When the count changed (A5+0x6EAA), the
 * 16 0x80-byte objects at A5-0x3EB8 that are alive (bit 7) get the
 * character pointer of the next listed player (table 0x0C9B78), positions
 * from 0x0C94F4/0x0C951E and the height offset 0x0C9548. Otherwise a
 * 300-frame timer (A5+0x6ECA) alternates the shown player (A5+0x6ED4,
 * 0x0C94C4), and in between a player whose lives (A5+0x272+i) dropped below
 * the copy at A5+0x6ECC re-points the objects. d0-d5/a0-a3 saved/restored. */
#include "bb_auto.h"

#define TBL 0x000C9B78u   /* character pointer table, one long per player */

static void push32(const f3mem_t *m, f3regs_t *r, uint32_t v) { r->a[7] -= 4u; wr32(m, r->a[7], v); }

/* movem.l of n registers to -(a7), lowest register at the lowest address */
static void save(const f3mem_t *m, f3regs_t *r, const uint32_t *v, int n)
{
    int i;

    r->a[7] -= 4u * (uint32_t)n;
    for (i = 0; i < n; i++)
        wr32(m, r->a[7] + 4u * (uint32_t)i, v[i]);
}

/* 0x0C9548 (not reached by the capture yet, not counted): lift the object at A0 by the per-stage offset
 * (table 0x0C956A [A5+0x6D3C]): A0+0x7A -= d, A0+0x78 -= d/4.
 * d0-d2/a0-a2 saved/restored. */
static void h_0C9548(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sv[6] = { r->d[0], r->d[1], r->d[2], r->a[0], r->a[1], r->a[2] };
    uint32_t a0 = r->a[0];
    uint16_t d0, d1;

    save(m, r, sv, 6);                          /* 0x0C9548 movem.l d0-d2/a0-a2,-(a7) */
    d0 = rd16(m, r->a[5] + 0x6D3Cu);            /* 0x0C954C moveq ; move.w */
    d1 = rd16(m, 0x000C956Au + (uint32_t)((int32_t)(int16_t)d0 * 2)); /* 0x0C9552 */
    wr16(m, a0 + 0x7Au, (uint16_t)(rd16(m, a0 + 0x7Au) - d1)); /* 0x0C955A */
    d1 = (uint16_t)(d1 >> 2);                   /* 0x0C955E lsr.w #2 */
    wr16(m, a0 + 0x78u, (uint16_t)(rd16(m, a0 + 0x78u) - d1)); /* 0x0C9560 */
    r->a[7] += 24u;                             /* 0x0C9564 movem.l (a7)+ */
    r->a[7] += 4u;                              /* 0x0C9568 rts */
}

/* 0x0C94C4 (not reached by the capture yet, not counted): give the 16 objects at A0 (0x80 apart) that are alive
 * (bit 7) the character pointers of the players listed from A1 (wrapping
 * to A5+0x6EA6 at the 0xFF end mark). */
static void h_0C94C4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a1 = r->a[1];
    uint32_t d1 = 0u;                           /* 0x0C94C4 moveq #0,d1 */
    int i;

    for (i = 0; i < 16; i++) {                  /* 0x0C94C6 move.w #$f,d0 ; dbra */
        if (rd8(m, a0) & 0x80u) {               /* 0x0C94CA btst #7,(a0) */
            d1 = (d1 & 0xFFFFFF00u) | rd8(m, a1); /* 0x0C94D0 */
            if (d1 & 0x80u) {                   /* 0x0C94D2 tst.b ; bpl */
                a1 = r->a[5] + 0x6EA6u;         /* 0x0C94D6 */
                d1 = (d1 & 0xFFFFFF00u) | rd8(m, a1);
            }
            wr32(m, a0 + 0x7Cu, rd32(m, TBL + (uint32_t)((int32_t)(int16_t)d1 * 4))); /* 0x0C94DC */
            a1 += 1u;                           /* 0x0C94E6 */
        }
        a0 += 0x80u;                            /* 0x0C94EA */
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                              /* 0x0C94F2 rts */
}

int Bb_0C9392(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sv[10] = { r->d[0], r->d[1], r->d[2], r->d[3], r->d[4], r->d[5],
                        r->a[0], r->a[1], r->a[2], r->a[3] };
    uint32_t entry_sp = r->a[7];
    uint32_t a0, a1, a2, a3;
    uint16_t d2;
    int i;

    save(m, r, sv, 10);                         /* 0x0C9392 movem.l d0-d5/a0-a3,-(a7) */
    wr32(m, a5 + 0x6EA6u, 0xFFFFFFFFu);         /* 0x0C9396 */
    a0 = a5 - 0x3280u;                          /* 0x0C939E */
    a1 = a5 + 0x6EA6u;                          /* 0x0C93A2 */
    d2 = 0u;
    for (i = 0; i < 4; i++) {                   /* 0x0C93A8-0x0C93BC */
        if (rd8(m, a0 + (uint32_t)i) == 2u) {
            wr8(m, a1, (uint8_t)i);             /* 0x0C93B4 move.b d1,(a1) */
            d2 = (uint16_t)((d2 & 0xFF00u) | (uint8_t)(d2 + 1u)); /* 0x0C93B6 addq.b #1,d2 */
            a1 += 1u;
        }
    }
    if (rd32(m, a5 + 0x6EA6u) == 0xFFFFFFFFu) { /* 0x0C93C0 */
        wr8(m, a5 + 0x6EA6u, 0u);               /* 0x0C93CA */
        wr8(m, a5 + 0x6EA7u, 1u);               /* 0x0C93D0 */
        d2 = 2u;                                /* 0x0C93D6 */
    }
    if (rd8(m, a5 + 0x6EAAu) != (uint8_t)d2) {  /* 0x0C93DA cmp.b ; beq */
        uint32_t d1 = 0u;

        wr8(m, a5 + 0x6EAAu, (uint8_t)d2);      /* 0x0C93E0 */
        a0 = a5 - 0x3EB8u;                      /* 0x0C93E4 */
        a1 = a5 + 0x6EA6u;                      /* 0x0C93E8 */
        a2 = 0x000C94F4u;                       /* 0x0C93EC */
        a3 = 0x000C951Eu;                       /* 0x0C93F0 */
        for (i = 0; i < 16; i++) {              /* 0x0C93F6 move.w #$f,d0 ; dbra */
            if (rd8(m, a0) & 0x80u) {           /* 0x0C93FA btst #7,(a0) */
                d1 = (d1 & 0xFFFFFF00u) | rd8(m, a1); /* 0x0C9400 */
                if (d1 & 0x80u) {               /* bpl */
                    a1 = a5 + 0x6EA6u;          /* 0x0C9406 */
                    d1 = (d1 & 0xFFFFFF00u) | rd8(m, a1);
                }
                wr32(m, a0 + 0x7Cu, rd32(m, TBL + (uint32_t)((int32_t)(int16_t)d1 * 4))); /* 0x0C940C */
                a1 += 1u;                       /* 0x0C9416 */
                wr16(m, a0 + 0x7Au, rd16(m, a2)); /* 0x0C941A */
                wr16(m, a0 + 0x78u, rd16(m, a3)); /* 0x0C941E */
                r->a[0] = a0;
                push32(m, r, 0x000C9426u);      /* 0x0C9422 bsr.w 0x0C9548 */
                h_0C9548(m, r);
                a2 += 2u;                       /* 0x0C9426 */
                a3 += 2u;
            }
            a0 += 0x80u;                        /* 0x0C942E */
        }
        goto out;                               /* 0x0C9436 bra 0x0C94BE */
    }
    {
        uint16_t t = (uint16_t)(rd16(m, a5 + 0x6ECAu) - 1u);

        wr16(m, a5 + 0x6ECAu, t);               /* 0x0C943A subq.w #1 */
        if (t & 0x8000u) {                      /* bpl 0x0C9464 */
            wr16(m, a5 + 0x6ECAu, 0x012Cu);     /* 0x0C9440 */
            wr8(m, a5 + 0x6ED4u, (uint8_t)(rd8(m, a5 + 0x6ED4u) ^ 1u)); /* 0x0C9446 bchg #0 */
            r->a[0] = a5 - 0x3EB8u;             /* 0x0C944C */
            r->a[1] = a5 + 0x6EA6u;             /* 0x0C9450 */
            if (rd8(m, a5 + 0x6ED4u) != 0u)     /* 0x0C9454 */
                r->a[1] += 1u;
            push32(m, r, 0x000C9462u);          /* 0x0C945E bsr.w 0x0C94C4 */
            h_0C94C4(m, r);
            goto out;
        }
    }
    a0 = a5 + 0x272u;                           /* 0x0C9464 */
    a1 = a5 + 0x6ECCu;
    a2 = a5 - 0x3280u;
    d2 = 0u;
    for (i = 0; i < 4; i++) {                   /* 0x0C9472 moveq #3,d0 ; dbra */
        if (rd8(m, a2) == 2u) {                 /* 0x0C9474 */
            if ((int8_t)rd8(m, a1) > (int8_t)rd8(m, a0)) { /* 0x0C947C cmp.b (a0),d1 ; ble */
                wr8(m, a1, rd8(m, a0));         /* 0x0C9480 */
                /* 0x0C949A */
                if (d2 == 0u)
                    r->a[1] = a5 + 0x6EA7u;     /* 0x0C94A2 */
                else if (d2 == 1u)
                    r->a[1] = a5 + 0x6EA6u;     /* 0x0C94B2 */
                else
                    goto out;
                r->a[0] = a5 - 0x3EB8u;         /* 0x0C94B6 */
                push32(m, r, 0x000C94BEu);      /* 0x0C94BA bsr.w 0x0C94C4 */
                h_0C94C4(m, r);
                goto out;
            }
            wr8(m, a1, rd8(m, a0));             /* 0x0C9484 */
        }
        a0 += 1u;                               /* 0x0C9486 */
        a1 += 1u;
        a2 += 1u;
        d2 = (uint16_t)(d2 + 1u);               /* 0x0C9492 addq.w #1,d2 */
    }
out:
    /* 0x0C94BE movem.l (a7)+,d0-d5/a0-a3 restores every register */
    r->d[0] = sv[0]; r->d[1] = sv[1]; r->d[2] = sv[2]; r->d[3] = sv[3];
    r->d[4] = sv[4]; r->d[5] = sv[5];
    r->a[0] = sv[6]; r->a[1] = sv[7]; r->a[2] = sv[8]; r->a[3] = sv[9];
    r->a[7] = entry_sp + 4u;                    /* 0x0C94C2 rts */
    return 0;
}
