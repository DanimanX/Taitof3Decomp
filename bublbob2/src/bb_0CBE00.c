/* ROM 0x0CBE00: orbit with angle +0x68.b at speed 0x18 while +0x70 counts down
 * (flashing bit 2 of (A6) below 0x79); on expiry re-init via 0x0CB512 and
 * hand off to 0x0CB5DA in *(A4). */
#include "bb_auto.h"

/* ROM 0x0D1768: reset boss sub-sprite table state at A5+0x6F0E..0x6F1A. */
static void h_0D1768(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr8(m, a5 + 0x6F1Au, 5u);                  /* 0x0D1768 */
    wr8(m, a5 + 0x6F0Eu, 0u);                  /* 0x0D176E */
    wr8(m, a5 + 0x6F0Fu, 0u);                  /* 0x0D1772 */
    wr32(m, a5 + 0x6F10u, 0x00610108u);        /* 0x0D1776 */
    wr8(m, a5 + 0x6F14u, 0u);                  /* 0x0D177E */
    wr8(m, a5 + 0x6F16u, 0u);                  /* 0x0D1782 */
    r->a[7] += 4u;                             /* 0x0D1786 rts */
}

/* ROM 0x0CD5FE: load boss phase timers A5+0x6EEE/0x6EF2/0x6EF0 from round table. */
static void h_0CD5FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = rd16(m, a5 + 0x00F6u);       /* 0x0CD602-0x0CD604 moveq #0,d0 ; move.w $f6(a5),d0 */
    uint16_t d1 = rd16(m, 0x000CD626u + d0 * 2u); /* 0x0CD608 */

    wr16(m, a5 + 0x6EEEu, d1);                 /* 0x0CD610 */
    d1 >>= 1;                                  /* 0x0CD614 lsr.w #1,d1 */
    wr16(m, a5 + 0x6EF2u, d1);                 /* 0x0CD616 */
    d1 >>= 1;                                  /* 0x0CD61A lsr.w #1,d1 */
    wr16(m, a5 + 0x6EF0u, d1);                 /* 0x0CD61C */
    r->a[7] += 4u;                             /* 0x0CD624 movem.l (a7)+ ; rts */
}

/* ROM 0x0CB512: reset boss object fields for main phase 0x0CB5DA. */
static void h_0CB512(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];

    push_long(m, r, 0x000CB518u);              /* 0x0CB512 jsr 0x0D1768 */
    h_0D1768(m, r);
    push_long(m, r, 0x000CB51Cu);              /* 0x0CB518 bsr.w 0x0CD5FE */
    h_0CD5FE(m, r);
    wr16(m, a5 + 0x6F0Cu, rd16(m, a5 + 0x6EEEu)); /* 0x0CB51C */
    wr8(m, a5 + 0x6F1Au, 0u);                  /* 0x0CB522 */
    wr16(m, a5 + 0x6EDEu, 0u);                 /* 0x0CB528 */
    wr16(m, a6 + 0x60u, 0u);                   /* 0x0CB52C */
    wr8(m, a6 + 0x62u, 0u);                    /* 0x0CB530 */
    wr8(m, a6 + 0x63u, 0u);                    /* 0x0CB534 */
    wr16(m, a6 + 0x64u, 0u);                   /* 0x0CB538 */
    wr8(m, a6 + 0x66u, 0u);                    /* 0x0CB53C */
    wr8(m, a6 + 0x67u, 0u);                    /* 0x0CB540 */
    wr32(m, a6 + 0x68u, 0u);                   /* 0x0CB544 */
    wr32(m, a6 + 0x6Cu, 0u);                   /* 0x0CB548 */
    wr16(m, a6 + 0x70u, 0u);                   /* 0x0CB54C */
    wr8(m, a6 + 0x72u, 0u);                    /* 0x0CB550 */
    wr8(m, a6 + 0x73u, 0u);                    /* 0x0CB554 */
    wr8(m, a6 + 0x74u, 0u);                    /* 0x0CB558 */
    wr8(m, a6 + 0x76u, 7u);                    /* 0x0CB55C */
    wr8(m, a6 + 0x75u, 0u);                    /* 0x0CB562 */
    wr8(m, a5 + 0x01FBu, 1u);                  /* 0x0CB566 */
    wr16(m, a6 + 4u, 0x0014u);                 /* 0x0CB56C */
    wr16(m, a6 + 0x10u, 0u);                   /* 0x0CB572 */
    wr16(m, a6 + 0x12u, 0x0100u);              /* 0x0CB578 */
    wr8(m, a6 + 0x0Eu, 0xAAu);                 /* 0x0CB57E */
    wr16(m, a6 + 0x18u, 0x7B7Cu);              /* 0x0CB584 */
    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 4u)); /* 0x0CB58A */
    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x80u)); /* 0x0CB590 */
    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x40u)); /* 0x0CB596 */
    wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) | 0x40u)); /* 0x0CB59C */
    wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) | 0x80u)); /* 0x0CB5A2 */
    if (rd8(m, a6) & 2u)                       /* 0x0CB5A8 btst #1,(a6) ; beq */
        wr8(m, a6 + 0x62u, 2u);                /* 0x0CB5AE */
    else
        wr8(m, a6 + 0x62u, 3u);                /* 0x0CB5B6 */
    wr8(m, a6 + 0x63u, 0u);                    /* 0x0CB5BC */
    wr16(m, a6 + 0x60u, rd16(m, a5 + 0x6EEEu)); /* 0x0CB5C0 */
    wr16(m, a6 + 0x18u, 0x7B7Cu);              /* 0x0CB5C6 */
    wr32(m, a6 + 0x2Au, 0x000CB1DCu);          /* 0x0CB5CC */
    wr16(m, a6 + 0x2Eu, 0u);                   /* 0x0CB5D4 */
    r->a[7] += 4u;                             /* 0x0CB5D8 rts */
}

