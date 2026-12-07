/* ROM 0x00569E: ladder/edge probe. With w[A4+0xAC] armed it asks 0x004794 for
 * the map cell under the actor; when the cell exists, the actor is within two
 * pixels of A4+0x4A and the target column is within +-3 of A4+0x46, it moves
 * the actor and spawns the 0x37/0x38 step objects at A5-0x60C0.. through
 * 0x00393C, then re-arms the actor's 0x34 step block. If the latch
 * A5-0x60B6 is already set it only re-arms with the A5+0x4E1C handler.
 *
 *   00569E  tst.w $ac(a4) ; beq -> a0 = 0, rts
 *   0056A6  jsr 0x4794 ; tst.l a0 ; beq -> rts
 *   0056B0  d1 -= w[a4+0x4a] ; |d1| > 2 -> rts
 *   0056C2  d0 -= 0x10 ; d2 = d0 - w[a4+0x46] ; cmp2.w (-3..3) -> rts
 *   0056D6  w[a5-0x60b6] set -> 0x5748 ; else stage and spawn 0x37 then 0x38
 *   00572E  long(a4+0x1c) = long[a5+0x4e18] ; a0 = a4+0x34 -> long(a4+0x20)
 *   00573C  w(a4+0x44) = 0
 */
#include "ea_auto.h"

/* ROM 0x004794: walk the 0x10-byte cell list at long[A5-0x866] (negative first
 * word ends a run) to the entry whose masked +4 matches the masked A4+0x4A,
 * then to the entry whose +2 is within 32 of A4+0x46. Returns D0 = w(cell+2),
 * D1 = w(cell+4), A0 = cell when bit (w(cell+0xe)) of the A5-0x84E bitmap is
 * set, else D0 = w(A4+0x46), D1 = w(A4+0x4A), A0 = 0. */
static int s_4794(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], sp = r->a[7];
    uint32_t sv_d2 = r->d[2], sv_d3 = r->d[3], sv_d4 = r->d[4];
    uint32_t d0, d1, d2 = 0u, d3 = 0u, d4 = 0u, a0;

    d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);  /* 0x004798 */
    d1 = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x4Au);  /* 0x00479C */
    d2 = (uint16_t)d1;                                    /* 0x0047A0 */
    d2 &= 7u;                                             /* 0x0047A2 */
    if (d2 != 0u)                                         /* 0x0047A6 bne */
        goto fail;
    d1 = (uint16_t)d1 & 0xFFF0u;                          /* 0x0047AA */
    d2 = 0u;                                              /* 0x0047AE clr.w */
    a0 = rd32(m, a5 - 0x866u);                            /* 0x0047B0 */

walk:
    /* 0x0047B4 tst.w (a0) ; blt.b $47d6 */
    if ((int16_t)rd16(m, a0) < 0)
        goto neg_dir;
    d3 = rd16(m, a0 + 4u) & 0xFFF0u;                     /* 0x0047B8/0x0047BC */
    if ((uint16_t)d1 == (uint16_t)d3)                    /* 0x0047C0 beq */
        goto found;
    if ((int16_t)(uint16_t)d1 < (int16_t)(uint16_t)d3)   /* 0x0047C4 blt */
        goto neg_dir;
    if ((int16_t)(uint16_t)d2 < 0)                       /* 0x0047C6 blt.w */
        goto fail;
    d2 = 1u;                                             /* 0x0047CC */
    a0 += 0x10u;                                         /* 0x0047D0 */
    goto walk;

neg_dir:
    /* 0x0047D6 tst.w d2 ; bgt.w $4840 */
    if ((int16_t)(uint16_t)d2 > 0)
        goto fail;
    d2 = 0xFFFFu;                                        /* 0x0047DC */
    a0 -= 0x10u;                                         /* 0x0047E0 */
    goto walk;

found:
    d2 = 1u;                                             /* 0x0047E6 */
search:
    d3 = (uint16_t)d0;                                   /* 0x0047EA move.w d0,d3 */
    d3 -= rd16(m, a0 + 2u);                              /* 0x0047EC */
    /* 0x0047F0 cmp2.w (-32..32),d3 ; 0x0047F8 bcc.b $481e */
    {
        int16_t c = (int16_t)(uint16_t)d3;

        if (c >= -32 && c <= 32)
            goto at_481e;
    }
    d3 = 0x10u;                                          /* 0x0047FA */
    if ((int16_t)(uint16_t)d2 <= 0)                      /* 0x0047FE bgt */
        d3 = (uint16_t)(0u - (uint16_t)d3);              /* 0x004802 neg.w */
    a0 += (uint32_t)(int16_t)(uint16_t)d3;               /* 0x004804 adda.w */
    if ((int16_t)rd16(m, a0) < 0)                        /* 0x004806 blt */
        goto undo;
    d4 = (uint16_t)d1 & 0xFFF0u;                         /* 0x00480A/0x00480C */
    d3 = rd16(m, a0 + 4u) & 0xFFF0u;                     /* 0x004810/0x004814 */
    d4 -= d3;                                            /* 0x004818 */
    if ((uint16_t)d4 == 0u)                              /* 0x00481A beq */
        goto search;
undo:
    a0 -= (uint32_t)(int16_t)(uint16_t)d3;               /* 0x00481C suba.w */

