/* ROM 0x154790: per-frame tick of the state object at A4.  When the enable
 * word A4+0x96 is set and the linked object A4+4 is alive it either arms the
 * 0x154598 state (status bits 4/6 of the linked object) or drops the A4+0x56
 * timer; with that timer expired it also runs 0x14FCCA, selects the A5-0x842 /
 * A5+0x9A score block, adds the 0x783C[] table bonus of the current mode via
 * 0x15033C and re-arms the 0x15454A state, then tails into 0x14F2E0 and
 * 0x003AAC.  Only A4+0x96, A4+4, A4+0x10..0x11 are read; A4+0x1C/0x20/0x44/
 * 0x54/0x56/0xCC and one long at A5-0x842+0x62 (or A5+0x9A+0x62) change. */
#include "ea_auto.h"

/* 0x14FCCA: decrement the A4+0x56 timer while the linked object is non-zero.
 * A0 is left pointing at the linked object; every other register survives. */
static void rom_14FCCA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->a[0] = rd32(m, a4 + 4u);                    /* 0x14FCCA movea.l 4(a4),a0 */
    if (rd16(m, r->a[0] + 0x10u) != 0u)            /* 0x14FCCE tst.w 0x10(a0) ; beq */
        wr16(m, a4 + 0x56u, (uint16_t)(rd16(m, a4 + 0x56u) - 1u)); /* 0x14FCD6 */
    r->a[7] += 4u;                                 /* 0x14FCDA rts */
}

/* 0x15039A: check the word at A5+0x4A68 indexed by the caller's mode word.
 * Returns 1 (D0 = 0, Z set) for a 0xBBBB/0x0B0B marker, 0 (D0 = -1) otherwise.
 * Only D0 and A0 are written; the caller's A0 is pushed around the bsr. */
static int rom_15039A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int16_t idx;
    uint16_t w;
    int hit;

    if (rd16(m, a5 + 0x3790u) != 0u) {             /* 0x15039A tst.w 0x3790(a5) ; bne */
        r->d[0] = 0xFFFFFFFFu;                     /* 0x1503BE moveq #-1,d0 */
        hit = 0;
    } else {
        r->a[0] = a5 + 0x4A68u;                    /* 0x1503A2 lea 0x4A68(a5),a0 */
        r->d[0] = set_word(r->d[0],
                           (uint16_t)((r->d[0] & 0xFFFFu)
                                      - rd16(m, a5 + 0x1BC6u))); /* 0x1503A6 sub.w */
        idx = (int16_t)(r->d[0] & 0xFFFFu);
        w = rd16(m, r->a[0] + (uint32_t)((int32_t)idx * 2)); /* 0x1503AA / 0x1503B4 */
        if (w == 0xBBBBu || w == 0x0B0Bu) {
            r->d[0] = 0u;                          /* 0x1503C2 moveq #0,d0 */
            hit = 1;
        } else {
            r->d[0] = 0xFFFFFFFFu;                 /* 0x1503BE moveq #-1,d0 */
            hit = 0;
        }
    }
    r->a[7] += 4u;                                 /* 0x1503C0 / 0x1503C4 rts */
    return hit;
}

/* 0x15033C: add the mode's 0x783C[] long (shifted by the marker test and by
 * bit 7 of A5-0x7FEC = ROM 0x784C) to the score block at A5-0x842+0x62, or at
 * A5+0x9A+0x62 when status bit 3 is set.  D1 and A0 are clobbered; D0 and A1
 * are saved on the stack and restored. */
static void rom_15033C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a1 = r->a[1];
    uint32_t d1 = r->d[1];
    int matched;

    r->a[7] -= 8u;                                 /* 0x15033C movem.l d0/a1,-(a7) */
    wr32(m, r->a[7] + 4u, r->a[1]);                /*   A1 sits at the higher slot */
    wr32(m, r->a[7] + 0u, r->d[0]);

    r->a[0] = rd32(m, a4 + 4u);                    /* 0x150340 movea.l 4(a4),a0 */
    a1 = a5 - 0x842u;                              /* 0x150344 lea -$842(a5),a1 */
    if ((rd8(m, r->a[0] + 0x10u) & 0x20u) == 0u) { /* 0x150348 btst.b #5 ; bne 0x150394 */
        if ((rd8(m, r->a[0] + 0x10u) & 0x08u) != 0u) /* 0x150350 btst.b #3 ; beq */
            a1 = a5 + 0x9Au;                       /* 0x150358 lea 0x9a(a5),a1 */

        r->a[0] = 0x0000783Cu;                     /* 0x15035C lea $783c.l,a0 */
        r->d[0] = 0u;                              /* 0x150362 moveq #0,d0 */
        r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x5Au)); /* 0x150364 move.w 0x5a(a4),d0 */
        r->d[0] = set_word(r->d[0],
                           (uint16_t)((r->d[0] & 0xFFFFu) - 0x0101u)); /* 0x150368 subi.w */
        d1 = rd32(m, r->a[0]
                  + (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu) * 4)); /* 0x15036C */
        r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x4Au)); /* 0x150370 move.w 0x4a(a4),d0 */

        push_long(m, r, r->a[0]);                  /* 0x150374 movem.l a0,-(a7) */
        push_long(m, r, 0x0015037Cu);              /* 0x150378 bsr.w 0x15039A */
        matched = rom_15039A(m, r);
        r->a[0] = rd32(m, r->a[7]);                /* 0x15037C movem.l (a7)+,a0 */
        r->a[7] += 4u;
        if (matched == 0)                          /* 0x150380 beq 0x150386 */
            d1 <<= 1u;                             /* 0x150384 asl.l #1,d1 */
        if ((rd8(m, r->a[0] + 0x10u) & 0x80u) != 0u) /* 0x150386 btst.b #7,0x10(a0) */
            d1 <<= 1u;                             /* 0x15038E asl.l #1,d1 */
        wr32(m, a1 + 0x62u, rd32(m, a1 + 0x62u) + d1); /* 0x150390 add.l d1,0x62(a1) */
    }

    r->d[1] = d1;                                  /* D1 keeps the shifted table value */
    r->d[0] = rd32(m, r->a[7] + 0u);               /* 0x150394 movem.l (a7)+,d0/a1 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                 /* 0x150398 rts */
}

