/* ROM 0x0AFA34: flash/draw the "HURRY UP" warning overlay sprites for object A0 when state byte 0x3F == 5 and bit 0 of 0x41F841 is set. */
#include "pb_auto.h"

int Pb_0AFA34(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t entry_pc = r->pc;
    uint32_t a0 = r->a[0];
    uint32_t a2 = r->a[2];
    uint8_t ca;

    if (entry_pc == 0x000AFA52u) {
        goto L_0AFA52;
    }

    push_long(m, r, r->d[2]);                       /* 0x0AFA34 movem.l d2, -(a7) */

    if (rd8(m, a0 + 0x3Fu) == 5u                    /* 0x0AFA38..0x0AFA3E cmpi.b #$5, $3f(a0) ; bne.w $afb46 */
        && (rd8(m, 0x0041F841u) & 0x01u) != 0u) {   /* 0x0AFA42..0x0AFA4A btst.b #$0, $41f841.l ; beq.w $afb46 */
        /* 0x0AFA4E bra.w $afa88 */
        goto L_0AFA88;

L_0AFA52:
        /* Dead code (skipped by 0x0AFA4E bra.w $afa88); validated via PC=0x0AFA52 */
        for (;;) {
            uint32_t a1 = 0x000AFB4Cu;              /* 0x0AFA52 lea.l $afb4c.l, a1 */
            uint32_t d0 = (uint32_t)rd8(m, a0 + 0xC8u); /* 0x0AFA58 moveq #$0, d0 ; 0x0AFA5A move.b $c8(a0), d0 */
            uint8_t d1b = rd8(m, a1 + 1u + (uint32_t)((int32_t)(int16_t)d0 * 2)); /* 0x0AFA5E move.b $1(a1, d0.w * 2), d1 */
            uint8_t c9 = rd8(m, a0 + 0xC9u);        /* 0x0AFA62 cmp.b $c9(a0), d1 */

            r->a[1] = a1;
            r->d[0] = d0;
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
            if (d1b == c9 || d1b < c9) {            /* 0x0AFA66 beq.b $afa6a ; 0x0AFA68 bcc.b $afa76 */
                wr8(m, a0 + 0xC9u, 0u);             /* 0x0AFA6A clr.b $c9(a0) */
                wr8(m, a0 + 0xC8u, (uint8_t)(rd8(m, a0 + 0xC8u) + 1u)); /* 0x0AFA6E addi.b #$1, $c8(a0) */
                continue;                           /* 0x0AFA74 bra.b $afa52 */
            }
            wr8(m, a0 + 0xC9u, (uint8_t)(c9 + 1u)); /* 0x0AFA76 addi.b #$1, $c9(a0) */
            d1b = rd8(m, a1 + (uint32_t)((int32_t)(int16_t)d0 * 2)); /* 0x0AFA7C moveq #$0, d1 ; 0x0AFA7E move.b (a1, d0.w * 2), d1 */
            r->d[1] = (uint32_t)d1b;
            if (d1b != 0xFDu) {                     /* 0x0AFA82 cmpi.b #$fd, d1 ; 0x0AFA86 bne.b $afade */
                r->a[1] = 0x000AFB8Eu;              /* 0x0AFADE lea.l $afb8e.l, a1 */
                a2 = rd32(m, 0x000AFB8Eu + (uint32_t)((int32_t)(int16_t)(uint16_t)d1b * 4)); /* 0x0AFAE4 movea.l (a1, d1.w * 4), a2 */
                r->a[2] = a2;
                goto L_0AFAE8;
            }
            break;
        }

L_0AFA88:
        wr8(m, a0 + 0xC9u, 0u);                     /* 0x0AFA88 clr.b $c9(a0) */
        ca = (uint8_t)(rd8(m, a0 + 0xCAu) + 1u);    /* 0x0AFA8C addi.b #$1, $ca(a0) */
        wr8(m, a0 + 0xCAu, ca);

        if (ca >= 0x1Eu) {                          /* 0x0AFA92..0x0AFA98 */
            wr8(m, 0x0041F841u, (uint8_t)(rd8(m, 0x0041F841u) & ~0x01u)); /* 0x0AFA9A bclr.b #$0, $41f841.l */
            goto L_0AFB46;                          /* 0x0AFAA2 bra.w $afb46 */
        } else if ((ca & 0x01u) != 0u) {            /* 0x0AFAA6..0x0AFAAC btst.b #$0, $ca(a0) ; beq.w $afb46 */
            uint8_t lang = rd8(m, 0x0041F86Bu);
            uint16_t d0w, d1w, d4w;

            if (lang == 0u) {                       /* 0x0AFAB0 cmpi.b #$0, $41f86b.l ; 0x0AFAB8 bne.b $afac2 */
                a2 = 0x000AFE6Au;                   /* 0x0AFABA lea.l $afe6a.l, a2 */
                goto L_0AFAE8_set;                  /* 0x0AFAC0 bra.b $afae8 */
            } else if (lang == 1u) {                /* 0x0AFAC2 cmpi.b #$1, $41f86b.l ; 0x0AFACA bne.w $afad6 */
                a2 = 0x000AFE7Eu;                   /* 0x0AFACE lea.l $afe7e.l, a2 */
                goto L_0AFAE8_set;                  /* 0x0AFAD4 bra.b $afae8 */
            } else {
                a2 = 0x000AFE92u;                   /* 0x0AFAD6 lea.l $afe92.l, a2 */
                /* 0x0AFADC bra.b $afae8 */
            }
L_0AFAE8_set:
            r->a[2] = a2;

L_0AFAE8:
            d0w = 0x0018u;                          /* 0x0AFAE8 move.w #$18, d0 */
            d1w = 0x0028u;                          /* 0x0AFAFA move.w #$28, d1 */
            if (rd16(m, 0x0041F76Eu) == 1u) {       /* 0x0AFAEC..0x0AFAF4 */
                d0w = (uint16_t)(d0w + 0x0048u);    /* 0x0AFAF6 addi.w #$48, d0 */
            }

            d4w = rd16(m, a2);                      /* 0x0AFAFE move.w (a2)+, d4 */
            r->d[4] = set_word(r->d[4], d4w);
            a2 += 4u;                               /* 0x0AFB00 adda.l #$2, a2 */

            for (;;) {
                int rc;
                uint16_t sx, sy, d2w, d3w;
                uint32_t a1;

                r->d[0] = set_word(r->d[0], d0w);
                r->d[1] = set_word(r->d[1], d1w);
                r->a[7] -= 8u;                      /* 0x0AFB06 movem.l d0-d1, -(a7) */
                wr32(m, r->a[7] + 0u, r->d[0]);
                wr32(m, r->a[7] + 4u, r->d[1]);

                sx = (uint16_t)(d0w + rd16(m, a2) + rd16(m, 0x0041F784u)); /* 0x0AFB0A, 0x0AFB1A */
                a2 += 2u;
                sy = (uint16_t)(d1w + rd16(m, a2) + rd16(m, 0x0041F786u)); /* 0x0AFB0C, 0x0AFB20 */
                a2 += 2u;
                d2w = rd16(m, a2);                  /* 0x0AFB0E */
                a2 += 2u;
                d3w = rd16(m, a2);                  /* 0x0AFB10 */
                a2 += 2u;
                a1 = rd32(m, a2);                   /* 0x0AFB12 */
                a2 += 8u;                           /* 0x0AFB14 adda.l #$4, a2 */

                r->d[0] = set_word(r->d[0], sx);
                r->d[1] = set_word(r->d[1], sy);
                r->d[2] = set_word(r->d[2], d2w);
                r->d[3] = set_word(r->d[3], d3w);
                r->a[1] = a1;
                r->a[2] = a2;

                push_word(m, r, d3w);               /* 0x0AFB26 */
                push_word(m, r, d2w);               /* 0x0AFB28 */
                push_word(m, r, sy);                /* 0x0AFB2A */
                push_word(m, r, sx);                /* 0x0AFB2C */
                push_word(m, r, 0x0000u);           /* 0x0AFB2E */
                push_long(m, r, a1);                /* 0x0AFB32 */
                push_long(m, r, 0x000AFB3Au);       /* 0x0AFB34 jsr $2a70.l */
                if ((rc = Pb_002A70(m, r)) < 0) {
                    return rc;
                }
                r->a[7] += 14u;                     /* 0x0AFB3A lea.l $e(a7), a7 */

                r->d[0] = rd32(m, r->a[7] + 0u);    /* 0x0AFB3E movem.l (a7)+, d0-d1 */
                r->d[1] = rd32(m, r->a[7] + 4u);
                r->a[7] += 8u;
                d0w = (uint16_t)r->d[0];
                d1w = (uint16_t)r->d[1];

                if (d4w == 0u) {                    /* 0x0AFB42 dbra d4, $afb06 */
                    d4w = 0xFFFFu;
                    r->d[4] = set_word(r->d[4], d4w);
                    break;
                }
                d4w--;
                r->d[4] = set_word(r->d[4], d4w);
            }
        }
    }

L_0AFB46:
    if (entry_pc == 0x000AFA52u) {
        r->pc = 0x000AFB46u;
        return 0;
    }
    r->d[2] = rd32(m, sp - 4u);                     /* 0x0AFB46 movem.l (a7)+, d2 */
    r->a[7] = sp + 4u;                              /* 0x0AFB4A rts */
    return 0;
}
