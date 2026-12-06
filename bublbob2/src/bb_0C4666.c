/* ROM 0x0C4666: slide the effect while its timer and map probes allow it,
 * then switch to the ending animation and burst handler.
 * Fixed: keep d0 = the 0x002160 cell result so Bb_0431AE's d0 save matches the ROM. */
#include "bb_auto.h"

/* ROM 0x002160: read map[row * 0x24 + column]. At entry, the map pointer
 * is at SP+4, the result word at SP+8, the row at SP+0xA and the column
 * at SP+0xC. D0 and A0 are preserved. */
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

int Bb_0C4666(const f3mem_t *m, f3regs_t *r)
{
    uint32_t effect = r->a[6], sp = r->a[7], saved_d0 = r->d[0];
    uint16_t timer = (uint16_t)(rd16(m, effect + 0x24u) - 1u); /* 0x0C466A */
    uint16_t x, y;

    push_long(m, r, saved_d0);                  /* 0x0C4666 movem.l */
    wr16(m, effect + 0x24u, timer);
    if ((timer & 0x8000u) || (rd8(m, effect + 1u) & 2u) ||
        (rd8(m, effect + 3u) & 8u)) {           /* 0x0C466E-0x0C467E */
        wr32(m, r->a[4], 0x0C4740u);           /* 0x0C4680 */
        wr32(m, effect + 0x38u, 0x0C30FCu);    /* 0x0C4686 */
        wr16(m, effect + 0x3Eu, 0xFFFFu);      /* 0x0C468E */
        wr16(m, effect + 0x3Cu, 0u);           /* 0x0C4694 */
        goto animate;                          /* 0x0C469A */
    }

    x = rd16(m, effect + 6u) >> 3;              /* 0x0C469E-0x0C46A6 */
    y = (uint16_t)((rd16(m, effect + 10u) >> 3) - 2u); /* 0x0C46A8-0x0C46B0 */
    r->d[0] = (saved_d0 & 0xFFFF0000u) | y;
    {
        uint16_t cellv = cell(m, r, (uint16_t)(x - 2u), y, 0x0C46C0u); /* 0x0C46B2-0x0C46C4 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | cellv; /* 0x0C46C0 move.w 4(a7),d0 */
        if (cellv != 0u) {                      /* 0x0C46C8-0x0C46CA */
            unsigned offset = rd32(m, effect + 0x2Cu) & 0x80000000u
                ? 3u : 1u;                    /* 0x0C46CC-0x0C46E4 */
            cellv = cell(m, r, (uint16_t)(x - offset), y, 0x0C46FEu); /* 0x0C46E6-0x0C4702 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | cellv; /* 0x0C46FE move.w 4(a7),d0 */
            if (cellv != 0u) {                  /* 0x0C4706-0x0C4708 */
                r->d[0] = rd32(m, effect + 0x2Cu); /* 0x0C4726 */
                wr32(m, effect + 6u, rd32(m, effect + 6u) + r->d[0]); /* 0x0C472A */
                goto animate;
            }
        }
    }
    wr32(m, effect + 0x38u, 0x0C30FCu);        /* 0x0C470A */
    wr16(m, effect + 0x3Eu, 0xFFFFu);          /* 0x0C4712 */
    wr16(m, effect + 0x3Cu, 0u);               /* 0x0C4718 */
    wr32(m, r->a[4], 0x0C4740u);               /* 0x0C471E */
animate:
    push_long(m, r, effect);                    /* 0x0C472E */
    push_long(m, r, 0x0C4736u);                 /* 0x0C4730 */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x0C4736 */
    r->d[0] = saved_d0;                        /* 0x0C473A movem.l */
    r->a[7] = sp + 4u;                         /* 0x0C473E rts */
    return 0;
}
