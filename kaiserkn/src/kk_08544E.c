/* ROM 0x08544E: draw rotating/cycling background sprite frame from table 0x085694 via 0x003E3C and trigger periodic palette fades via 0x0028AA. */
#include "kk_auto.h"

/* The callee refused: the ROM writes an error code and hangs at 0x003E26 (D0 not a sprite code) or 0x003E30 (list full) */
static int sprite_error(const f3mem_t *m, f3regs_t *r)
{
    r->pc = (uint16_t)r->d[0] >= 0x1527u ? 0x003E1Eu : 0x003E28u;
    return Kk_003E1E(m, r);
}

/* ROM 0x0028AA: allocate palette fade task slot (returns 1 if Z=1 / allocated, 0 if full). */
static int sKk_0028AA_z(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t a1 = a5 - 0x1E30u;                                    /* 0x0028E2 lea.l -$1e30(a5),a1 */
    uint16_t cnt = 7u;                                             /* 0x0028E6 moveq #$7,d1 */
    int found = 0;

    r->a[7] = sp - 4u;                                             /* 0x0028AA move.l d1,-(a7) */
    wr32(m, r->a[7], r->d[1]);

    push_long(m, r, 0x000028AEu);                                  /* 0x0028AC bsr.b $28e2 */
    do {
        if (rd32(m, a1) == 0u) {                                   /* 0x0028E8 tst.l (a1) ; 0x0028EA beq.b $28f4 */
            found = 1;
            break;
        }
        a1 += 0x19Au;                                              /* 0x0028EC lea.l $19a(a1),a1 */
    } while (cnt-- != 0u);                                         /* 0x0028F0 dbra d1,$28e8 */
    r->a[1] = a1;
    r->d[1] = (found != 0) ? cnt : ((r->d[1] & 0xFFFF0000u) | cnt);
    r->a[7] += 4u;                                                 /* 0x0028F4 rts */

    if (found) {                                                   /* 0x0028AE bne.b $28dc */
        uint32_t d1_orig = rd32(m, r->a[7]);                       /* 0x0028B6 move.l (a7),d1 */
        wr32(m, a1, 0x00002992u);                                  /* 0x0028B0 move.l #$2992,(a1) */
        r->d[1] = d1_orig;
        wr32(m, a1 + 6u, r->d[0]);                                 /* 0x0028B8 movem.l d0-d1/a0,$6(a1) */
        wr32(m, a1 + 10u, d1_orig);
        wr32(m, a1 + 14u, r->a[0]);
        wr32(m, a1 + 0x12u, 0x00002E3Au);                          /* 0x0028BE move.l #$2e3a,$12(a1) */
        if ((int32_t)r->d[0] < 0) {                                /* 0x0028C6 tst.l d0 ; 0x0028C8 bpl.b $28d2 */
            wr32(m, a1 + 0x12u, 0x0000298Au);                      /* 0x0028CA move.l #$298a,$12(a1) */
        }
        push_long(m, r, 0x000028D4u);                              /* 0x0028D2 bsr.b $28f6 */
        uint16_t id = (uint16_t)(rd16(m, a5 - 0x0490u) + 1u);      /* 0x0028F6 addq.w #$1,-$490(a5) */
        if (id == 0u) {                                            /* 0x0028FA bne.b $2902 */
            id = 1u;                                               /* 0x0028FC move.w #$1,-$490(a5) */
        }
        wr16(m, a5 - 0x0490u, id);
        wr16(m, a1 + 4u, id);                                      /* 0x002902 move.w -$490(a5),$4(a1) */
        r->a[7] += 4u;                                             /* 0x002908 rts */
        r->a[1] += 4u;                                             /* 0x0028D4 addq.l #$4,a1 */
        wr16(m, a5 - 0x048Eu, (uint16_t)(rd16(m, a5 - 0x048Eu) + 1u)); /* 0x0028D6 addq.w #$1,-$48e(a5) */
        r->d[1] = 0u;                                              /* 0x0028DA moveq #$0,d1 */
    }

    r->d[1] = rd32(m, r->a[7]);                                    /* 0x0028DC movem.l (a7)+,d1 */
    r->a[7] = sp + 4u;                                             /* 0x0028E0 rts */
    return found;
}

