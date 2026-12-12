/* ROM 0x0A8DD6: animate a projected entry for 40 frames with sound $36. */
#include "gl_auto.h"

/* ROM 0x0B562A: queue sound effect ID (word at SP+4) into sound DPRAM */
static int sGl_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp, svd0, svd1, svd2, sva0, sva1, sva2;
    int16_t cmd, max_cmd;
    uint32_t a0, a1;
    uint16_t d1;
    uint8_t op;
    int16_t off;

    if ((rd8(m, a5 - 0x5D1Cu) & 0x80u) == 0u) { /* 0x0B562A, 0x0B562E */
        if (rd8(m, a5 - 0x5D50u) == 0u || rd8(m, a5 - 0x5CF7u) == 0u) { /* 0x0B5630–0x0B563A */
            r->a[7] += 4u; /* 0x0B563C */
            return 0;
        }
    }
    /* 0x0B563E: Reject requests while the global sound inhibit is set. */
    if ((rd8(m, a5 - 0x7F5Cu) & 0x80u) != 0u) { /* 0x0B563E, 0x0B5642 */
        r->a[7] += 4u;
        return 0;
    }

    /* 0x0B5644: Save volatile registers and dispatch the sound descriptor. */
    sp = r->a[7];
    svd0 = r->d[0];
    svd1 = r->d[1];
    svd2 = r->d[2];
    sva0 = r->a[0];
    sva1 = r->a[1];
    sva2 = r->a[2];
    wr32(m, sp - 24u, svd0); /* 0x0B5644 movem.l */
    wr32(m, sp - 20u, svd1);
    wr32(m, sp - 16u, svd2);
    wr32(m, sp - 12u, sva0);
    wr32(m, sp - 8u, sva1);
    wr32(m, sp - 4u, sva2);
    r->a[7] = sp - 24u;

    if (rd8(m, a5 + 0x70A0u) != 0u) { /* 0x0B5648, 0x0B564C */
        goto out;
    }
    cmd = (int16_t)rd16(m, sp + 4u); /* 0x0B564E */
    if (cmd < 0) { /* 0x0B5652 */
        goto out;
    }
    max_cmd = (int16_t)rd16(m, 0x0B5EB4u); /* 0x0B5654 */
    if (cmd > max_cmd) { /* 0x0B565A, 0x0B565C */
        goto out;
    }

    a1 = 0x00C00000u; /* 0x0B565E */
    d1 = (uint16_t)(rd16(m, a1 + 0x480u) >> 1); /* 0x0B5664, 0x0B5668 */
    a0 = rd32(m, a5 + 0x709Cu); /* 0x0B566A */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)cmd * 4)); /* 0x0B566E */
    op = rd8(m, a0++); /* 0x0B5672, 0x0B5674 */
    off = (int16_t)rd16(m, 0x0B568Eu + (uint32_t)op * 2u); /* 0x0B5676 */
    /* 0x0B567A, 0x0B567C nop */

    r->d[0] = (uint32_t)(uint16_t)off;
    r->d[1] = set_word(r->d[1], d1);
    r->d[2] = set_word(r->d[2], (uint16_t)max_cmd);
    r->a[0] = a0;
    r->a[1] = a1;

    push_long(m, r, 0x0B5682u); /* 0x0B567E */
    if (off != 0x000A) return -1; /* Only mode 0 for command $36 */
    if (Gl_0B5698(m, r) < 0) return -1;

    d1 = (uint16_t)r->d[1];
    d1 = (uint16_t)(d1 + d1); /* 0x0B5682 */
    wr16(m, a1 + 0x480u, d1); /* 0x0B5684 */

out:
    r->d[0] = svd0; /* 0x0B5688 movem.l */
    r->d[1] = svd1;
    r->d[2] = svd2;
    r->a[0] = sva0;
    r->a[1] = sva1;
    r->a[2] = sva2;
    r->a[7] = sp + 4u; /* 0x0B568C */
    return 0;
}


int Gl_0A8DD6(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], 0x40u);   /* 0x0A8DD6 */
    r->d[1] = set_word(r->d[1], 0x40u);   /* 0x0A8DDA */
    r->d[2] = set_word(r->d[2], 0x114u);  /* 0x0A8DDE */
    r->d[3] = set_word(r->d[3], 0x120u);  /* 0x0A8DE2 */
    r->d[5] = set_word(r->d[5], 6u);      /* 0x0A8DE6 */
    r->a[0] = 0x0C64F6u;                  /* 0x0A8DEA */
    wr32(m, 0x4000C4u, 0x1200000u);       /* 0x0A8DF0 */
    wr32(m, 0x4000C0u, 0x900000u);        /* 0x0A8DFA */
    r->d[6] = 39u;                        /* 0x0A8E04 */
    push_word(m, r, 0x36u);               /* 0x0A8E06 */
    push_long(m, r, 0x0A8E10u);           /* 0x0A8E0A */
    if (sGl_0B562A(m, r) < 0) return -1;
    r->a[7] += 2u;                        /* 0x0A8E10 */
    do {
        push_long(m, r, 0x0A8E18u);       /* 0x0A8E12 */
        if (Gl_02EC78(m, r) < 0) return -1;
        r->d[7] = 7u & rd16(m, 0x40F04Cu); /* 0x0A8E18, 0x0A8E1A */
        if (!r->d[7])                      /* 0x0A8E20 */
            r->d[1] = set_word(r->d[1], r->d[1] - 1u); /* 0x0A8E24 */
        push_word(m, r, 1u);               /* 0x0A8E26 */
        push_long(m, r, 0x0A8E30u);        /* 0x0A8E2A */
        if (Gl_0014F2(m, r) < 0) return -1;
        if (r->pc != 0x0A8E30u) return 0;
        r->a[7] += 2u;                     /* 0x0A8E30 */
        wr32(m, 0x4000C0u, rd32(m, 0x4000C0u) + 0x8000u); /* 0x0A8E32 */
        wr32(m, 0x4000C4u, rd32(m, 0x4000C4u) - 0x4000u); /* 0x0A8E3C */
        r->d[6] = set_word(r->d[6], r->d[6] - 1u); /* 0x0A8E46 */
    } while ((uint16_t)r->d[6] != 0xFFFFu);
    wr32(m, 0x4000C4u, 0x2800000u);        /* 0x0A8E4A */
    wr32(m, 0x4000C0u, 0u);                /* 0x0A8E54 */
    push_word(m, r, 0x36u);                /* 0x0A8E5E */
    push_long(m, r, 0x0A8E68u);            /* 0x0A8E62 */
    if (Gl_0B57D2(m, r) < 0) return -1;
    r->a[7] += 2u;                         /* 0x0A8E68 */
    r->a[7] += 4u;                         /* 0x0A8E6A */
    return 0;
}
