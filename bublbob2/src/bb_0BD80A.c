/* ROM 0x0BD80A: walking enemy step (object at A6): turn around at walls
 * (flag bits 2/3 of A6+1 flip the direction byte A6+0x66 and count turns at
 * A6+0x6A), probe the map (0x002160 on the map at A5-0xAD8) under the feet to
 * start a fall (A6+0x6C/A6+0x6B timer), and in the jumping state (A6+0x67)
 * handle the landing state byte A6+0x64 / delay A6+0x6E, the 16.16 X step
 * D5, and probe the 5 cells above for a ledge to jump to (A6+0x64 = 1). */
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

/* entry 0x0BD80A, or 0x0BD812 (the walking half, used directly by the enemy
 * movement tables) */
int Bb_0BD80A_at(const f3mem_t *m, f3regs_t *r, uint32_t entry)
{
    uint32_t a6 = r->a[6];
    uint16_t v, w;
    int i;

    if (entry == 0x000BD812u || rd8(m, a6 + 0x67u) == 0u) { /* 0x0BD80A tst.b $67(a6) ; bne 0x0BD8D2 */
        /* ROM 0x0BD812: walking: */
        int left = rd8(m, a6 + 0x66u) != 0u;    /* 0x0BD812 tst.b $66(a6) ; bne 0x0BD874 */
        uint32_t ret = left ? 0x000BD8B0u : 0x000BD858u;

        if (rd8(m, a6 + 1u) & (left ? 0x08u : 0x04u)) { /* 0x0BD81A / 0x0BD874 btst */
            turn(m, a6);                        /* 0x0BD822 / 0x0BD87C */
            goto out;
        }
        if (rd8(m, a6 + 0x6Bu) != 0u)           /* 0x0BD82E / 0x0BD888 tst.b $6b(a6) */
            goto dec6b;
        SETW(r->d[0], (uint16_t)((rd16(m, a6 + 6u) >> 3) - 2u)); /* 0x0BD836-0x0BD83C */
        w = (uint16_t)r->d[0];
        SETW(r->d[0], (uint16_t)((rd16(m, a6 + 0x0Au) >> 3) - 1u)); /* 0x0BD840-0x0BD846 */
        v = cell(m, r, w, (uint16_t)r->d[0], ret); /* 0x0BD83E-0x0BD85C */
        SETW(r->d[0], v);
        if (v != 0u) {                          /* 0x0BD860 tst.w ; bne */
            wr8(m, a6 + 0x6Cu, 1u);             /* 0x0BD866 */
            wr8(m, a6 + 0x6Bu, 0x0Au);          /* 0x0BD86C */
        }
        goto out;
dec6b:
        wr8(m, a6 + 0x6Bu, (uint8_t)(rd8(m, a6 + 0x6Bu) - 1u)); /* 0x0BD8CC subq.b #1 */
        goto out;
    }

    if (rd8(m, a6 + 0x64u) == 1u) {             /* 0x0BD8D2 cmpi.b #1,$64(a6) */
        SETW(r->d[0], rd16(m, a6 + 0x62u));     /* 0x0BD8DA */
        if ((int16_t)(uint16_t)r->d[0] <= (int16_t)rd16(m, a6 + 0x0Au)) { /* 0x0BD8DE cmp.w ; bgt */
            wr8(m, a6 + 0x64u, 2u);             /* 0x0BD8E4 */
            SETW(r->d[0], (uint16_t)(rd16(m, a6 + 0x7Au) >> 1)); /* 0x0BD8EA lsr.w #1 */
            wr16(m, a6 + 0x6Eu, (uint16_t)r->d[0]); /* 0x0BD8F0 */
            goto out;
        }
        wr8(m, a6 + 0x64u, 0u);                 /* 0x0BD8F6 clr.b $64(a6) */
    }
    {
        int left = rd8(m, a6 + 0x66u) != 0u;    /* 0x0BD8FA tst.b $66(a6) ; bne 0x0BD968 */

        if (rd8(m, a6 + 1u) & (left ? 0x08u : 0x04u)) { /* 0x0BD900 / 0x0BD968 btst */
            if (left)
                wr32(m, a6 + 6u, rd32(m, a6 + 6u) + r->d[5]); /* 0x0BD970 add.l d5,6(a6) */
            else
                wr32(m, a6 + 6u, rd32(m, a6 + 6u) - r->d[5]); /* 0x0BD908 sub.l d5,6(a6) */
            turn(m, a6);
            goto out;
        }
        w = rd16(m, a6 + 0x6Eu);
        if (!(w & 0x8000u)) {                   /* 0x0BD918 tst.w $6e(a6) ; bmi */
            wr16(m, a6 + 0x6Eu, (uint16_t)(w - 1u)); /* 0x0BD91E subq.w #1 */
            goto out;
        }
        if ((int16_t)rd16(m, a6 + 0x0Au) <= 0x38) /* 0x0BD924 cmpi.w #$38,$a(a6) ; ble */
            goto out;
        if (left)
            SETW(r->d[1], (uint16_t)((uint16_t)(rd16(m, a6 + 6u) - 0x10u) >> 3)); /* 0x0BD994-0x0BD99C */
        else
            SETW(r->d[1], (uint16_t)((rd16(m, a6 + 6u) >> 3) - 2u)); /* 0x0BD92C-0x0BD932 */
        SETW(r->d[2], 4u);                      /* move.w #4,d2 */
        for (i = 0; ; i++) {
            SETW(r->d[0], (uint16_t)((rd16(m, a6 + 0x0Au) >> 3) - (uint16_t)r->d[2] - 2u)); /* lsr ; sub.w d2 ; subq #2 */
            v = cell(m, r, (uint16_t)r->d[1], (uint16_t)r->d[0], left ? 0x000BD9BEu : 0x000BD954u);
            SETW(r->d[0], v);
            if (v == 0u) {                      /* tst.w d0 ; beq 0x0BD9D0 */
                wr8(m, a6 + 0x64u, 1u);         /* 0x0BD9D0 */
                goto out;
            }
            SETW(r->d[2], (uint16_t)((uint16_t)r->d[2] - 1u)); /* dbra d2 */
            if ((uint16_t)r->d[2] == 0xFFFFu)
                break;
        }
    }
out:
    r->a[7] += 4u;                              /* rts */
    return 0;
}

int Bb_0BD80A(const f3mem_t *m, f3regs_t *r)
{
    return Bb_0BD80A_at(m, r, 0x000BD80Au);
}
