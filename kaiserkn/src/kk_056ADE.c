/* ROM 0x056ADE: fade-in, wait, and fade-out task for sprite 0x144F via Kk_056A88, yielding each frame via 0x000A86. */
#include "kk_auto.h"

int Kk_056ADE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x056ADEu: goto L_056ADE;
    case 0x056B0Eu: goto L_056B0E;
    case 0x056B26u: goto L_056B26;
    case 0x056B52u: goto L_056B52;
    case 0x056B80u: goto L_056B80;
    case 0x056BF6u: goto L_056BF6;
    default: return -1;
    }

L_056ADE:
    wr8(m, a5 + 0x631Au, (uint8_t)(rd8(m, a5 + 0x631Au) & ~0x08u)); /* 0x056ADE bclr.b #$3, $631a(a5) */
    wr32(m, a5 + 0x6320u, 0u);                                     /* 0x056AE4 move.l #$0, $6320(a5) */
    r->d[4] = 0x00FF0000u;                                         /* 0x056AEC move.l #$ff0000, d4 */
    goto L_056AF2;

L_056B0E:
    r->a[7] += 2u;                                                 /* 0x056B0E addq.l #$2, a7 */
L_056AF2:
    push_long(m, r, 0x00056AF6u);                                  /* 0x056AF2 jsr $56a88(pc) */
    if (Kk_056A88(m, r) < 0) {
        return -1;
    }
    r->d[7] = set_word(r->d[7], 0x0007u);                          /* 0x056AF6 move.w #$7, d7 */
    for (;;) {
        r->d[4] -= 0x00010000u;                                    /* 0x056AFA subi.l #$10000, d4 */
        if (r->d[4] == 0u) {                                       /* 0x056B00 beq.b $56b14 */
            goto L_056B14;
        }
        uint16_t cnt = (uint16_t)r->d[7];
        r->d[7] = set_word(r->d[7], (uint16_t)(cnt - 1u));         /* 0x056B02 dbra d7, $56afa */
        if (cnt == 0u) {
            break;
        }
    }
    push_word(m, r, 1u);                                           /* 0x056B06 move.w #$1, -(a7) */
    push_long(m, r, 0x00056B0Eu);                                  /* 0x056B0A jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_056B14:
    /* 0x056B14 (no capture reaches it yet, not counted) */
    wr8(m, a5 + 0x631Au, (uint8_t)(rd8(m, a5 + 0x631Au) | 0x08u)); /* 0x056B14 bset.b #$3, $631a(a5) */
L_056B1A:
    push_long(m, r, 0x00056B1Eu);                                  /* 0x056B1A jsr $56a88(pc) */
    if (Kk_056A88(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 1u);                                           /* 0x056B1E move.w #$1, -(a7) */
    push_long(m, r, 0x00056B26u);                                  /* 0x056B22 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_056B26:
    /* 0x056B26 (no capture reaches it yet, not counted) */
    r->a[7] += 2u;                                                 /* 0x056B26 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x6316u) & 0x40u) == 0u) {                    /* 0x056B28..0x056B2E btst.b #$6, $6316(a5) ; bne.w $56b36 */
        goto L_056B1A;                                             /* 0x056B32 bra.w $56b1a */
    }
    r->d[0] = set_word(r->d[0], 0x0007u);                          /* 0x056B36 move.w #$7, d0 */
    goto L_056B3A;

L_056B52:
    /* 0x056B52 (no capture reaches it yet, not counted) */
    r->a[7] += 2u;                                                 /* 0x056B52 addq.l #$2, a7 */
    {
        uint16_t cnt = (uint16_t)r->d[0];
        r->d[0] = set_word(r->d[0], (uint16_t)(cnt - 1u));         /* 0x056B54 dbra d0, $56b3a */
        if (cnt == 0u) {
            goto L_056B58;
        }
    }
