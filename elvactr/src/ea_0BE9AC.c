/* ROM 0x0BE9AC: full object re-init for an A4 object — clear its work block,
 * seed its motion from the A5-0x6104 mode table, set the frame/timer words,
 * pick the per-mode handler pointer into A4+0x72 (and its +8 long into
 * A4+0x76), reset the animation state, then (only when the mode is 0) arm the
 * A4+0x52/+0x56 motion pair from the 0x0BEB5C table.
 *
 *   0BE9AC  jsr 0x0C27E0 ; bsr 0x0BF16C ; bsr 0x0BF15C ; bsr 0x0BF1A4
 *   0BE9BE  bsr 0x0BEB0E ; bsr 0x0BEA86
 *   0BE9C6  tst.w A5-0x6104 ; bne 0x0BE9D0 ; bsr 0x0BEB46 ; rts */
#include "ea_auto.h"

/* 0x0BF15C: A4+0x70 = -1 (frame id), rts. */
static void s_bf15c(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[4] + 0x070u, 0xFFFFu);             /* 0x0BF15C */
    r->a[7] += 4u;                                  /* 0x0BF162 rts */
}

/* 0x0BF1A4: D0.w = A4+0xA4 + 0x2E; store it to A4+0x66 and A4+0x68. */
static void s_bf1a4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0 = (uint16_t)(rd16(m, a4 + 0x0A4u) + 0x002Eu); /* 0x0BF1A4..0x0BF1A8 */

    r->d[0] = set_word(r->d[0], d0);
    wr16(m, a4 + 0x066u, d0);                       /* 0x0BF1AC */
    wr16(m, a4 + 0x068u, d0);                       /* 0x0BF1B0 */
    r->a[7] += 4u;                                  /* 0x0BF1B4 rts */
}

/* 0x0C5778: clamp A5-0x6104 into the signed bounds pair {0,9} at 0x0C5772
 * and leave it in D0.w (D0's high word is kept). */
static void s_c5778(const f3mem_t *m, f3regs_t *r)
{
    uint16_t v = rd16(m, r->a[5] - 0x6104u);        /* 0x0C5778 */
    int16_t lo = (int16_t)rd16(m, 0x0C5774u);
    int16_t hi = (int16_t)rd16(m, 0x0C5776u);

    if ((int16_t)v < lo)
        v = (uint16_t)lo;
    else if ((int16_t)v > hi)
        v = (uint16_t)hi;
    r->d[0] = set_word(r->d[0], v);
}

/* 0x0BEB0E: D0.w = (clamped A5-0x6104) << 2 + A4+0x4E; A0 = the long from the
 * D0.w-indexed pointer table at PC 0x0BEB1C + 0x86E = 0x0BF38A; then
 * A4+0x72 = A0 and A4+0x76 = long at A0+8. */
static void s_beb0e(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0;
    uint32_t a0;

    push_long(m, r, 0x000BEB14u);                   /* 0x0BEB0E jsr $c5778 */
    s_c5778(m, r);
    d0 = (uint16_t)((uint16_t)r->d[0] << 2);        /* 0x0BEB14 lsl.w #2,d0 */
    d0 = (uint16_t)(d0 + rd16(m, a4 + 0x04Eu));     /* 0x0BEB16 add.w $4e(a4),d0 */
    r->d[0] = set_word(r->d[0], d0);
    a0 = rd32(m, 0x000BF38Au + (uint32_t)(int32_t)(int16_t)d0 * 4u); /* 0x0BEB1A */
    r->a[0] = a0;                                   /* 0x0BEB20 nop */
    wr32(m, a4 + 0x072u, a0);                       /* 0x0BEB22 */
    wr32(m, a4 + 0x076u, rd32(m, a0 + 0x08u));      /* 0x0BEB26 */
    r->a[7] += 4u;                                  /* 0x0BEB2C rts */
}

/* 0x0BEB46: D0 = long from the A4+0x4E-indexed table at 0x0BEB5C; store it
 * to A4+0x52 and A4+0x56. */
static void s_beb46(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t idx = rd16(m, a4 + 0x04Eu);            /* 0x0BEB46 */
    uint32_t d0 = rd32(m, 0x000BEB5Cu + (uint32_t)(int32_t)(int16_t)idx * 4u); /* 0x0BEB4A */

    r->d[0] = d0;
    wr32(m, a4 + 0x052u, d0);                       /* 0x0BEB52 */
    wr32(m, a4 + 0x056u, d0);                       /* 0x0BEB56 */
    r->a[7] += 4u;                                  /* 0x0BEB5A rts */
}

static int ea_0be9ac_body(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000BE9B2u);                   /* 0x0BE9AC jsr $c27e0 */
    Ea_0C27E0(m, r);

    push_long(m, r, 0x000BE9B6u);                   /* 0x0BE9B2 bsr $bf16c */
    Ea_0BF16C(m, r);

    push_long(m, r, 0x000BE9BAu);                   /* 0x0BE9B6 bsr $bf15c */
    s_bf15c(m, r);

    push_long(m, r, 0x000BE9BEu);                   /* 0x0BE9BA bsr $bf1a4 */
    s_bf1a4(m, r);

    push_long(m, r, 0x000BE9C2u);                   /* 0x0BE9BE bsr $beb0e */
    s_beb0e(m, r);

    push_long(m, r, 0x000BE9C6u);                   /* 0x0BE9C2 bsr $bea86 */
    Ea_0BEA86(m, r);

    if ((int16_t)rd16(m, r->a[5] - 0x6104u) != 0) { /* 0x0BE9C6 tst.w ; 0x0BE9CA bne */
        r->a[7] += 4u;                              /* 0x0BE9D0 rts */
        return 0;
    }
    push_long(m, r, 0x000BE9D0u);                   /* 0x0BE9CC bsr $beb46 */
    s_beb46(m, r);

    r->a[7] += 4u;                                  /* 0x0BE9D0 rts */
    return 0;
}

/* 0x0BE9AC leaves through an rts on a balanced stack: A7 at exit is the entry A7
 * plus the return address the rts pops, whatever its inner calls did to it. */
int Ea_0BE9AC(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    int rc = ea_0be9ac_body(m, r);

    if (rc == 0)
        r->a[7] = sp + 4u;
    return rc;
}
