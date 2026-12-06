/* ROM 0x0BC8E6: spawn a projectile/effect from spawner args, set palette via 0x0BCBC4, and register via 0x0431AE. */
/* Fixed: the 0x0BC8E6 movem.l d0-d4/d6-d7/a0/a3 frame, the 0x0174FE
 * movem.l d0-d2/a0 save (0x0B036E), and the 0x0BCBC4 movem.l d0-d1/a0-a1
 * frame are now written where the ROM writes them. */
#include "bb_auto.h"

/* ROM 0x0B035C: allocate an effect from the pool and clear its base fields. */
static uint32_t h_0B035C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[5] - 0x60B8u);        /* 0x0B035C */
    push_word(m, r, 0x40u);                    /* 0x0B0360 */
    push_word(m, r, 0x2Bu);                    /* 0x0B0364 */
    push_long(m, r, 0u);                       /* 0x0B0368 */
    push_long(m, r, 0x0B0374u);                /* 0x0B036E */
    /* 0x0174FE movem.l d0-d2/a0,-(a7): written locally (the translated
     * Bb_0174FE omits its own save frame). */
    wr32(m, r->a[7] - 16u, r->d[0]);
    wr32(m, r->a[7] - 12u, r->d[1]);
    wr32(m, r->a[7] - 8u, r->d[2]);
    wr32(m, r->a[7] - 4u, r->a[0]);
    Bb_0174FE(m, r);
    uint32_t slot = rd32(m, r->a[7]);          /* 0x0B0374 */
    r->a[3] = slot;
    r->a[7] += 12u;                            /* 0x0B0376 */
    if (slot != 0u) {                          /* 0x0B037A-0x0B0386 */
        wr32(m, slot, 0x8C000000u);            /* 0x0B0388-0x0B038A */
        wr16(m, slot + 4u, 0u);                /* 0x0B038E */
        wr32(m, slot + 6u, 0u);                /* 0x0B0392 */
        wr32(m, slot + 0xAu, 0u);              /* 0x0B0396 */
        wr8(m, slot + 0xEu, 0u);               /* 0x0B039A */
        wr16(m, slot + 0x10u, 0u);             /* 0x0B039E */
        wr16(m, slot + 0x12u, 0xFE00u);        /* 0x0B03A2 */
        wr8(m, slot + 0x26u, 0u);              /* 0x0B03A8 */
    }
    r->sr = (uint16_t)((r->sr & ~1u) | (slot == 0u)); /* 0x0B0382 / 0x0B03AC */
    r->a[7] += 4u;                             /* 0x0B0386 / 0x0B03B0 */
    return slot;
}

/* ROM 0x0BCBC4: write palette entries from table 0x0BCC0E[idx & 0x1F] to target buffer or A5-0x16F4. */
static void h_0BCBC4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = rd32(m, sp + 8u) + 2u;       /* 0x0BCBC8-0x0BCBCC */
    uint16_t d1 = 3u;                          /* 0x0BCBD0 */
    uint16_t flag = rd16(m, sp + 6u);          /* 0x0BCBD4 */
    uint16_t idx;
    uint32_t a1;

    r->a[7] = sp - 16u;                        /* 0x0BCBC4 movem.l d0-d1/a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[1]);

    if (flag != 0u) {                          /* 0x0BCBD8 */
        a0 = r->a[5] - 0x16F4u + 2u;           /* 0x0BCBDA-0x0BCBDE */
        d1 = 6u;                               /* 0x0BCBE2 */
    }
    idx = rd16(m, sp + 4u) & 0x1Fu;            /* 0x0BCBE6-0x0BCBEA */
    a1 = rd32(m, 0x0BCC0Eu + (uint32_t)idx * 4u); /* 0x0BCBEE */
    do {
        wr32(m, a0, rd32(m, a1 + (uint32_t)d1 * 4u)); /* 0x0BCBF4 */
        a0 += 0xAu;                            /* 0x0BCBF8 */
    } while ((d1 = (uint16_t)(d1 - 1u)) != 0xFFFFu); /* 0x0BCBFC */
    r->a[7] = sp + 4u;                         /* 0x0BCC00 movem.l (a7)+ ; rts */
}

