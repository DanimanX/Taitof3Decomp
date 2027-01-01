/* ROM 0x0AA256: draw continue-screen character portrait (Pb_0AA4E8 / 0AA226) and continue countdown overlay (exits at 0AA00C). */
#include "pb_auto.h"

/* ROM 0x0AA390: draw player character sprites from 0x0AA640 or 0x0AA718 via 0x0AA3BA..0x0AA4E6. */
static int sub_0AA390(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a2;
    uint32_t d0;
    uint16_t d0w, d3w, d4w, d5w;
    int rc;

    if (rd16(m, 0x0041F76Cu) != 2u && rd8(m, 0x0041F875u) != 0u) { /* 0x0AA390..0x0AA3A2 */
        a2 = 0x000AA718u;                           /* 0x0AA3A4 (no capture reaches it yet, not counted) */
    } else {
        a2 = 0x000AA640u;                           /* 0x0AA3AC */
    }
    r->a[2] = a2;

    d0 = (uint32_t)rd8(m, r->a[0] + 0x3Fu);         /* 0x0AA3BA..0x0AA3BC */
    r->d[0] = d0;
    if ((uint8_t)d0 >= 8u) {                        /* 0x0AA3C0..0x0AA3C4 (no capture reaches it yet, not counted) */
        r->a[7] = sp + 4u;                          /* 0x0AA4E6 rts */
        return 0;
    }

    a2 = rd32(m, a2 + (uint32_t)((int32_t)(int16_t)d0 * 4)); /* 0x0AA3C8 */
    r->a[2] = a2;

    if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {      /* 0x0AA3CC..0x0AA3D4 */
        d0w = rd16(m, a2);                          /* 0x0AA3D6 */
        r->d[0] = set_word(r->d[0], d0w);
        if ((int16_t)d0w < 0) {                     /* 0x0AA3D8 (no capture reaches it yet, not counted) */
            r->a[7] = sp + 4u;
            return 0;
        }
        d3w = rd16(m, a2 + 2u);                     /* 0x0AA3DC */
        d4w = 0u;                                   /* 0x0AA3E0 */
    } else {
        d0w = rd16(m, a2);                          /* 0x0AA3E8 */
        r->d[0] = set_word(r->d[0], d0w);
        if ((int16_t)d0w < 0) {                     /* 0x0AA3EA (no capture reaches it yet, not counted) */
            r->a[7] = sp + 4u;
            return 0;
        }
        d3w = rd16(m, a2 + 4u);                     /* 0x0AA3EE */
        if (rd16(m, 0x0041F76Cu) == 3u) {           /* 0x0AA3F2..0x0AA3FA (no capture reaches it yet, not counted) */
            uint16_t w772 = rd16(m, 0x0041F772u);
            if (w772 == 0x001Au || w772 == 0x000Au) { /* 0x0AA3FE..0x0AA410 */
                if (rd8(m, 0x0041F87Cu) == 1u) {    /* 0x0AA412..0x0AA41A */
                    d3w = rd16(m, a2 + 2u);         /* 0x0AA42A */
                }
            } else if (rd8(m, 0x0041F85Eu) == 1u) { /* 0x0AA41E..0x0AA426 */
                d3w = rd16(m, a2 + 2u);             /* 0x0AA42A */
            }
        }
        d4w = 2u;                                   /* 0x0AA42E */
    }

    r->d[3] = set_word(r->d[3], d3w);
    r->d[4] = set_word(r->d[4], d4w);
    a2 += 8u;                                       /* 0x0AA432 */
    r->a[2] = a2;

    for (;;) {
        uint16_t d1w, d2w;
        uint32_t a1;
        uint8_t flip = (rd8(m, 0x0041F83Eu) & 0x80u) ? 1u : 0u;
        uint16_t arg_d3;
        uint32_t ret_pc;

        push_long(m, r, r->d[0]);                   /* 0x0AA438 movem.l d0, -(a7) */
        push_long(m, r, a2);                        /* 0x0AA43C movem.l a2, -(a7) */
        a2 += (uint32_t)(int32_t)(int16_t)d4w;      /* 0x0AA440 */
        d1w = rd16(m, a2);                          /* 0x0AA442 */
        a2 = rd32(m, r->a[7]);                      /* 0x0AA444 */
        r->a[7] += 4u;

        d2w = rd16(m, a2 + 4u);                     /* 0x0AA448 */
        a1 = rd32(m, a2 + 8u);                      /* 0x0AA44C */
        d5w = rd16(m, a2 + 6u);                     /* 0x0AA450 */

        r->d[1] = set_word(r->d[1], d1w);
        r->d[2] = set_word(r->d[2], d2w);
        r->a[1] = a1;
        r->d[5] = set_word(r->d[5], d5w);
        r->a[2] = a2;

        if (d5w != 0u) {                            /* 0x0AA454 */
            arg_d3 = d5w;
            ret_pc = flip ? 0x000AA492u : 0x000AA476u;
        } else {
            arg_d3 = d3w;
            ret_pc = flip ? 0x000AA4D4u : 0x000AA4B8u;
        }

        push_word(m, r, (uint16_t)flip);
        push_word(m, r, arg_d3);
        push_word(m, r, d2w);
        push_word(m, r, d1w);
        push_word(m, r, 0x0000u);
        push_long(m, r, a1);
        push_long(m, r, ret_pc);
        if ((rc = Pb_002A70(m, r)) < 0) return rc;
        r->a[7] += 14u;                             /* lea.l $e(a7), a7 */

        a2 += 0x0Cu;                                /* 0x0AA4D8 */
        r->a[2] = a2;
        r->d[0] = rd32(m, r->a[7]);                 /* 0x0AA4DE */
        r->a[7] += 4u;

        d0w = (uint16_t)(r->d[0] & 0xFFFFu);
        if (d0w == 0u) {                            /* 0x0AA4E2 dbra d0, $aa438 */
            r->d[0] = set_word(r->d[0], 0xFFFFu);
            break;
        }
        d0w--;
        r->d[0] = set_word(r->d[0], d0w);
    }

    r->a[7] = sp + 4u;                              /* 0x0AA4E6 rts */
    return 0;
}

