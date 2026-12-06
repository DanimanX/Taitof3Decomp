/* ROM 0x0CEBDE: count down +0x62 while orbiting with angle +0x64 at speed 0x18; on expiry re-init via 0x0CE402 and transition *(A4) to 0x0CE4FC.
 * Fixed: the 0x0CE402 movem.l d0-d5/a0-a3 frame (40 bytes) is now written.
 */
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

/* ROM 0x0CE402: initialize boss battle state, enemy mode 4 via 0x01BE54, and mark nearby enemies. */
static int h_0CE402(const f3mem_t *m, f3regs_t *r)
{
    f3regs_t saved = *r;
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint32_t sp = r->a[7];
    uint32_t a0;
    int i;

    r->a[7] = sp - 40u;                        /* 0x0CE402 movem.l d0-d5/a0-a3,-(a7) */
    for (i = 0; i < 10; i++)
        wr32(m, r->a[7] + (uint32_t)i * 4u, i < 6 ? saved.d[i] : saved.a[i - 6]);
    push_long(m, r, 0x000CE40Cu);              /* 0x0CE406 jsr 0x0D1768 */
    h_0D1768(m, r);

    wr8(m, a5 + 0x6F1Au, 0u);                  /* 0x0CE40C */
    wr16(m, a5 + 0x6F02u, 0u);                 /* 0x0CE412 */
    wr16(m, a6 + 0x60u, 0u);                   /* 0x0CE416 */
    wr16(m, a6 + 0x62u, 0u);                   /* 0x0CE41A */
    wr32(m, a6 + 0x64u, 0u);                   /* 0x0CE41E */
    wr32(m, a6 + 0x68u, 0u);                   /* 0x0CE422 */
    wr8(m, a6 + 0x6Cu, 0u);                    /* 0x0CE426 */
    wr8(m, a6 + 0x6Du, 0u);                    /* 0x0CE42A */
    wr8(m, a6 + 0x6Eu, 0u);                    /* 0x0CE42E */
    wr8(m, a6 + 0x6Fu, 0u);                    /* 0x0CE432 */
    wr8(m, a6 + 0x70u, 0u);                    /* 0x0CE436 */
    wr8(m, a6 + 0x75u, 0x70u);                 /* 0x0CE43A */
    wr16(m, a6 + 0x72u, 0u);                   /* 0x0CE440 */
    wr8(m, a6 + 0x74u, 0u);                    /* 0x0CE444 */
    wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) & ~0x10u)); /* 0x0CE448 */
    wr8(m, a6 + 0x76u, 0u);                    /* 0x0CE44E */
    wr8(m, a5 + 0x01FBu, 1u);                  /* 0x0CE452 */
    wr8(m, a6, (uint8_t)(rd8(m, a6) & ~4u));   /* 0x0CE458 */
    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x40u)); /* 0x0CE45C */
    wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) | 0x80u)); /* 0x0CE462 */
    wr32(m, a5 + 0x6EF8u, a6);                 /* 0x0CE468 */
    wr8(m, a5 + 0x6EFCu, 0u);                  /* 0x0CE46C */
    wr8(m, a5 + 0x6EFDu, 1u);                  /* 0x0CE470 */
    wr8(m, a5 + 0x6EFEu, 0u);                  /* 0x0CE476 */
    wr8(m, a5 + 0x6EFFu, 0u);                  /* 0x0CE47A */
    wr8(m, a5 + 0x6F00u, 0u);                  /* 0x0CE47E */
    wr16(m, a6 + 4u, 0x0014u);                 /* 0x0CE482 */
    wr16(m, a6 + 0x10u, 0u);                   /* 0x0CE488 */
    wr16(m, a6 + 0x12u, 0x0100u);              /* 0x0CE48E */
    wr8(m, a6 + 0x0Eu, 0u);                    /* 0x0CE494 */
    wr16(m, a6 + 0x18u, 0x2F32u);              /* 0x0CE49A */
    wr8(m, a6 + 0x6Eu, (rd8(m, a6) & 2u) ? 1u : 0u); /* 0x0CE4A0-0x0CE4AA */
    wr16(m, a6 + 0x60u, rd16(m, a5 + 0x6EF0u)); /* 0x0CE4B0 */
    wr16(m, a5 + 0x6F0Cu, rd16(m, a6 + 0x60u)); /* 0x0CE4B6 */
    wr8(m, a6 + 0x6Cu, 0u);                    /* 0x0CE4BC */
    wr8(m, a6 + 0x6Fu, 0u);                    /* 0x0CE4C0 */

    push_long(m, r, a6);                       /* 0x0CE4C4 pea (a6) */
    push_word(m, r, 4u);                       /* 0x0CE4C6 */
    push_long(m, r, 0x000CE4D0u);              /* 0x0CE4CA jsr 0x01BE54 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                             /* 0x0CE4D0 */

    a0 = a5 - 0x3EB8u;                         /* 0x0CE4D4 */
    for (i = 0x0F; i >= 0; i--) {              /* 0x0CE4D8-0x0CE4F2 */
        if ((rd8(m, a0) & 0x80u) && (int8_t)rd8(m, a0 + 0x71u) <= 10)
            wr8(m, a0, (uint8_t)(rd8(m, a0) | 4u)); /* 0x0CE4EA */
        a0 += 0x80u;                           /* 0x0CE4EE */
    }

    for (i = 0; i < 6; i++)                    /* 0x0CE4F6 movem.l (a7)+,d0-d5/a0-a3 */
        r->d[i] = saved.d[i];
    for (i = 0; i < 4; i++)
        r->a[i] = saved.a[i];
    r->a[7] = sp + 4u;                         /* 0x0CE4FA rts */
    return 0;
}

