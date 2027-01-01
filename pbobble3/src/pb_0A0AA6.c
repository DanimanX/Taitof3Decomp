/* ROM 0x0A0AA6: debug/stage-select menu input handlers (0x0A0AA6..0x0A0C58) and per-frame tick (0x0A0C5A..0x0A0C94). */
#include "pb_auto.h"

int Pb_0A0AA6(const f3mem_t *m, f3regs_t *r)
{
    uint16_t v;
    int rc;

    switch (r->pc) {
    case 0x000A0AA6u:
        goto L_0A0AA6;
    case 0x000A0B50u:
        goto L_0A0B50;
    case 0x000A0BBEu:
        goto L_0A0BBE;
    case 0x000A0BFEu:
        goto L_0A0BFE;
    case 0x000A0C5Au:
        goto L_0A0C5A;
    default:
        break;
    }

L_0A0AA6:
    /* Stage select (menu row 2): adjust 0x41F81A on left/right input */
    if ((rd8(m, 0x00407955u) & 0x08u) != 0u) {      /* 0x0A0AA6..0x0A0AAE btst.b #$3, $407955.l ; bne.b $a0ad2 */
        goto L_0A0AD2;
    }
    if ((rd8(m, 0x00407959u) & 0x08u) != 0u) {      /* 0x0A0AB0..0x0A0AB8 btst.b #$3, $407959.l ; bne.b $a0ad2 */
        goto L_0A0AD2;
    }
    if ((rd8(m, 0x00407955u) & 0x04u) != 0u) {      /* 0x0A0ABA..0x0A0AC2 btst.b #$2, $407955.l ; bne.b $a0b3c */
        goto L_0A0B3C;
    }
    if ((rd8(m, 0x00407959u) & 0x04u) != 0u) {      /* 0x0A0AC4..0x0A0ACC btst.b #$2, $407959.l ; bne.b $a0b3c */
        goto L_0A0B3C;
    }
    r->pc = 0x000A0820u;                            /* 0x0A0ACE bra.w $a0820 */
    return 0;

L_0A0AD2:
    wr16(m, 0x0041F81Au, (uint16_t)(rd16(m, 0x0041F81Au) + 1u)); /* 0x0A0AD2 addi.w #$1, $41f81a.l */
    if (rd16(m, 0x0041F81Au) >= 5u) {               /* 0x0A0ADA..0x0A0AE2 cmpi.w #$5, $41f81a.l ; bcs.b $a0aea */
        wr16(m, 0x0041F81Au, 0u);                   /* 0x0A0AE4 clr.w $41f81a.l */
    }

L_0A0AEA:
    if (rd16(m, 0x0041F820u) != 1u) {               /* 0x0A0AEA..0x0A0AF2 cmpi.w #$1, $41f820.l ; bne.b $a0b2e */
        goto L_0A0B2E;
    }
    if (rd8(m, 0x0040AFD0u) != 0u) {                /* 0x0A0AF4..0x0A0AFA tst.b $40afd0.l ; bne.b $a0b2e */
        goto L_0A0B2E;
    }
    v = rd16(m, 0x0041F818u);
    if (v == 0x0001u) {                             /* 0x0A0AFC..0x0A0B04 cmpi.w #$1, $41f818.l ; beq.b $a0b32 */
        goto L_0A0B32;
    }
    if (v == 0x0003u) {                             /* 0x0A0B06..0x0A0B0E cmpi.w #$3, $41f818.l ; beq.b $a0b32 */
        goto L_0A0B32;
    }
    if (v == 0x0008u) {                             /* 0x0A0B10..0x0A0B18 cmpi.w #$8, $41f818.l ; beq.b $a0b32 */
        goto L_0A0B32;
    }
    if (v == 0x000Au) {                             /* 0x0A0B1A..0x0A0B22 cmpi.w #$a, $41f818.l ; beq.b $a0b32 */
        goto L_0A0B32;
    }
    if (v == 0x000Cu) {                             /* 0x0A0B24..0x0A0B2C cmpi.w #$c, $41f818.l ; beq.b $a0b32 */
        goto L_0A0B32;
    }

L_0A0B2E:
    r->pc = 0x000A0820u;                            /* 0x0A0B2E bra.w $a0820 */
    return 0;

L_0A0B32:
    wr16(m, 0x0041F81Au, 0u);                       /* 0x0A0B32 clr.w $41f81a.l */
    r->pc = 0x000A0820u;                            /* 0x0A0B38 bra.w $a0820 */
    return 0;

L_0A0B3C:
    v = rd16(m, 0x0041F81Au);                       /* 0x0A0B3C subi.w #$1, $41f81a.l */
    wr16(m, 0x0041F81Au, (uint16_t)(v - 1u));
    if (v >= 1u) {                                  /* 0x0A0B44 bcc.b $a0aea */
        goto L_0A0AEA;
    }
    wr16(m, 0x0041F81Au, 4u);                       /* 0x0A0B46 move.w #$4, $41f81a.l */
    goto L_0A0AEA;                                  /* 0x0A0B4E bra.b $a0aea */

L_0A0B50:
    /* Character select (menu row 1): adjust 0x41F818 when 0x41F820 != 0 */
    if (rd16(m, 0x0041F820u) == 0u) {               /* 0x0A0B50..0x0A0B56 tst.w $41f820.l ; beq.w $a0bb6 */
        goto L_0A0BB6;
    }
    if ((rd8(m, 0x00407955u) & 0x08u) != 0u) {      /* 0x0A0B5A..0x0A0B62 btst.b #$3, $407955.l ; bne.b $a0b86 */
        goto L_0A0B86;
    }
    if ((rd8(m, 0x00407959u) & 0x08u) != 0u) {      /* 0x0A0B64..0x0A0B6C btst.b #$3, $407959.l ; bne.b $a0b86 */
        goto L_0A0B86;
    }
    if ((rd8(m, 0x00407955u) & 0x04u) != 0u) {      /* 0x0A0B6E..0x0A0B76 btst.b #$2, $407955.l ; bne.b $a0ba2 */
        goto L_0A0BA2;
    }
    if ((rd8(m, 0x00407959u) & 0x04u) != 0u) {      /* 0x0A0B78..0x0A0B80 btst.b #$2, $407959.l ; bne.b $a0ba2 */
        goto L_0A0BA2;
    }
    goto L_0A0B9E;                                  /* 0x0A0B82 bra.w $a0b9e */

L_0A0B86:
    wr16(m, 0x0041F818u, (uint16_t)(rd16(m, 0x0041F818u) + 1u)); /* 0x0A0B86 addi.w #$1, $41f818.l */
    if (rd16(m, 0x0041F818u) >= 0x001Cu) {          /* 0x0A0B8E..0x0A0B96 cmpi.w #$1c, $41f818.l ; bcs.b $a0b9e */
        wr16(m, 0x0041F818u, 0u);                   /* 0x0A0B98 clr.w $41f818.l */
    }

L_0A0B9E:
    r->pc = 0x000A0820u;                            /* 0x0A0B9E bra.w $a0820 */
    return 0;

L_0A0BA2:
    v = rd16(m, 0x0041F818u);                       /* 0x0A0BA2 subi.w #$1, $41f818.l */
    wr16(m, 0x0041F818u, (uint16_t)(v - 1u));
    if (v >= 1u) {                                  /* 0x0A0BAA bcc.b $a0b9e */
        goto L_0A0B9E;
    }
    wr16(m, 0x0041F818u, 0x001Bu);                  /* 0x0A0BAC move.w #$1b, $41f818.l */
    goto L_0A0B9E;                                  /* 0x0A0BB4 bra.b $a0b9e */

L_0A0BB6:
    wr16(m, 0x0041F818u, 0u);                       /* 0x0A0BB6 clr.w $41f818.l */
    goto L_0A0B9E;                                  /* 0x0A0BBC bra.b $a0b9e */

L_0A0BBE:
    /* URA switch (menu row 0): toggle 0x41F87B bit 0 on left/right input */
    if ((rd8(m, 0x00407955u) & 0x08u) != 0u) {      /* 0x0A0BBE..0x0A0BC6 btst.b #$3, $407955.l ; bne.b $a0bea */
        goto L_0A0BEA;
    }
    if ((rd8(m, 0x00407959u) & 0x08u) != 0u) {      /* 0x0A0BC8..0x0A0BD0 btst.b #$3, $407959.l ; bne.b $a0bea */
        goto L_0A0BEA;
    }
    if ((rd8(m, 0x00407955u) & 0x04u) != 0u) {      /* 0x0A0BD2..0x0A0BDA btst.b #$2, $407955.l ; bne.b $a0bea */
        goto L_0A0BEA;
    }
    if ((rd8(m, 0x00407959u) & 0x04u) != 0u) {      /* 0x0A0BDC..0x0A0BE4 btst.b #$2, $407959.l ; bne.b $a0bea */
        goto L_0A0BEA;
    }
    goto L_0A0BFA;                                  /* 0x0A0BE6 bra.w $a0bfa */

L_0A0BEA:
    wr8(m, 0x0041F87Bu, (uint8_t)(rd8(m, 0x0041F87Bu) + 1u)); /* 0x0A0BEA addi.b #$1, $41f87b.l */
    wr8(m, 0x0041F87Bu, (uint8_t)(rd8(m, 0x0041F87Bu) & 1u)); /* 0x0A0BF2 andi.b #$1, $41f87b.l */

L_0A0BFA:
    r->pc = 0x000A0820u;                            /* 0x0A0BFA bra.w $a0820 */
    return 0;

L_0A0BFE:
    /* Game level (menu row 3): adjust 0x41F820 mod 3 on left/right input */
    if ((rd8(m, 0x00407955u) & 0x08u) != 0u) {      /* 0x0A0BFE..0x0A0C06 btst.b #$3, $407955.l ; bne.b $a0c2a */
        goto L_0A0C2A;
    }
    if ((rd8(m, 0x00407959u) & 0x08u) != 0u) {      /* 0x0A0C08..0x0A0C10 btst.b #$3, $407959.l ; bne.b $a0c2a */
        goto L_0A0C2A;
    }
    if ((rd8(m, 0x00407955u) & 0x04u) != 0u) {      /* 0x0A0C12..0x0A0C1A btst.b #$2, $407955.l ; bne.b $a0c46 */
        goto L_0A0C46;
    }
    if ((rd8(m, 0x00407959u) & 0x04u) != 0u) {      /* 0x0A0C1C..0x0A0C24 btst.b #$2, $407959.l ; bne.b $a0c46 */
        goto L_0A0C46;
    }
    goto L_0A0C42;                                  /* 0x0A0C26 bra.w $a0c42 */

L_0A0C2A:
    wr16(m, 0x0041F820u, (uint16_t)(rd16(m, 0x0041F820u) + 1u)); /* 0x0A0C2A addi.w #$1, $41f820.l */
    if (rd16(m, 0x0041F820u) >= 3u) {               /* 0x0A0C32..0x0A0C3A cmpi.w #$3, $41f820.l ; bcs.b $a0c42 */
        wr16(m, 0x0041F820u, 0u);                   /* 0x0A0C3C clr.w $41f820.l */
    }

L_0A0C42:
    r->pc = 0x000A0820u;                            /* 0x0A0C42 bra.w $a0820 */
    return 0;

L_0A0C46:
    v = rd16(m, 0x0041F820u);                       /* 0x0A0C46 subi.w #$1, $41f820.l */
    wr16(m, 0x0041F820u, (uint16_t)(v - 1u));
    if (v >= 1u) {                                  /* 0x0A0C4E bcc.b $a0c42 */
        goto L_0A0C42;
    }
    wr16(m, 0x0041F820u, 2u);                       /* 0x0A0C50 move.w #$2, $41f820.l */
    goto L_0A0C42;                                  /* 0x0A0C58 bra.b $a0c42 */

L_0A0C5A:
    /* Per-frame tick tail from $a09e6: run player/playfield update pipeline and continue at $a1000 */
    push_long(m, r, 0x000A0C60u);                   /* 0x0A0C5A jsr $a81dc.l */
    if (rd8(m, 0x0041F85Eu) == 1u) {
        rc = Pb_0A81E8(m, r);
    } else {
        rc = Pb_0A829E(m, r);
    }
    if (rc < 0) return rc;

    push_long(m, r, 0x000A0C66u);                   /* 0x0A0C60 jsr $afea6.l */
    if ((rc = Pb_0AFEA6(m, r)) < 0) return rc;

    push_long(m, r, 0x000A0C6Cu);                   /* 0x0A0C66 jsr $b2362.l */
    if ((rc = Pb_0B2362(m, r)) < 0) return rc;

    push_long(m, r, 0x000A0C72u);                   /* 0x0A0C6C jsr $b06ae.l */
    if ((rc = Pb_0B06AE(m, r)) < 0) return rc;

    push_long(m, r, r->a[1]);                       /* 0x0A0C72 movem.l a1, -(a7) */
    r->a[1] = r->a[0];                              /* 0x0A0C76 movea.l a0, a1 */
    push_long(m, r, 0x000A0C7Eu);                   /* 0x0A0C78 jsr $a8730.l */
    if ((rc = Pb_0A8730(m, r)) < 0) return rc;
    r->a[1] = rd32(m, r->a[7]);                     /* 0x0A0C7E movem.l (a7)+, a1 */
    r->a[7] += 4u;

    push_long(m, r, 0x000A0C88u);                   /* 0x0A0C82 jsr $a8f18.l */
    if ((rc = Pb_0A8F18(m, r)) < 0) return rc;

    push_long(m, r, 0x000A0C8Eu);                   /* 0x0A0C88 jsr $b462e.l */
    if ((rc = Pb_0B462E(m, r)) < 0) return rc;

    push_long(m, r, 0x000A0C94u);                   /* 0x0A0C8E jsr $a1018.l */
    if ((rc = Pb_0A1018(m, r)) < 0) return rc;

    r->pc = 0x000A1000u;                            /* 0x0A0C94 bra.w $a1000 */
    return 0;
}
