/* ROM 0x08544E: draw rotating/cycling background sprite frame from table 0x085694 via 0x003E3C and trigger periodic palette fades via 0x0028AA. */
#include "kk_auto.h"

/* The callee refused: the ROM writes an error code and hangs at 0x003E26 (D0 not a sprite code) or 0x003E30 (list full) */
static int sprite_error(const f3mem_t *m, f3regs_t *r)
{
    r->pc = (uint16_t)r->d[0] >= 0x1527u ? 0x003E1Eu : 0x003E28u;
    return Kk_003E1E(m, r);
}

/* ROM 0x0028AA: allocate a palette fade slot; 1 = found (Z set by 0x0028DA). When all 8 slots are taken A1 is left behind the last one (0x0028EC). */
static int sKk_0028AA_z(const f3mem_t *m, f3regs_t *r)
{
    Kk_0028AA(m, r);
    return r->a[1] != r->a[5] - 0x1E30u + 8u * 0x19Au;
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