at_481e:
    d0 = (uint32_t)rd16(m, a0 + 0x0Eu);                  /* 0x00481E/0x004820 */
    /* 0x004824 bftst -$84e(a5){D0:1}: bit at bit offset D0 from the MSB of the
     * byte at A5-0x84E, Z set when the bit is clear */
    {
        int32_t off = (int32_t)d0;
        uint32_t ea = a5 - 0x84Eu;
        uint32_t addr = ea + (uint32_t)(off >= 0 ? off / 8 : -((7 - off) / 8));
        unsigned o = ((uint32_t)off) % 8u;

        if (((rd8(m, addr) >> (7 - o)) & 1u) == 0u)      /* 0x00482A beq */
            goto fail;
    }
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a0 + 2u);          /* 0x00482C */
    d1 = (d1 & 0xFFFF0000u) | rd16(m, a0 + 4u);          /* 0x004830 */
    wr16(m, a4 + 0x5Cu, rd16(m, a0 + 0x0Au));            /* 0x004834 */
    goto out;

fail:
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x46u);       /* 0x004840 */
    d1 = (d1 & 0xFFFF0000u) | rd16(m, a4 + 0x4Au);       /* 0x004844 */
    a0 = 0u;                                             /* 0x004848 movea.w #0 */
out:
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = sv_d2;
    r->d[3] = sv_d3;
    r->d[4] = sv_d4;
    r->a[0] = a0;
    r->a[7] = sp + 4u;                                   /* 0x004850 rts */
    return 0;
}

int Ea_00569E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], sp = r->a[7];
    uint32_t d0, d1, d2;

    /* 0x00569E tst.w $ac(a4) ; beq.w $5742 */
    if (rd16(m, a4 + 0xACu) == 0u)
        goto ret0;

    push_long(m, r, 0x0056AAu);                          /* 0x0056A6 jsr $4794.w */
    (void)s_4794(m, r);
    if (r->a[0] == 0u)                                   /* 0x0056AA/0x0056AC */
        goto ret0;
    d0 = r->d[0];
    d1 = r->d[1];

    /* 0x0056B0 sub.w $4a(a4),d1 ; 0x0056B4 tst.w ; 0x0056B6 bge ; neg.w */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 - rd16(m, a4 + 0x4Au));
    if ((int16_t)(uint16_t)d1 < 0)
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)(0u - (uint16_t)d1);
    /* 0x0056BA cmpi.w #$2,d1 ; 0x0056BE bhi.w */
    if ((uint16_t)d1 > 2u)
        goto ret0;

    /* 0x0056C2 subi.w #$10,d0 ; 0x0056C6 move.w d0,d2 ;
     * 0x0056C8 sub.w $46(a4),d2 ; cmp2.w (-3..3),d2 ; bcs -> ret0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 0x10u);
    d2 = (uint16_t)d0;
    d2 = (uint16_t)(d2 - rd16(m, a4 + 0x46u));
    if ((int16_t)(uint16_t)d2 < -3 || (int16_t)(uint16_t)d2 > 3)
        goto ret0;

    /* 0x0056D6 tst.w -$60b6(a5) ; bne.b $5748 */
    if (rd16(m, a5 - 0x60B6u) != 0u) {
        /* 0x005748 bset.b #0,$ad(a4) */
        wr8(m, a4 + 0xADu, (uint8_t)(rd8(m, a4 + 0xADu) | 1u));
        wr32(m, a4 + 0x1Cu, rd32(m, a5 + 0x4E1Cu));      /* 0x00574E */
        r->a[0] = a4 + 0x34u;                            /* 0x005754 lea */
        wr32(m, a4 + 0x20u, r->a[0]);                    /* 0x005758 */
        wr16(m, a4 + 0x44u, 0u);                         /* 0x00575C */
        r->a[7] = sp + 4u;
        return 0;
    }

    wr16(m, a5 - 0x60B6u, 0xFFFFu);                      /* 0x0056DC */
    wr16(m, a4 + 0x46u, (uint16_t)d0);                   /* 0x0056E2 */

    /* 0x0056E6..0x005704: stage and spawn the 0x37 object */
    wr16(m, a5 - 0x60C0u, rd16(m, a4 + 0x5Cu));
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x46u);
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + 0x10u);
    wr16(m, a5 - 0x60C6u, (uint16_t)d0);
    wr16(m, a5 - 0x60C4u, rd16(m, a4 + 0x4Au));
    wr16(m, a5 - 0x60C2u, 0x0037u);
    push_long(m, r, 0x00570Au);
    if (Ea_00393C(m, r) != 0) return -1;                                     /* 0x005704 */

    /* 0x00570A..0x005728: stage and spawn the 0x38 object */
    wr16(m, a5 - 0x60C0u, rd16(m, a4 + 0x5Cu));
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x46u);
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + 0x10u);
    wr16(m, a5 - 0x60C6u, (uint16_t)d0);
    wr16(m, a5 - 0x60C4u, rd16(m, a4 + 0x4Au));
    wr16(m, a5 - 0x60C2u, 0x0038u);
    push_long(m, r, 0x00572Eu);
    if (Ea_00393C(m, r) != 0) return -1;                                     /* 0x005728 */

    /* 0x00572E..0x00573C: re-arm the actor's step block */
    wr32(m, a4 + 0x1Cu, rd32(m, a5 + 0x4E18u));
    r->a[0] = a4 + 0x34u;
    wr32(m, a4 + 0x20u, r->a[0]);
    wr16(m, a4 + 0x44u, 0u);
    r->a[7] = sp + 4u;                                   /* 0x005740 rts */
    return 0;

ret0:
    r->a[0] = 0u;                                        /* 0x005742 movea.w #0 */
    r->a[7] = sp + 4u;                                   /* 0x005746 rts */
    return 0;
}