int Bb_0CBE00(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint16_t t = (uint16_t)(rd16(m, a6 + 0x70u) - 1u);
    uint8_t ang;
    uint32_t d0, d1;

    wr16(m, a6 + 0x70u, t);                    /* 0x0CBE00 subq.w #1,$70(a6) ; bpl */
    if (t & 0x8000u) {
        push_long(m, r, 0x000CBE0Au);          /* 0x0CBE06 bsr.w 0x0CB512 */
        h_0CB512(m, r);
        wr32(m, r->a[4], 0x000CB5DAu);         /* 0x0CBE0A */
        wr8(m, a6 + 0x0Eu, 0xAAu);             /* 0x0CBE10 */
        wr16(m, a6 + 0x60u, rd16(m, a5 + 0x6EF0u)); /* 0x0CBE16 */
        wr16(m, a5 + 0x6F0Cu, rd16(m, a6 + 0x60u)); /* 0x0CBE1C */
        wr8(m, a6 + 0x67u, 1u);                /* 0x0CBE22 */
        wr32(m, a6 + 0x26u, 0x000CB1DCu);      /* 0x0CBE28 */
        wr32(m, a6 + 0x2Au, rd32(m, a6 + 0x26u)); /* 0x0CBE30 */
        wr16(m, a6 + 0x2Eu, 0u);               /* 0x0CBE36 */
    } else if ((int16_t)t <= 0x0078) {         /* 0x0CBE3C cmpi.w #$78,$70(a6) ; bgt */
        wr8(m, a6, (uint8_t)(rd8(m, a6) ^ 4u)); /* 0x0CBE44 bchg #2,(a6) */
    }
    ang = rd8(m, a6 + 0x68u);                  /* 0x0CBE48-0x0CBE4A */
    r->d[0] = (uint32_t)ang;
    r->a[7] -= 2u; wr16(m, r->a[7], ang);      /* 0x0CBE4E */
    r->a[7] -= 2u; wr16(m, r->a[7], 0x0018u);  /* 0x0CBE50 */
    r->a[7] -= 4u; wr32(m, r->a[7], 0u);       /* 0x0CBE54 */
    r->a[7] -= 4u; wr32(m, r->a[7], 0u);       /* 0x0CBE5A */
    push_long(m, r, 0x000CBE66u);              /* 0x0CBE60 jsr 0x0BDD3E */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    d0 = rd32(m, r->a[7] + 4u);                /* 0x0CBE66 */
    d1 = rd32(m, r->a[7]);                     /* 0x0CBE6A */
    r->a[7] += 0x0Cu;                          /* 0x0CBE6C */
    r->d[0] = d0;
    r->d[1] = d1;
    wr32(m, a6 + 6u, rd32(m, a6 + 6u) + d0);   /* 0x0CBE70 */
    wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + d1); /* 0x0CBE74 */
    wr8(m, a6 + 0x68u, (uint8_t)(rd8(m, a6 + 0x68u) + 1u)); /* 0x0CBE78 */
    r->a[7] += 4u;                             /* 0x0CBE7C rts */
    return 0;
}
