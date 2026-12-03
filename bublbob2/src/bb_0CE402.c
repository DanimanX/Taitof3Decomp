/* ROM 0x0CE402: reset boss state, hitboxes, flags, and HP bar (0x0D1768), select mode 4 (0x01BE54), and set bit 2 on active enemies with +0x71 <= 10. */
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

int Bb_0CE402(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], sp = r->a[7];
    uint32_t sv[10];

    sv[0] = r->d[0]; sv[1] = r->d[1]; sv[2] = r->d[2];
    sv[3] = r->d[3]; sv[4] = r->d[4]; sv[5] = r->d[5];
    sv[6] = r->a[0]; sv[7] = r->a[1]; sv[8] = r->a[2]; sv[9] = r->a[3];
    r->a[7] -= 40u;                            /* 0x0CE402 movem.l d0-d5/a0-a3,-(a7) */
    for (int i = 0; i < 10; i++)
        wr32(m, r->a[7] + (uint32_t)i * 4u, sv[i]);

    push_long(m, r, 0x000CE40Cu);              /* 0x0CE406 jsr 0xD1768 */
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
    wr8(m, a6 + 3u, rd8(m, a6 + 3u) & ~0x10u); /* 0x0CE448 */
    wr8(m, a6 + 0x76u, 0u);                    /* 0x0CE44E */
    wr8(m, a5 + 0x1FBu, 1u);                   /* 0x0CE452 */
    wr8(m, a6, rd8(m, a6) & ~4u);              /* 0x0CE458 */
    wr8(m, a6 + 2u, rd8(m, a6 + 2u) | 0x40u);  /* 0x0CE45C */
    wr8(m, a6 + 3u, rd8(m, a6 + 3u) | 0x80u);  /* 0x0CE462 */
    wr32(m, a5 + 0x6EF8u, a6);                 /* 0x0CE468 */
    wr8(m, a5 + 0x6EFCu, 0u);                  /* 0x0CE46C */
    wr8(m, a5 + 0x6EFDu, 1u);                  /* 0x0CE470 */
    wr8(m, a5 + 0x6EFEu, 0u);                  /* 0x0CE476 */
    wr8(m, a5 + 0x6EFFu, 0u);                  /* 0x0CE47A */
    wr8(m, a5 + 0x6F00u, 0u);                  /* 0x0CE47E */
    wr16(m, a6 + 4u, 0x14u);                   /* 0x0CE482 */
    wr16(m, a6 + 0x10u, 0u);                   /* 0x0CE488 */
    wr16(m, a6 + 0x12u, 0x100u);               /* 0x0CE48E */
    wr8(m, a6 + 0x0Eu, 0u);                    /* 0x0CE494 */
    wr16(m, a6 + 0x18u, 0x2F32u);              /* 0x0CE49A */
    wr8(m, a6 + 0x6Eu, 0u);                    /* 0x0CE4A0 */
    if (rd8(m, a6) & 2u)                       /* 0x0CE4A4-0x0CE4A8 */
        wr8(m, a6 + 0x6Eu, 1u);                /* 0x0CE4AA */
    wr16(m, a6 + 0x60u, rd16(m, a5 + 0x6EF0u)); /* 0x0CE4B0 */
    wr16(m, a5 + 0x6F0Cu, rd16(m, a6 + 0x60u)); /* 0x0CE4B6 */
    wr8(m, a6 + 0x6Cu, 0u);                    /* 0x0CE4BC */
    wr8(m, a6 + 0x6Fu, 0u);                    /* 0x0CE4C0 */

    push_long(m, r, a6);                       /* 0x0CE4C4 */
    push_word(m, r, 4u);                       /* 0x0CE4C6 */
    push_long(m, r, 0x000CE4D0u);              /* 0x0CE4CA */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                             /* 0x0CE4D0 */

    uint32_t a0 = a5 - 0x3EB8u;                /* 0x0CE4D4 */
    for (int d0 = 0x0F; d0 >= 0; d0--) {       /* 0x0CE4D8..0x0CE4F2 */
        if ((rd8(m, a0) & 0x80u) && (int8_t)rd8(m, a0 + 0x71u) <= 0x0A) /* 0x0CE4DA-0x0CE4E8 */
            wr8(m, a0, rd8(m, a0) | 4u);       /* 0x0CE4EA */
        a0 += 0x80u;                           /* 0x0CE4EE */
    }

    for (int i = 0; i < 6; i++) r->d[i] = sv[i]; /* 0x0CE4F6 */
    for (int i = 0; i < 4; i++) r->a[i] = sv[6 + i];
    r->a[7] = sp + 4u;                         /* 0x0CE4FA rts */
    return 0;
}