int Bb_0BC8E6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5];
    uint32_t saved_d0 = r->d[0], saved_d1 = r->d[1], saved_d2 = r->d[2];
    uint32_t saved_d3 = r->d[3], saved_d4 = r->d[4], saved_d6 = r->d[6];
    uint32_t saved_d7 = r->d[7], saved_a0 = r->a[0], saved_a3 = r->a[3];
    uint32_t parent = rd32(m, sp + 0x12u);     /* 0x0BC8EA */
    uint32_t slot;

    r->a[7] -= 0x24u;                          /* 0x0BC8E6 movem */
    wr32(m, r->a[7] + 0x00u, saved_d0);
    wr32(m, r->a[7] + 0x04u, saved_d1);
    wr32(m, r->a[7] + 0x08u, saved_d2);
    wr32(m, r->a[7] + 0x0Cu, saved_d3);
    wr32(m, r->a[7] + 0x10u, saved_d4);
    wr32(m, r->a[7] + 0x14u, saved_d6);
    wr32(m, r->a[7] + 0x18u, saved_d7);
    wr32(m, r->a[7] + 0x1Cu, saved_a0);
    wr32(m, r->a[7] + 0x20u, saved_a3);
    r->a[0] = parent;
    push_long(m, r, 0x0BC8F4u);                /* 0x0BC8EE */
    slot = h_0B035C(m, r);
    if (slot != 0u) {                          /* 0x0BC8F4 */
        uint16_t d3;

        wr8(m, slot + 2u, rd8(m, slot + 2u) | 0x40u); /* 0x0BC8F8 */
        wr8(m, slot + 3u, rd8(m, slot + 3u) | 0x40u); /* 0x0BC8FE */
        wr8(m, slot + 0xEu, 0xAAu);            /* 0x0BC904 */
        wr16(m, slot + 0x18u, 0x7474u);        /* 0x0BC90A */
        wr16(m, slot + 0x16u, 0u);             /* 0x0BC910 */
        wr32(m, slot + 0x34u, rd32(m, sp + 0xEu)); /* 0x0BC914 */
        wr8(m, slot + 0x14u, rd8(m, sp + 5u)); /* 0x0BC91A */
        wr8(m, slot + 0x22u, 0u);              /* 0x0BC920 */
        wr16(m, slot + 0x26u, 0u);             /* 0x0BC926 */
        wr8(m, slot + 0x27u, rd8(m, a5 + 0x6E78u)); /* 0x0BC92A */
        wr32(m, slot + 6u, 0u);                /* 0x0BC930 */
        wr32(m, slot + 0xAu, 0u);              /* 0x0BC934 */
        wr16(m, slot + 6u, rd16(m, sp + 0xAu)); /* 0x0BC938 */
        wr16(m, slot + 0xAu, rd16(m, sp + 6u)); /* 0x0BC93E */
        wr32(m, slot + 0x30u, parent);         /* 0x0BC944 */
        wr16(m, slot + 0x12u, (uint16_t)(rd16(m, parent + 0x12u) - 1u)); /* 0x0BC948-0x0BC94E */
        wr32(m, slot + 0x38u, 0x000BCBA8u);    /* 0x0BC952 */
        wr16(m, slot + 0x3Eu, 0xFFFFu);        /* 0x0BC95A */
        wr16(m, slot + 0x3Cu, 0u);             /* 0x0BC960 */
        wr16(m, slot + 0x2Cu, 0x77u);          /* 0x0BC964 */
        d3 = rd8(m, slot + 0x27u) & 1u;        /* 0x0BC96A-0x0BC96E */
        push_long(m, r, rd32(m, 0x0BCC06u + (uint32_t)d3 * 4u)); /* 0x0BC972 */
        push_word(m, r, 0u);                   /* 0x0BC978 */
        push_word(m, r, 1u);                   /* 0x0BC97A */
        push_long(m, r, 0x0BC982u);            /* 0x0BC97E */
        h_0BCBC4(m, r);
        r->a[7] += 8u;                         /* 0x0BC982 */
        d3 = (uint16_t)(d3 + 5u);              /* 0x0BC986 */
        wr8(m, a5 + 0x6E6Du, (uint8_t)(rd8(m, a5 + 0x6E6Du) | (1u << (d3 & 7u)))); /* 0x0BC988 */
        push_long(m, r, slot);                 /* 0x0BC98C */
        push_long(m, r, 0x0BC994u);            /* 0x0BC98E */
        if (Bb_0431AE(m, r) < 0)
            return -1;
        r->a[7] += 4u;                         /* 0x0BC994 */
    }
    r->d[0] = saved_d0;                        /* 0x0BC998 */
    r->d[1] = saved_d1;
    r->d[2] = saved_d2;
    r->d[3] = saved_d3;
    r->d[4] = saved_d4;
    r->d[6] = saved_d6;
    r->d[7] = saved_d7;
    r->a[0] = saved_a0;
    r->a[3] = saved_a3;
    r->a[7] = sp + 4u;                         /* 0x0BC99C */
    return 0;
}