L_056B3A:
    r->d[4] = 0u;                                                  /* 0x056B3A moveq #$0, d4 */
    push_long(m, r, 0x00056B40u);                                  /* 0x056B3C jsr $56a88(pc) */
    if (Kk_056A88(m, r) < 0) {
        return -1;
    }
    if ((rd8(m, a5 + 0x6316u) & 0x20u) != 0u) {                    /* 0x056B40..0x056B46 btst.b #$5, $6316(a5) ; bne.w $56bfc */
        goto L_056BFC;
    }
    push_word(m, r, 1u);                                           /* 0x056B4A move.w #$1, -(a7) */
    push_long(m, r, 0x00056B52u);                                  /* 0x056B4E jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_056B58:
    /* 0x056B58 (no capture reaches it yet, not counted) */
    if (rd16(m, a5 + 0x6320u) == 0x00FFu) {                        /* 0x056B58..0x056B5E cmpi.w #$ff, $6320(a5) ; beq.w $56bfc */
        goto L_056BFC;
    }
    wr32(m, a5 + 0x6320u, rd32(m, a5 + 0x6320u) + 0x00004000u);    /* 0x056B62 addi.l #$4000, $6320(a5) */
    r->d[4] = rd32(m, a5 + 0x6320u) & 0x00FE0000u;                 /* 0x056B6A..0x056B6E */
    push_long(m, r, 0x00056B78u);                                  /* 0x056B74 jsr $56a88(pc) */
    if (Kk_056A88(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 1u);                                           /* 0x056B78 move.w #$1, -(a7) */
    push_long(m, r, 0x00056B80u);                                  /* 0x056B7C jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_056B80:
    /* 0x056B80 (no capture reaches it yet, not counted) */
    r->a[7] += 2u;                                                 /* 0x056B80 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x6316u) & 0x20u) != 0u) {                    /* 0x056B82..0x056B88 btst.b #$5, $6316(a5) ; bne.w $56bfc */
        goto L_056BFC;
    }
    if ((rd8(m, a5 + 0x6318u) & 0x80u) == 0u) {                    /* 0x056B8C..0x056B92 btst.b #$7, $6318(a5) ; bne.w $56b9a */
        goto L_056B58;                                             /* 0x056B96 bra.w $56b58 */
    }
    goto L_056B9A;

L_056BF6:
    /* 0x056BF6 (no capture reaches it yet, not counted) */
    r->a[7] += 2u;                                                 /* 0x056BF6 addq.l #$2, a7 */
L_056B9A:
    if (rd16(m, a5 + 0x6320u) == 0x00FFu) {                        /* 0x056B9A..0x056BA0 cmpi.w #$ff, $6320(a5) ; beq.w $56bfc */
        goto L_056BFC;
    }
    wr32(m, a5 + 0x6320u, rd32(m, a5 + 0x6320u) + 0x00008000u);    /* 0x056BA4 addi.l #$8000, $6320(a5) */
    if ((rd8(m, a5 + 0x631Au) & 0x01u) != 0u ||                    /* 0x056BAC..0x056BB2 btst.b #$0, $631a(a5) ; bne.b $56bbc */
        (rd8(m, a5 + 0x631Au) & 0x02u) != 0u) {                    /* 0x056BB4..0x056BBA btst.b #$1, $631a(a5) ; beq.b $56bd6 */
        wr32(m, a5 + 0x6320u, rd32(m, a5 + 0x6320u) + 0x00008000u); /* 0x056BBC addi.l #$8000, $6320(a5) */
        if (rd16(m, a5 + 0x6320u) == 0x00FFu) {                    /* 0x056BC4..0x056BCA cmpi.w #$ff, $6320(a5) ; beq.w $56bfc */
            goto L_056BFC;
        }
        wr32(m, a5 + 0x6320u, rd32(m, a5 + 0x6320u) + 0x00010000u); /* 0x056BCE addi.l #$10000, $6320(a5) */
    }
    if (rd16(m, a5 + 0x6320u) == 0x00FFu) {                        /* 0x056BD6..0x056BDC cmpi.w #$ff, $6320(a5) ; beq.w $56bfc */
        goto L_056BFC;
    }
    r->d[4] = rd32(m, a5 + 0x6320u) & 0x00FE0000u;                 /* 0x056BE0..0x056BE4 */
    push_long(m, r, 0x00056BEEu);                                  /* 0x056BEA jsr $56a88(pc) */
    if (Kk_056A88(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 1u);                                           /* 0x056BEE move.w #$1, -(a7) */
    push_long(m, r, 0x00056BF6u);                                  /* 0x056BF2 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_056BFC:
    /* 0x056BFC jsr $cfe.w (no capture reaches it yet, not counted; callee not in kk_auto.h) */
    return -1;
}