int Bb_0CEBDE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint16_t t = (uint16_t)(rd16(m, a6 + 0x62u) - 1u);
    uint8_t ang;
    uint32_t d0, d1;

    wr16(m, a6 + 0x62u, t);                    /* 0x0CEBDE subq.w #1,$62(a6) ; bpl */
    if (t & 0x8000u) {
        push_long(m, r, 0x000CEBE8u);          /* 0x0CEBE4 bsr.w 0x0CE402 */
        if (h_0CE402(m, r) < 0)
            return -1;
        wr32(m, r->a[4], 0x000CE4FCu);         /* 0x0CEBE8 */
        wr8(m, a5 + 0x6EFCu, 0u);              /* 0x0CEBEE */
        wr8(m, a6, (uint8_t)(rd8(m, a6) & ~4u)); /* 0x0CEBF2 */
    } else if ((int16_t)t <= 0x0078) {         /* 0x0CEBF8 cmpi.w #$78,$62(a6) ; bgt */
        wr8(m, a6, (uint8_t)(rd8(m, a6) ^ 4u)); /* 0x0CEC00 bchg #2,(a6) */
    }

    ang = rd8(m, a6 + 0x64u);                  /* 0x0CEC04-0x0CEC06 */
    r->d[0] = (uint32_t)ang;
    push_word(m, r, ang);                      /* 0x0CEC0A */
    push_word(m, r, 0x0018u);                  /* 0x0CEC0C */
    push_long(m, r, 0u);                       /* 0x0CEC10 */
    push_long(m, r, 0u);                       /* 0x0CEC16 */
    push_long(m, r, 0x000CEC22u);              /* 0x0CEC1C jsr 0x0BDD3E */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    d0 = rd32(m, r->a[7] + 4u);                /* 0x0CEC22 */
    d1 = rd32(m, r->a[7]);                     /* 0x0CEC26 */
    r->a[7] += 0x0Cu;                          /* 0x0CEC28 */
    r->d[0] = d0;
    r->d[1] = d1;
    wr32(m, a6 + 6u, rd32(m, a6 + 6u) + d0);   /* 0x0CEC2C */
    wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + d1); /* 0x0CEC30 */
    wr8(m, a6 + 0x64u, (uint8_t)(rd8(m, a6 + 0x64u) + 1u)); /* 0x0CEC34 */
    r->a[7] += 4u;                             /* 0x0CEC38 rts */
    return 0;
}