int Ea_154790(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;
    int z;                                         /* Z flag on arrival at 0x1547E2 */

    if (rd16(m, a4 + 0x96u) == 0u) {               /* 0x154790 tst.w 0x96(a4) ; beq */
        z = 1;
    } else {
        a0 = rd32(m, a4 + 4u);                     /* 0x154798 movea.l 4(a4),a0 */
        r->a[0] = a0;
        if (a0 == 0u) {                            /* 0x15479C tst.l a0 ; beq */
            z = 1;
        } else if (rd16(m, a0 + 0x10u) == 0u) {    /* 0x1547A2 tst.w 0x10(a0) ; beq */
            z = 1;
        } else if ((rd8(m, a0 + 0x10u) & 0x10u) != 0u /* 0x1547AA btst.b #4 ; bne */
                   || (rd8(m, a0 + 0x10u) & 0x40u) != 0u) { /* 0x1547B4 btst.b #6 */
            /* 0x1547C6: arm the 0x154598 state */
            wr32(m, a4 + 0x1Cu, 0x00154598u);
            a0 = a4 + 0x34u;                       /* 0x1547CE lea 0x34(a4),a0 */
            wr32(m, a4 + 0x20u, a0);               /* 0x1547D2 */
            wr16(m, a4 + 0x44u, 0u);               /* 0x1547D6 clr.w */
            wr16(m, a4 + 0x56u, 0u);               /* 0x1547DA move.w #0 */
            r->d[0] = 1u;                          /* 0x1547E0 moveq #1,d0 (Z clear) */
            z = 0;
        } else {
            wr16(m, a4 + 0x56u, (uint16_t)(rd16(m, a4 + 0x56u) - 1u)); /* 0x1547BE */
            r->d[0] = 0u;                          /* 0x1547C2 moveq #0,d0 (Z set) */
            z = 1;
        }
    }

    if (z != 0) {                                  /* 0x1547E2 bne 0x154828 */
        /* 0x1547E6 */
        push_long(m, r, 0x001547ECu);
        rom_14FCCA(m, r);
        if ((int16_t)rd16(m, a4 + 0x56u) <= 0) {   /* 0x1547EC tst.w ; bgt 0x154828 */
            a0 = rd32(m, a4 + 4u);                 /* 0x1547F4 movea.l 4(a4),a0 */
            r->a[0] = a0;
            r->d[0] = set_word(r->d[0], rd16(m, a0 + 0x10u)); /* 0x1547F8 move.w 0x10(a0),d0 */
            r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFFFu) & 0x0800u));
            if ((r->d[0] & 0x0800u) != 0u)         /* 0x154800 beq 0x154808 */
                wr16(m, a4 + 0xCCu, 1u);           /* 0x154802 move.w #1 */
            wr16(m, a4 + 0x54u, 4u);               /* 0x154808 move.w #4 */
            push_long(m, r, 0x00154814u);          /* 0x15480E jsr 0x15033C */
            rom_15033C(m, r);
            wr32(m, a4 + 0x1Cu, 0x0015454Au);      /* 0x154814 */
            a0 = a4 + 0x34u;                       /* 0x15481C lea 0x34(a4),a0 */
            r->a[0] = a0;
            wr32(m, a4 + 0x20u, a0);               /* 0x154820 */
            wr16(m, a4 + 0x44u, 0u);               /* 0x154824 clr.w */
        }
    }

    /* 0x154828 */
    push_long(m, r, 0x0015482Eu);                  /* jsr 0x14F2E0 */
    if (Ea_14F2E0(m, r) < 0)
        return -1;
    return Ea_003AAC(m, r);                        /* 0x15482E jmp 0x3AAC */
}
