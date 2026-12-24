/* ROM 0x055A70: run P2-side victory/cutscene sequence (palette/layer setup, portrait fade, dialog, sound) across task frames. */
#include "kk_auto.h"

static int yield_055A70(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t resume)
{
    push_word(m, r, frames);
    push_long(m, r, resume);
    r->pc = 0x000A86u;
    return 0;
}

/* ROM 0x05EDCE: load the screen layout D0 (table 0x05E70E): the shared code is in kk_05DBD6.c */
static int sKk_05EDCE(const f3mem_t *m, f3regs_t *r)
{
    r->pc = 0x05EDCEu;
    return Kk_05DBD6(m, r);
}

/* ROM 0x0028A2: yield while fade/transition counter at A5-0x48E is non-zero. */
static int sKk_0028A2(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, r->a[5] - 0x48Eu) != 0u) {                         /* 0x0028A2..0x0028A6 tst.w -$48e(a5) ; bne.b $2898 */
        return yield_055A70(m, r, 0x0001u, 0x000028A0u);           /* 0x002898..0x00289C */
    }
    r->a[7] += 4u;                                                 /* 0x0028A8 rts */
    return 0;
}

int Kk_055A70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x055B02u: goto L_055B02;
    case 0x055A70u: goto L_055A70;
    case 0x055A88u: goto L_055A88;
    case 0x055A9Cu: goto L_055A9C;
    case 0x055AB8u: goto L_055AB8;
    case 0x055AC8u: goto L_055AC8;
    case 0x055AD8u: goto L_055AD8;
    case 0x055AF2u: goto L_055AF2;
    case 0x055B24u: goto L_055B24;
    case 0x055B44u: goto L_055B44;
    case 0x055B68u: goto L_055B68;
    case 0x055A7Cu: goto L_055A7C;
    case 0x055A94u: goto L_055A94;
    case 0x055AB0u: goto L_055AB0;
    case 0x055AC0u: goto L_055AC0;
    case 0x055B36u: goto L_055B36;
    case 0x055B76u: goto L_055B76;
    case 0x055B5Au: goto L_055B5A;
    default: return -1;
    }

