/* ROM 0x0021A8: copy one tile row block from the data at A1 into the 0x100-
 * byte rows at A0. The stream starts with two counts (longs per row in D6,
 * rows-1 in D7); each word is either a literal long, a zero (skip 4 bytes),
 * a 0x8000|count run of one repeated long, a 0xF000|.. run of an increasing
 * long, or any other negative word = 0x?000|count repeat of the next long.
 * The long's high word is the (A1 data bank | 0x04000000) tag in D0. */
#include "gl_auto.h"

/* dbra: decrement the low word, true while it is not 0xFFFF */
static int dbra(uint32_t *reg)
{
    uint16_t v = (uint16_t)((*reg & 0xFFFFu) - 1u);
    *reg = (*reg & 0xFFFF0000u) | v;
    return v != 0xFFFFu;
}

int Gl_0021A8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t w, d1w;

    r->a[7] = sp - 16u;                            /* 0x0021A8 movem.l d5-d7/a2,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[5]);
    wr32(m, r->a[7] + 4u, r->d[6]);
    wr32(m, r->a[7] + 8u, r->d[7]);
    wr32(m, r->a[7] + 12u, r->a[2]);

    r->d[0] = (r->d[0] & 0x01FFFFFFu) | 0x04000000u; /* 0x0021AC..0x0021B2 */
    r->d[6] = 0u;                                  /* 0x0021B8 moveq #0,d6 */
    r->d[7] = 0u;                                  /* 0x0021BA moveq #0,d7 */
    r->d[6] = rd8(m, r->a[1]);                     /* 0x0021BC move.b (a1)+,d6 */
    r->a[1] += 1u;
    r->d[7] = rd8(m, r->a[1]);                     /* 0x0021BE move.b (a1)+,d7 */
    r->a[1] += 1u;

row:                                               /* 0x0021C0 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (r->d[6] & 0xFFFFu);
    r->a[2] = r->a[0];                             /* 0x0021C2 lea (a0),a2 */
lit:                                               /* 0x0021C4 */
    w = rd16(m, r->a[1]);                          /* 0x0021C4 move.w (a1)+,d0 */
    r->a[1] += 2u;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    if ((w & 0x8000u) != 0u) goto neg;             /* 0x0021C6 bmi */
    if (w == 0u) goto zero;                        /* 0x0021C8 beq */
    wr32(m, r->a[2], r->d[0]);                     /* 0x0021CA move.l d0,(a2)+ */
    r->a[2] += 4u;
tail:                                              /* 0x0021CC */
    if (dbra(&r->d[5])) goto lit;                  /* 0x0021CC dbra d5 */
    r->a[0] += 0x100u;                             /* 0x0021D0 lea $100(a0),a0 */
    if (dbra(&r->d[7])) goto row;                  /* 0x0021D4 dbra d7 */
    goto done;

zero:                                              /* 0x0021DE */
    r->a[2] += 4u;                                 /* 0x0021DE addq.l #$4,a2 */
    if (dbra(&r->d[5])) goto lit;                  /* 0x0021E0 dbra d5 */
    r->a[0] += 0x100u;                             /* 0x0021E4 */
    if (dbra(&r->d[7])) goto row;                  /* 0x0021E8 dbra d7 */
    goto done;

neg:                                               /* 0x0021F2 */
    if (w >= 0xF000u) goto incrun;                 /* 0x0021F2 cmpi.w #$f000 ; bcc */
    d1w = (uint16_t)(w & 0x0FFFu);                 /* 0x0021F8..0x0021FA */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
                                                   /* 0x0021FE */
    w = rd16(m, r->a[1]);                          /* 0x0021FE move.w (a1)+,d0 */
    r->a[1] += 2u;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    if (w == 0u) goto repzero;                     /* 0x002200 beq 0x221E */
repw:                                              /* 0x002202 */
    wr32(m, r->a[2], r->d[0]);                     /* 0x002202 move.l d0,(a2)+ */
    r->a[2] += 4u;
    d1w = (uint16_t)((r->d[1] & 0xFFFFu) - 1u);    /* 0x002204 subq.w #$1,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
    if ((d1w & 0x8000u) != 0u) goto tail;          /* 0x002206 bmi */
    if (dbra(&r->d[5])) goto repw;                 /* 0x002208 dbra d5 */
    r->a[0] += 0x100u;                             /* 0x00220C */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (r->d[6] & 0xFFFFu); /* 0x002210 */
    r->a[2] = r->a[0];                             /* 0x002212 lea (a0),a2 */
    if (dbra(&r->d[7])) goto repw;                 /* 0x002214 dbra d7 */
    goto done;

repzero:                                           /* 0x00221E */
    r->a[2] += 4u;                                 /* 0x00221E */
    d1w = (uint16_t)((r->d[1] & 0xFFFFu) - 1u);    /* 0x002220 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
    if ((d1w & 0x8000u) != 0u) goto tail;          /* 0x002222 bmi */
    if (dbra(&r->d[5])) goto repzero;              /* 0x002224 dbra d5 */
    r->a[0] += 0x100u;                             /* 0x002228 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (r->d[6] & 0xFFFFu); /* 0x00222C */
    r->a[2] = r->a[0];                             /* 0x00222E */
    if (dbra(&r->d[7])) goto repzero;              /* 0x002230 dbra d7 */
    goto done;

incrun:                                            /* 0x00223A */
    d1w = (uint16_t)(w & 0x0FFFu);                 /* 0x00223A..0x00223C */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
                                                   /* 0x002240 */
    w = rd16(m, r->a[1]);                          /* 0x002240 move.w (a1)+,d0 */
    r->a[1] += 2u;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
incwrite:                                          /* 0x002242 */
    wr32(m, r->a[2], r->d[0]);                     /* 0x002242 move.l d0,(a2)+ */
    r->a[2] += 4u;
    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              (uint16_t)((r->d[0] & 0xFFFFu) + 1u); /* 0x002244 addq.w #$1,d0 */
    d1w = (uint16_t)((r->d[1] & 0xFFFFu) - 1u);    /* 0x002246 subq.w #$1,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
    if ((d1w & 0x8000u) != 0u) goto tail;          /* 0x002248 bmi */
    if (dbra(&r->d[5])) goto incwrite;             /* 0x00224A dbra d5 */
    r->a[0] += 0x100u;                             /* 0x00224E */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (r->d[6] & 0xFFFFu); /* 0x002252 */
    r->a[2] = r->a[0];                             /* 0x002254 */
    if (dbra(&r->d[7])) goto incwrite;             /* 0x002256 dbra d7 */

done:
    r->d[5] = rd32(m, r->a[7] + 0u);               /* 0x00225A movem.l (a7)+ */
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[2] = rd32(m, r->a[7] + 12u);
    r->a[7] = sp + 4u;
    return 0;
}
