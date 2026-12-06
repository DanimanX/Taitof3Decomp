/* ROM 0x0B5108: spawn an animated effect moving in its parent's direction.
 * Fix: write 0x0174FE's movem.l d0-d2/a0 save (its translation omits it). */
#include "bb_auto.h"

/* ROM 0x0B035C: allocate and initialize the last available effect slot. */
static int allocate_effect(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[5] - 0x60B8u);         /* 0x0B035C */
    r->a[7] -= 2u;
    wr16(m, r->a[7], 0x40u);                    /* 0x0B0360 */
    r->a[7] -= 2u;
    wr16(m, r->a[7], 0x2Bu);                    /* 0x0B0364 */
    push_long(m, r, 0u);                        /* 0x0B0368 */
    push_long(m, r, 0x0B0374u);                 /* 0x0B036E */
    /* 0x0174FE movem.l d0-d2/a0,-(a7): its translation omits the save. */
    wr32(m, r->a[7] - 16u, r->d[0]);
    wr32(m, r->a[7] - 12u, r->d[1]);
    wr32(m, r->a[7] -  8u, r->d[2]);
    wr32(m, r->a[7] -  4u, r->a[0]);
    if (Bb_0174FE(m, r) < 0)
        return -1;
    uint32_t slot = rd32(m, r->a[7]);           /* 0x0B0374 */
    r->a[3] = slot;
    r->a[7] += 12u;                             /* 0x0B0376 */
    if (slot == 0u) {                           /* 0x0B037A-0x0B0380 */
        r->sr |= 1u;                            /* 0x0B0382 */
        r->a[7] += 4u;                          /* 0x0B0386 */
        return 0;
    }
    wr32(m, slot, 0u);                          /* 0x0B0388 */
    wr8(m, slot, 0x8Cu);                        /* 0x0B038A */
    wr16(m, slot + 4u, 0u);                     /* 0x0B038E */
    wr32(m, slot + 6u, 0u);                     /* 0x0B0392 */
    wr32(m, slot + 0xAu, 0u);                   /* 0x0B0396 */
    wr8(m, slot + 0xEu, 0u);                    /* 0x0B039A */
    wr16(m, slot + 0x10u, 0u);                  /* 0x0B039E */
    wr16(m, slot + 0x12u, 0xFE00u);             /* 0x0B03A2 */
    wr8(m, slot + 0x26u, 0u);                   /* 0x0B03A8 */
    r->sr &= (uint16_t)~1u;                     /* 0x0B03AC */
    r->a[7] += 4u;                              /* 0x0B03B0 */
    return 0;
}

int Bb_0B5108(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], a0 = r->a[0], a3 = r->a[3];

    r->a[7] -= 16u;                             /* 0x0B5108 */
    wr32(m, sp - 16u, d0);
    wr32(m, sp - 12u, d1);
    wr32(m, sp - 8u, a0);
    wr32(m, sp - 4u, a3);
    uint32_t parent = rd32(m, sp + 0x12u);     /* 0x0B510C */
    r->a[0] = parent;
    push_long(m, r, 0x0B5116u);                 /* 0x0B5110 */
    if (allocate_effect(m, r) < 0)
        return -1;
    if (r->sr & 1u)                            /* 0x0B5116 */
        goto restore;

    uint32_t slot = r->a[3];
    wr8(m, slot + 2u, rd8(m, slot + 2u) | 0x40u); /* 0x0B511A */
    wr8(m, slot + 0xEu, 0xB0u);                /* 0x0B5120 */
    wr16(m, slot + 0x18u, 0x797Au);             /* 0x0B5126 */
    wr16(m, slot + 0x16u, 0u);                  /* 0x0B512C */
    wr32(m, slot + 0x34u, rd32(m, sp + 0xEu));  /* 0x0B5130 */
    wr8(m, slot + 0x14u, rd8(m, sp + 5u));      /* 0x0B5136 */
    wr8(m, slot + 0x22u, 8u);                   /* 0x0B513C */
    wr16(m, slot + 0x26u, 0u);                  /* 0x0B5142 */
    wr32(m, slot + 0x30u, parent);              /* 0x0B5146 */
    wr16(m, slot + 0x12u, rd16(m, parent + 0x12u)); /* 0x0B514A */
    wr16(m, slot + 0x12u, rd16(m, slot + 0x12u) - 1u); /* 0x0B5150 */
    uint16_t param = rd16(m, sp + 0x16u);       /* 0x0B5154 */
    wr8(m, slot + 0x15u, (uint8_t)param);       /* 0x0B5158 */
    wr32(m, slot + 0x2Cu, 0x00020000u);         /* 0x0B515C */
    if (rd8(m, parent + 3u) & 1u) {             /* 0x0B5164-0x0B516A */
        wr8(m, slot, rd8(m, slot) | 2u);        /* 0x0B516C */
        wr32(m, slot + 0x2Cu, 0u - rd32(m, slot + 0x2Cu)); /* 0x0B5170 */
    }
    wr32(m, slot + 0x38u, 0x0B53B0u);          /* 0x0B5174 */
    wr16(m, slot + 0x3Eu, 0xFFFFu);             /* 0x0B517C */
    wr16(m, slot + 0x3Cu, 0u);                  /* 0x0B5182 */
    r->d[0] = (d0 & 0xFFFF0000u) | param;
    push_long(m, r, slot);                     /* 0x0B5186 */
    push_long(m, r, 0x0B518Eu);                 /* 0x0B5188 */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                              /* 0x0B518E */
    wr32(m, slot + 6u, rd32(m, sp + 0xAu));     /* 0x0B5192 */
    wr32(m, slot + 0xAu, rd32(m, sp + 6u));     /* 0x0B5198 */
restore:
    r->d[0] = d0;                               /* 0x0B519E */
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[3] = a3;
    r->a[7] = sp + 4u;                          /* 0x0B51A2 */
    return 0;
}