L_055A70:
    r->a[7] += 2u;                                                 /* 0x055A70 addq.l #$2,a7 */
    r->a[0] = r->a[3];                                             /* 0x055A72 movea.l a3,a0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFFu;                     /* 0x055A74 move.b #$ff,d0 */
    push_long(m, r, 0x00055A7Cu);                                  /* 0x055A78 jsr $557da(pc) */
    if ((r->pc = 0x0557DAu, Kk_0557DA(m, r)) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
L_055A7C:
    push_long(m, r, 0x00055A80u);                                  /* 0x055A7C jsr $5581c(pc) */
    if (Kk_05581C(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    return yield_055A70(m, r, 0x0001u, 0x00055A88u);               /* 0x055A80..0x055A84 move.w #$1,-(a7) ; jsr $a86.w */

L_055A88:
    r->a[7] += 2u;                                                 /* 0x055A88 addq.l #$2,a7 */
    r->a[7] -= 20u;                                                /* 0x055A8A movem.l d0-d4,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    push_long(m, r, 0x00055A94u);                                  /* 0x055A8E jsr $553f6.l */
    if ((r->pc = 0x0553F6u, Kk_0553F6(m, r)) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
L_055A94:
    return yield_055A70(m, r, 0x0001u, 0x00055A9Cu);               /* 0x055A94..0x055A98 move.w #$1,-(a7) ; jsr $a86.w */

L_055A9C:
    r->a[7] += 2u;                                                 /* 0x055A9C addq.l #$2,a7 */
    r->d[0] = 0x8000004Cu;                                         /* 0x055A9E move.l #$8000004c,d0 */
    push_long(m, r, 0x00055AAAu);                                  /* 0x055AA4 jsr $5edce.l */
    if (sKk_05EDCE(m, r) < 0)
        return -1;
    push_long(m, r, 0x00055AB0u);                                  /* 0x055AAA jsr $553b6.l */
    if ((r->pc = 0x0553B6u, Kk_0553B6(m, r)) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
L_055AB0:
    return yield_055A70(m, r, 0x0001u, 0x00055AB8u);               /* 0x055AB0..0x055AB4 move.w #$1,-(a7) ; jsr $a86.w */

L_055AB8:
    r->a[7] += 2u;                                                 /* 0x055AB8 addq.l #$2,a7 */
    push_long(m, r, 0x00055AC0u);                                  /* 0x055ABA jsr $5540e.l */
    if ((r->pc = 0x05540Eu, Kk_05540E(m, r)) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
L_055AC0:
    return yield_055A70(m, r, 0x0002u, 0x00055AC8u);               /* 0x055AC0..0x055AC4 move.w #$2,-(a7) ; jsr $a86.w */

L_055AC8:
    r->a[7] += 2u;                                                 /* 0x055AC8 addq.l #$2,a7 */
    push_long(m, r, 0x00055AD0u);                                  /* 0x055ACA jsr $55444.l */
    if (Kk_055444(m, r) < 0)
        return -1;
    return yield_055A70(m, r, 0x0001u, 0x00055AD8u);               /* 0x055AD0..0x055AD4 */

L_055AD8:
    r->a[7] += 2u;                                                 /* 0x055AD8 addq.l #$2,a7 */
    r->d[0] = set_word(r->d[0], 0xFFFFu);                          /* 0x055ADA move.w #$ffff,d0 */
    push_long(m, r, r->d[0]);                                      /* 0x055ADE move.l d0,-(a7) */
    push_word(m, r, 0x003Du);                                      /* 0x055AE0 move.w #$3d,-(a7) */
    push_long(m, r, 0x00055AE8u);                                  /* 0x055AE4 jsr $c4c.w */
    if (Kk_000C4C(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                 /* 0x055AE8 addq.l #$6,a7 */
    return yield_055A70(m, r, 0x0001u, 0x00055AF2u);               /* 0x055AEA..0x055AEE */

L_055AF2:
    r->a[7] += 2u;                                                 /* 0x055AF2 addq.l #$2,a7 */
    r->a[0] = a5 + 0x31CCu;                                        /* 0x055AF4 lea.l $31cc(a5),a0 */
    r->a[1] = a5 + 0x33CCu;                                        /* 0x055AF8 lea.l $33cc(a5),a1 */
    push_long(m, r, 0x00055B02u);                                  /* 0x055AFC jsr $5622a.l */
    if (Kk_05622A(m, r) < 0)
        return -1;
L_055B02:
    r->a[0] = a5 + 0x6335u;                                        /* 0x055B02 lea.l $6335(a5),a0 */
    wr16(m, r->a[0] + 3u, (uint16_t)r->d[0]);                      /* 0x055B06 move.w d0,$3(a0) */
    r->d[0] = 0x04600010u;                                         /* 0x055B0A move.l #$4600010,d0 */
    push_long(m, r, 0x00055B16u);                                  /* 0x055B10 jsr $290a.l */
    if (Kk_00290A(m, r) < 0)
        return -1;
    r->d[7] &= 0xFFFFFF00u;                                        /* 0x055B16 clr.b d7 */
    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x055B18 movem.l (a7)+,d0-d4 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
L_055B1C:
    return yield_055A70(m, r, 0x0001u, 0x00055B24u);               /* 0x055B1C..0x055B20 */

L_055B24:
    r->a[7] += 2u;                                                 /* 0x055B24 addq.l #$2,a7 */
    if ((rd8(m, a5 + 0x6334u) & 1u) == 0u)                         /* 0x055B26..0x055B2C btst.b #$0,$6334(a5) ; beq.w $55b1c */
        goto L_055B1C;
    push_long(m, r, 0x00055B36u);                                  /* 0x055B30 jsr $28a2.l */
    if (sKk_0028A2(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
L_055B36:
    wr8(m, a5 + 0x6316u, (uint8_t)(rd8(m, a5 + 0x6316u) & ~0x04u));/* 0x055B36 bclr.b #$2,$6316(a5) */
    return yield_055A70(m, r, 0x0004u, 0x00055B44u);               /* 0x055B3C..0x055B40 move.w #$4,-(a7) ; jsr $a86.w */

L_055B44:
    r->a[7] += 2u;                                                 /* 0x055B44 addq.l #$2,a7 */
    push_long(m, r, 0x00055B4Cu);                                  /* 0x055B46 jsr $55b2.l */
    if (Kk_0055B2(m, r) < 0)
        return -1;
    r->a[0] = a5 + 0x6335u;                                        /* 0x055B4C lea.l $6335(a5),a0 */
L_055B50:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + 3u));            /* 0x055B50 move.w $3(a0),d0 */
    push_long(m, r, 0x00055B5Au);                                  /* 0x055B54 jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_055B5A:
    if ((r->d[0] & 0x8000u) != 0u)                               /* 0x055B5A..0x055B5C tst.w d0 ; bmi.w $55b76 */
        goto L_055B76;
    return yield_055A70(m, r, 0x0001u, 0x00055B68u);               /* 0x055B60..0x055B64 */

L_055B68:
    r->a[7] += 2u;                                                 /* 0x055B68 addq.l #$2,a7 */
    if ((rd8(m, a5 + 0x631Au) & 0x10u) != 0u)                    /* 0x055B6A..0x055B70 btst.b #$4,$631a(a5) ; bne.b $55b76 */
        goto L_055B76;
    goto L_055B50;                                                 /* 0x055B72 bra.w $55b50 */

L_055B76:
    push_long(m, r, 0x00055B7Au);                                  /* 0x055B76 jsr $55bde(pc) */
    if (Kk_055BDE(m, r) < 0) return -1;
    wr8(m, a5 + 0x6317u, (uint8_t)(rd8(m, a5 + 0x6317u) | 0x01u)); /* 0x055B7A bset.b #$0,$6317(a5) */
    r->pc = rd32(m, r->a[7]);                                      /* 0x055B80 rts */
    r->a[7] += 4u;
    return 0;
}