/* DATA 0x0854B8-0x0854D7: table of 8 code pointers for the indirect jump (cases below) */
int Kk_08544E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];

    uint32_t d0 = (uint32_t)rd16(m, a2 + 0x0Cu);                   /* 0x08544E..0x085450 moveq #0,d0 / move.w $c(a2),d0 */
    d0 = (d0 & 0xFFFF0000u) | ((d0 & 0xFFFFu) >> 7);               /* 0x085454 lsr.w #$7,d0 */
    uint16_t rem = (uint16_t)(d0 % 6u);                            /* 0x085456 divu.w #$6,d0 / 0x08545A swap d0 */
    uint32_t a4 = rd32(m, 0x00085694u + (uint32_t)rem * 8u);       /* 0x08545C movea.l $236(a16,d0.w*8),a4 */
    uint16_t d7w = rd16(m, 0x00085698u + (uint32_t)rem * 8u);      /* 0x085462 move.w $234(a16,d0.w*8),d7 */
    uint16_t d6w = 0xFFFDu;                                        /* 0x08546C move.w #$fffd,d6 */
    uint16_t scroll_x = rd16(m, a5 - 0x7EC4u);
    uint16_t scroll_y = rd16(m, a5 - 0x7ECCu);

    if (r->pc == 0x085470u) {                                      /* entry of the bra.b at 0x08544C: A4, D0, D6 and D7 are ready */
        a4 = r->a[4];
        d6w = (uint16_t)r->d[6];
        d7w = (uint16_t)r->d[7];
    } else {
        r->d[0] = ((d0 / 6u) << 16) | 0x130Au;                         /* the swap left the quotient in the high word ; 0x085468 move.w #$130a,d0 */
        r->d[6] = set_word(r->d[6], d6w);
        r->a[4] = a4;
    }

    do {
        int32_t d2s = (int16_t)rd16(m, a4 + 0u);                   /* 0x085470 movem.w (a4)+,d2-d5 */
        int32_t d3s = (int16_t)rd16(m, a4 + 2u);
        int32_t d4s = (int16_t)rd16(m, a4 + 4u);
        int32_t d5s = (int16_t)rd16(m, a4 + 6u);
        a4 += 8u;
        uint16_t d2w = (uint16_t)((uint16_t)d2s - scroll_x);       /* 0x085474 sub.w -$7ec4(a5),d2 */
        uint16_t d3w = (uint16_t)((uint16_t)d3s - scroll_y);       /* 0x085478 sub.w -$7ecc(a5),d3 */
        r->d[2] = (uint32_t)(((uint32_t)d2s & 0xFFFF0000u) | d2w);
        r->d[3] = (uint32_t)(((uint32_t)d3s & 0xFFFF0000u) | d3w);
        r->d[4] = (uint32_t)d4s;
        r->d[5] = (uint32_t)d5s;
        r->a[4] = a4;
        if (d2w < 0x0140u && d3w < 0x0100u) {                      /* 0x08547C..0x085486 */
            uint32_t d4 = r->d[4];
            d4 = (d4 >> 16) | (d4 << 16);                          /* 0x085488 swap d4 */
            d4 = set_word(d4, d6w);                                /* 0x08548A move.w d6,d4 */
            r->d[4] = d4;
            r->d[7] = set_word(r->d[7], d7w);
            push_long(m, r, 0x00085492u);                          /* 0x08548C jsr $3e3c.l */
            if (Kk_003E3C(m, r) < 0) return sprite_error(m, r);
        }
        d7w = (uint16_t)(d7w - 1u);                                /* 0x085492 dbra d7,$85470 */
    } while (d7w != 0xFFFFu);
    r->d[7] = set_word(r->d[7], d7w);

    if (rd8(m, a5 + 0x5796u) != 0u) {                              /* 0x085496..0x08549A */
        r->pc = rd32(m, r->a[7]);
        r->a[7] += 4u;                                             /* 0x08549C rts */
        return 0;
    }

    uint16_t c = rd16(m, a2 + 0x0Cu);                              /* 0x08549E move.w $c(a2),d0 */
    r->d[0] = set_word(r->d[0], c);
    r->d[1] = set_word(r->d[1], (uint16_t)(c & 0x001Fu));          /* 0x0854A2..0x0854A4 */
    if ((c & 0x001Fu) == 0u) {                                     /* 0x0854A8 bne.w $85576 */
        uint16_t sel = (uint16_t)(((int16_t)c >> 5) & 7);          /* 0x0854AC..0x0854AE */
        r->d[0] = set_word(r->d[0], sel);
        uint32_t tgt = rd32(m, 0x000854B8u + (uint32_t)sel * 4u);  /* 0x0854B2 jmp ([$854b8,pc,d0.w*4]) */
        switch (tgt) {
        case 0x000854D8u:
            r->a[0] = 0x00085972u;                                 /* 0x0854D8 */
            r->d[0] = 0x12700002u;                                 /* 0x0854DE */
            r->d[1] = 0x20080010u;                                 /* 0x0854E4 */
            push_long(m, r, 0x000854F0u);                          /* 0x0854EA jsr $28aa.l */
            if (!sKk_0028AA_z(m, r)) {                             /* 0x0854F0 beq.b $854f8 */
                wr16(m, a2 + 0x0Cu, (uint16_t)(rd16(m, a2 + 0x0Cu) - 1u)); /* 0x0854F2 subq.w #$1,$c(a2) ; 0x0854F6 bra.b $85576 */
                break;
            }
            r->a[0] = 0x0008596Cu;                                 /* 0x0854F8 */
            r->d[0] = 0x12900002u;                                 /* 0x0854FE */
            r->d[1] = 0x40040010u;                                 /* 0x085504 */
            push_long(m, r, 0x00085510u);                          /* 0x08550A jsr $28aa.l */
            if (!sKk_0028AA_z(m, r)) {                             /* 0x085510 beq.b $85516 */
                wr16(m, a2 + 0x0Cu, (uint16_t)(rd16(m, a2 + 0x0Cu) - 1u)); /* 0x085512 subq.w #$1,$c(a2) */
            }
            break;                                                 /* 0x085516 bra.b $85576 */
        case 0x00085518u:
            r->a[0] = 0x00085978u;                                 /* 0x085518 */
            r->d[0] = 0x12700002u;                                 /* 0x08551E */
            r->d[1] = 0x20080010u;                                 /* 0x085524 */
            push_long(m, r, 0x00085530u);                          /* 0x08552A jsr $28aa.l */
            if (!sKk_0028AA_z(m, r)) {                             /* 0x085530 beq.b $85536 */
                wr16(m, a2 + 0x0Cu, (uint16_t)(rd16(m, a2 + 0x0Cu) - 1u)); /* 0x085532 */
            }
            break;
        case 0x00085538u:
            r->a[0] = 0x00085978u;                                 /* 0x085538 */
            r->d[0] = 0x12900002u;                                 /* 0x08553E */
            r->d[1] = 0x40040010u;                                 /* 0x085544 */
            push_long(m, r, 0x00085550u);                          /* 0x08554A jsr $28aa.l */
            if (!sKk_0028AA_z(m, r)) {                             /* 0x085550 beq.b $85556 */
                wr16(m, a2 + 0x0Cu, (uint16_t)(rd16(m, a2 + 0x0Cu) - 1u)); /* 0x085552 */
            }
            break;
        case 0x00085558u:
            r->a[0] = 0x00085972u;                                 /* 0x085558 */
            r->d[0] = 0x12700002u;                                 /* 0x08555E */
            r->d[1] = 0x20080010u;                                 /* 0x085564 */
            push_long(m, r, 0x00085570u);                          /* 0x08556A jsr $28aa.l */
            if (!sKk_0028AA_z(m, r)) {                             /* 0x085570 beq.b $85576 */
                wr16(m, a2 + 0x0Cu, (uint16_t)(rd16(m, a2 + 0x0Cu) - 1u)); /* 0x085572 */
            }
            break;
        default:
            break;
        }
    }

    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;                                                 /* 0x085576 rts */
    return 0;
}
