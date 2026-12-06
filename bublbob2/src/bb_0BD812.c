/* ROM 0x0BD812: walking enemy step (object at A6), entered directly by the
 * enemy movement tables: turn around at walls (flag bits 2/3 of A6+1 flip the
 * direction byte A6+0x66 and count turns at A6+0x6A), probe the map
 * (0x002160 on the map at A5-0xAD8) under the feet to start a fall (A6+0x6C
 * and the A6+0x6B timer).
 * This is the half of 0x0BD80A that 0x0BD80A reaches when A6+0x67 == 0 (i.e.
 * the routine at 0x0BD812 itself; the jumping half at 0x0BD8D2 is not
 * entered from here). */
#include "bb_auto.h"

/* ROM 0x002160: map cell read: word at SP+4 = byte [*(SP+0)... ] i.e.
 * SP+4 = map[(row SP+6) * 0x24 + (column SP+8)], map pointer at SP+0
 * (offsets as seen by the caller after its pushes). d0/a0 saved/restored. */
static void h_002160(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7] - 8u;                 /* 0x002160 movem.l d0/a0,-(a7) */
    uint32_t a0;
    uint16_t d0;

    wr32(m, sp, r->d[0]);
    wr32(m, sp + 4u, r->a[0]);
    a0 = rd32(m, sp + 0x0Cu);                   /* 0x002164 */
    d0 = (uint16_t)((uint32_t)rd16(m, sp + 0x12u) * 0x24u); /* 0x002168 ; 0x00216C mulu.w #$24 */
    d0 = (uint16_t)(d0 + rd16(m, sp + 0x14u));  /* 0x002170 */
    d0 = rd8(m, a0 + (uint32_t)(int32_t)(int16_t)d0); /* 0x002174 ; 0x002178 andi.w #$ff */
    wr16(m, sp + 0x10u, d0);                    /* 0x00217C */
    r->a[7] += 4u;                              /* 0x002180 movem.l (a7)+ ; 0x002184 rts */
}

/* push (col, row, 0, map) and call 0x002160; returns the cell */
static uint16_t cell(const f3mem_t *m, f3regs_t *r, uint16_t col, uint16_t row, uint32_t ret)
{
    uint16_t v;

    r->a[7] -= 2u; wr16(m, r->a[7], col);       /* move.w d,-(a7) */
    r->a[7] -= 2u; wr16(m, r->a[7], row);
    r->a[7] -= 2u; wr16(m, r->a[7], 0u);        /* move.w #0,-(a7) */
    r->a[7] -= 4u; wr32(m, r->a[7], r->a[5] - 0x0AD8u); /* pea -$ad8(a5) */
    push_long(m, r, ret);                       /* jsr 0x002160 */
    h_002160(m, r);
    v = rd16(m, r->a[7] + 4u);                  /* move.w 4(a7),d0 */
    r->a[7] += 10u;                             /* lea $a(a7),a7 */
    return v;
}

#define SETW(x, w) ((x) = ((x) & 0xFFFF0000u) | (uint16_t)(w))

static void turn(const f3mem_t *m, uint32_t a6)
{
    wr8(m, a6 + 0x66u, (uint8_t)(rd8(m, a6 + 0x66u) ^ 1u)); /* bchg #0,$66(a6) */
    wr8(m, a6 + 0x6Au, (uint8_t)(rd8(m, a6 + 0x6Au) + 1u)); /* addq.b #1,$6a(a6) */
}

int Bb_0BD812(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t v, w;
    int left = rd8(m, a6 + 0x66u) != 0u;        /* 0x0BD812 tst.b $66(a6) ; bne 0x0BD874 */

    if (rd8(m, a6 + 1u) & (left ? 0x08u : 0x04u)) { /* 0x0BD81A / 0x0BD874 btst */
        turn(m, a6);                            /* 0x0BD822 / 0x0BD87C */
        goto out;
    }
    if (rd8(m, a6 + 0x6Bu) != 0u)               /* 0x0BD82E / 0x0BD888 tst.b $6b(a6) */
        goto dec6b;
    SETW(r->d[0], (uint16_t)((rd16(m, a6 + 6u) >> 3) - 2u)); /* 0x0BD836-0x0BD83C */
    w = (uint16_t)r->d[0];
    SETW(r->d[0], (uint16_t)((rd16(m, a6 + 0x0Au) >> 3) - 1u)); /* 0x0BD840-0x0BD846 */
    v = cell(m, r, w, (uint16_t)r->d[0], left ? 0x000BD8B0u : 0x000BD858u); /* 0x0BD83E-0x0BD85C */
    SETW(r->d[0], v);
    if (v != 0u) {                              /* 0x0BD860 / 0x0BD8B8 tst.w ; bne */
        wr8(m, a6 + 0x6Cu, 1u);                 /* 0x0BD866 / 0x0BD8BE */
        wr8(m, a6 + 0x6Bu, 0x0Au);              /* 0x0BD86C / 0x0BD8C4 */
    }
    goto out;
dec6b:
    wr8(m, a6 + 0x6Bu, (uint8_t)(rd8(m, a6 + 0x6Bu) - 1u)); /* 0x0BD8CC subq.b #1 */
out:
    r->a[7] += 4u;                              /* rts (0x0BD82C/0x0BD864/0x0BD872/0x0BD886/0x0BD8BC/0x0BD8CA/0x0BD8D0) */
    return 0;
}
