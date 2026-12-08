/* ROM 0x002320: mirror of 0x0021A8 for bottom-up tiles: A0 is moved down by
 * (D7's stream byte << 8) and the rows are filled from the bottom upwards
 * (A0 -= 0x100 per row). Same stream format: two counts, then literal longs,
 * zero skips, 0x8000|n repeats, 0xF000|n increments and 0x?000|n repeats,
 * with the 0x84000000 tag kept in D0's high word. */
#include "gl_auto.h"

/* dbra: decrement the low word, true while it is not 0xFFFF */
static int dbra(uint32_t *reg)
{
    uint16_t v = (uint16_t)((*reg & 0xFFFFu) - 1u);
    *reg = (*reg & 0xFFFF0000u) | v;
    return v != 0xFFFFu;
}

int Gl_002320(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t w, d1w;

    r->a[7] = sp - 16u;                            /* 0x002320 movem.l d5-d7/a2,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[5]);
    wr32(m, r->a[7] + 4u, r->d[6]);
    wr32(m, r->a[7] + 8u, r->d[7]);
    wr32(m, r->a[7] + 12u, r->a[2]);

    r->d[0] = (r->d[0] & 0x01FFFFFFu) | 0x84000000u; /* 0x002324..0x00232A */
    r->d[6] = 0u;                                  /* 0x002330 moveq #0,d6 */
    r->d[7] = 0u;                                  /* 0x002332 moveq #0,d7 */
    r->d[6] = rd8(m, r->a[1]);                     /* 0x002334 move.b (a1)+,d6 */
    r->a[1] += 1u;
    r->d[7] = rd8(m, r->a[1]);                     /* 0x002336 move.b (a1)+,d7 */
    r->a[1] += 1u;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (r->d[7] & 0xFFFFu); /* 0x002338 move.w d7,d1 */
    r->d[1] <<= 8;                                 /* 0x00233A lsl.l #$8,d1 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)(r->d[1] & 0xFFFFu); /* 0x00233C adda.w d1,a0 */

row:                                               /* 0x00233E */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (r->d[6] & 0xFFFFu);
    r->a[2] = r->a[0];                             /* 0x002340 lea (a0),a2 */
lit:                                               /* 0x002342 */
    w = rd16(m, r->a[1]);                          /* 0x002342 move.w (a1)+,d0 */
    r->a[1] += 2u;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    if ((w & 0x8000u) != 0u) goto neg;             /* 0x002344 bmi */
    if (w == 0u) goto zero;                        /* 0x002346 beq */
    wr32(m, r->a[2], r->d[0]);                     /* 0x002348 move.l d0,(a2)+ */
    r->a[2] += 4u;
tail:                                              /* 0x00234A */
    if (dbra(&r->d[5])) goto lit;                  /* 0x00234A dbra d5 */
    r->a[0] -= 0x100u;                             /* 0x00234E lea -$100(a0),a0 */
    if (dbra(&r->d[7])) goto row;                  /* 0x002352 dbra d7 */
    goto done;

zero:                                              /* 0x00235C */
    r->a[2] += 4u;                                 /* 0x00235C addq.l #$4,a2 */
    if (dbra(&r->d[5])) goto lit;                  /* 0x00235E dbra d5 */
    r->a[0] -= 0x100u;                             /* 0x002362 */
    if (dbra(&r->d[7])) goto row;                  /* 0x002366 dbra d7 */
    goto done;

neg:                                               /* 0x002370 */
    if (w >= 0xF000u) goto incrun;                 /* 0x002370 cmpi.w #$f000 ; bcc */
    d1w = (uint16_t)(w & 0x0FFFu);                 /* 0x002376..0x002378 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
                                                   /* 0x00237C */
    w = rd16(m, r->a[1]);
    r->a[1] += 2u;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    if (w == 0u) goto repzero;                     /* 0x00237E beq 0x239C */
repw:                                              /* 0x002380 */
    wr32(m, r->a[2], r->d[0]);                     /* 0x002380 move.l d0,(a2)+ */
    r->a[2] += 4u;
    d1w = (uint16_t)((r->d[1] & 0xFFFFu) - 1u);    /* 0x002382 subq.w #$1,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
    if ((d1w & 0x8000u) != 0u) goto tail;          /* 0x002384 bmi 0x234A */
    if (dbra(&r->d[5])) goto repw;                 /* 0x002386 dbra d5 */
    r->a[0] -= 0x100u;                             /* 0x00238A */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (r->d[6] & 0xFFFFu); /* 0x00238E */
    r->a[2] = r->a[0];                             /* 0x002390 */
    if (dbra(&r->d[7])) goto repw;                 /* 0x002392 dbra d7 */
    goto done;

repzero:                                           /* 0x00239C */
    r->a[2] += 4u;                                 /* 0x00239C */
    d1w = (uint16_t)((r->d[1] & 0xFFFFu) - 1u);    /* 0x00239E */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
    if ((d1w & 0x8000u) != 0u) goto tail;          /* 0x0023A0 bmi 0x234A */
    if (dbra(&r->d[5])) goto repzero;              /* 0x0023A2 dbra d5 */
    r->a[0] -= 0x100u;                             /* 0x0023A6 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (r->d[6] & 0xFFFFu); /* 0x0023AA */
    r->a[2] = r->a[0];                             /* 0x0023AC */
    if (dbra(&r->d[7])) goto repzero;              /* 0x0023AE dbra d7 */
    goto done;

incrun:                                            /* 0x0023B8 */
    d1w = (uint16_t)(w & 0x0FFFu);                 /* 0x0023B8..0x0023BA */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
                                                   /* 0x0023BE */
    w = rd16(m, r->a[1]);
    r->a[1] += 2u;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
incwrite:                                          /* 0x0023C0 */
    wr32(m, r->a[2], r->d[0]);                     /* 0x0023C0 move.l d0,(a2)+ */
    r->a[2] += 4u;
    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              (uint16_t)((r->d[0] & 0xFFFFu) + 1u); /* 0x0023C2 addq.w #$1,d0 */
    d1w = (uint16_t)((r->d[1] & 0xFFFFu) - 1u);    /* 0x0023C4 subq.w #$1,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
    if ((d1w & 0x8000u) != 0u) goto tail;          /* 0x0023C6 bmi 0x234A */
    if (dbra(&r->d[5])) goto incwrite;             /* 0x0023C8 dbra d5 */
    r->a[0] -= 0x100u;                             /* 0x0023CC */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (r->d[6] & 0xFFFFu); /* 0x0023D0 */
    r->a[2] = r->a[0];                             /* 0x0023D2 */
    if (dbra(&r->d[7])) goto incwrite;             /* 0x0023D4 dbra d7 */

done:
    r->d[5] = rd32(m, r->a[7] + 0u);               /* 0x0023D8 movem.l (a7)+ */
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[2] = rd32(m, r->a[7] + 12u);
    r->a[7] = sp + 4u;
    return 0;
}