/* ROM 0x0AA226: select P1 (0x413410) or P2 (0x413510) and draw character sprites via 0x0AA390 or Pb_0AA3B4. */
static int sub_0AA226(const f3mem_t *m, f3regs_t *r)
{
    uint8_t b83e = rd8(m, 0x0041F83Eu);
    int rc;

    r->a[0] = ((b83e & 0x80u) == 0u) ? 0x00413410u : 0x00413510u; /* 0x0AA226..0x0AA248 */
    if ((b83e & 0x10u) == 0u) {                     /* 0x0AA236..0x0AA23E */
        push_long(m, r, 0x000AA24Eu);               /* 0x0AA24A bsr.w $aa390 */
        if ((rc = sub_0AA390(m, r)) < 0) return rc;
    } else {
        push_long(m, r, 0x000AA254u);               /* 0x0AA250 bsr.w $aa3b4 */
        if ((rc = Pb_0AA3B4(m, r)) < 0) return rc;
    }
    r->a[7] += 4u;                                  /* 0x0AA254 rts */
    return 0;
}

int Pb_0AA256(const f3mem_t *m, f3regs_t *r)
{
    uint16_t w76c = rd16(m, 0x0041F76Cu);
    int rc;

    switch (r->pc) {
    case 0x000AA272u:
        goto L_0AA272;
    case 0x000AA2B0u:
        goto L_0AA2B0;
    default:
        break;
    }

    if (w76c == 3u) {                               /* 0x0AA256..0x0AA25E */
    L_0AA28A:
        if ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) {  /* 0x0AA28A..0x0AA292 */
        L_0AA296:
            push_long(m, r, 0x000AA29Au);           /* 0x0AA296 bsr.w $aa4e8 */
            if ((rc = Pb_0AA4E8(m, r)) < 0) return rc;

            if (rd16(m, 0x0041F772u) != 0x001Au) {  /* 0x0AA29A..0x0AA2A2 */
                uint16_t d0w, d1w, d2w, d3w;
                int8_t d0b;
                uint8_t ch;

                if (rd16(m, 0x001FFFFEu) == 2u) {   /* 0x0AA2A6..0x0AA2AE cmpi.w #$2, $1ffffe.l ; bne.b $aa2d2 (ROM 0x1FFFFE=3, never equal) */
                L_0AA2B0:
                    d2w = 0x0060u;                  /* 0x0AA2B0 move.w #$60, d2 */
                    d1w = 0x00D8u;                  /* 0x0AA2B4 move.w #$d8, d1 */
                    if (rd8(m, 0x0041F873u) != 1u) { /* 0x0AA2B8..0x0AA2C0 cmpi.b #$1, $41f873.l ; beq.b $aa2c6 */
                        d1w = 0x0048u;              /* 0x0AA2C2 move.w #$48, d1 */
                    }
                    r->d[2] = set_word(r->d[2], d2w);
                    r->d[1] = set_word(r->d[1], d1w);
                    r->a[1] = 0x000AA38Au;          /* 0x0AA2C6 lea.l $aa38a.l, a1 */
                    push_long(m, r, 0x000AA2D0u);   /* 0x0AA2CC bsr.w $a9bf8 */
                    if ((rc = Pb_0A9BF8(m, r)) < 0) return rc;
                    goto L_0AA330;                  /* 0x0AA2D0 bra.b $aa330 */
                } else {
                    d0w = 0u;                       /* 0x0AA2D2 clr.w d0 */
                    d2w = 0x0050u;                  /* 0x0AA2D4 */
                    d1w = (rd8(m, 0x0041F873u) == 1u) ? 0x00A8u : 0x0018u; /* 0x0AA2D8..0x0AA2E8 */
                    d3w = 0x0130u;                  /* 0x0AA2EA */
                    r->d[0] = set_word(r->d[0], d0w);
                    r->d[1] = set_word(r->d[1], d1w);
                    r->d[2] = set_word(r->d[2], d2w);
                    r->d[3] = set_word(r->d[3], d3w);

                    while (d0w < 8u) {              /* 0x0AA2EE..0x0AA32E */
                        r->a[7] -= 16u;             /* 0x0AA2EE movem.l d0-d3, -(a7) */
                        wr32(m, r->a[7] + 0u, r->d[0]);
                        wr32(m, r->a[7] + 4u, r->d[1]);
                        wr32(m, r->a[7] + 8u, r->d[2]);
                        wr32(m, r->a[7] + 12u, r->d[3]);

                        r->a[1] = 0x000AA62Au;      /* 0x0AA2F2 */
                        ch = rd8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)d0w); /* 0x0AA2F8 */
                        r->d[0] = (r->d[0] & 0xFFFFFF00u) | ch;
                        r->d[1] = (r->d[1] & 0xFFFFFF00u) | 2u; /* 0x0AA2FC */
                        push_long(m, r, 0x000AA304u); /* 0x0AA300 bsr.w $a9326 */
                        if ((rc = Pb_0A9326(m, r)) < 0) return rc;

                        r->d[0] = rd32(m, r->a[7] + 0u); /* 0x0AA304 movem.l (a7)+, d0-d3 */
                        r->d[1] = rd32(m, r->a[7] + 4u);
                        r->d[2] = rd32(m, r->a[7] + 8u);
                        r->d[3] = rd32(m, r->a[7] + 12u);
                        r->a[7] += 16u;

                        push_word(m, r, 0x0000u);   /* 0x0AA308 */
                        push_word(m, r, d3w);       /* 0x0AA30C */
                        push_word(m, r, d2w);       /* 0x0AA30E */
                        push_word(m, r, d1w);       /* 0x0AA310 */
                        push_word(m, r, 0x0000u);   /* 0x0AA312 */
                        push_long(m, r, r->a[1]);   /* 0x0AA316 */
                        push_long(m, r, 0x000AA31Eu); /* 0x0AA318 jsr $2a70.l */
                        if ((rc = Pb_002A70(m, r)) < 0) return rc;
                        r->a[7] += 14u;             /* 0x0AA31E lea.l $e(a7), a7 */

                        d1w = (uint16_t)(d1w + 0x10u); /* 0x0AA322 */
                        d0w = (uint16_t)(d0w + 1u);    /* 0x0AA326 */
                        r->d[1] = set_word(r->d[1], d1w);
                        r->d[0] = set_word(r->d[0], d0w);
                    }
                }

            L_0AA330:
                d2w = 0x0078u;                      /* 0x0AA330 */
                d1w = (rd8(m, 0x0041F873u) == 1u) ? 0x00D8u : 0x0048u; /* 0x0AA334..0x0AA344 */
                d3w = 0x0124u;                      /* 0x0AA346 */
                r->d[2] = set_word(r->d[2], d2w);
                r->d[1] = set_word(r->d[1], d1w);
                r->d[3] = set_word(r->d[3], d3w);

                r->a[7] -= 12u;                     /* 0x0AA34A movem.l d1-d3, -(a7) */
                wr32(m, r->a[7] + 0u, r->d[1]);
                wr32(m, r->a[7] + 4u, r->d[2]);
                wr32(m, r->a[7] + 8u, r->d[3]);

                d0b = (int8_t)rd8(m, 0x0041F85Bu);  /* 0x0AA34E..0x0AA354 */
                r->d[0] = set_word(r->d[0], (uint16_t)(int16_t)d0b);
                r->a[1] = 0x000AA634u;              /* 0x0AA356 */
                ch = rd8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)d0b); /* 0x0AA35C */
                r->d[0] = (r->d[0] & 0xFFFFFF00u) | ch;
                r->d[1] = (r->d[1] & 0xFFFFFF00u) | 3u; /* 0x0AA360 */
                push_long(m, r, 0x000AA368u);       /* 0x0AA364 bsr.w $a9326 */
                if ((rc = Pb_0A9326(m, r)) < 0) return rc;

                r->d[1] = rd32(m, r->a[7] + 0u);    /* 0x0AA368 movem.l (a7)+, d1-d3 */
                r->d[2] = rd32(m, r->a[7] + 4u);
                r->d[3] = rd32(m, r->a[7] + 8u);
                r->a[7] += 12u;

                push_word(m, r, 0x0000u);           /* 0x0AA36C */
                push_word(m, r, d3w);               /* 0x0AA370 */
                push_word(m, r, d2w);               /* 0x0AA372 */
                push_word(m, r, d1w);               /* 0x0AA374 */
                push_word(m, r, 0x0000u);           /* 0x0AA376 */
                push_long(m, r, r->a[1]);           /* 0x0AA37A */
                push_long(m, r, 0x000AA382u);       /* 0x0AA37C jsr $2a70.l */
                if ((rc = Pb_002A70(m, r)) < 0) return rc;
                r->a[7] += 14u;                     /* 0x0AA382 lea.l $e(a7), a7 */
            }
        }
    } else if (w76c == 2u) {                        /* 0x0AA260..0x0AA268 */
        push_long(m, r, 0x000AA26Eu);               /* 0x0AA26C bsr.b $aa226 */
        if ((rc = sub_0AA226(m, r)) < 0) return rc;
        r->pc = 0x000AA00Cu;                        /* 0x0AA26E bra.w $aa00c */
        return 0;
    }

    r->pc = 0x000AA00Cu;
    /* stops at 0x0AA00C (F3_EXIT=0AA00C F3_INJECT_ABORT=1), SP stays at entry_SP */
    return 0;

L_0AA272:
    /* Dead code (game never jumps to 0x0AA272); reached via mid-routine capture PC=0x0AA272. */
    if (rd8(m, 0x0041F873u) != 1u) {                /* 0x0AA272..0x0AA27A cmpi.b #$1, $41f873.l ; bne.b $aa28a */
        goto L_0AA28A;
    }
    if ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) {      /* 0x0AA27C..0x0AA284 btst.b #$7, $41f83e.l ; bne.w $aa00c */
        r->pc = 0x000AA00Cu;
        return 0;
    }
    goto L_0AA296;                                  /* 0x0AA288 bra.b $aa296 */
}
