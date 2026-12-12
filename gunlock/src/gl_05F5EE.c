/* ROM 0x05F5EE: (re)spawn the 11 hitbox parts of the object at A4 from the ROM
 * offset tables at 0x05F690 / 0x05F6A6 / 0x05F6BC / 0x05F6E8 (each part runs
 * 0x256A2), then, if A4+0x99 is set, test the 0x1000/0x3000 damage box through
 * 0x25676 and keep the hit mask (D1 & 0x3FFF) in A4+0x88. */
#include "gl_auto.h"

/* ---- ROM 0x03A3B8: claim a free 0x180-byte object slot; A1 = slot or 0. -- */
static int Gl_03A3B8_(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a1;
    int d7;
    uint8_t b;
    int found = 0;

    r->a[7] = sp - 4u;                                  /* 0x03A3B8 move.l d7,-(a7) */
    wr32(m, r->a[7], r->d[7]);
    b = (uint8_t)~rd8(m, r->a[5] + 0x6209u);            /* 0x03A3BA not.b $6209(a5) */
    wr8(m, r->a[5] + 0x6209u, b);
    if ((b & 0x80u) != 0u) {                            /* 0x03A3BE bmi */
        a1 = 0x00418A08u;
        d7 = 0x2F;
        for (;;) {
            a1 -= 0x180u;                               /* 0x03A3E8 */
            if (rd16(m, a1) == 0u) {
                found = 1;
                break;
            }
            d7--;
            if (d7 < 0) {
                break;
            }
        }
    } else {
        a1 = 0x00414208u;                               /* 0x03A3C0 */
        d7 = 0x2F;
        for (;;) {
            if (rd16(m, a1) == 0u) {                    /* 0x03A3CA */
                found = 1;
                break;
            }
            a1 += 0x180u;
            d7--;
            if (d7 < 0) {
                break;
            }
        }
    }
    r->d[7] = rd32(m, r->a[7]);                         /* 0x03A3D6 / 0x03A3F4 */
    r->a[7] += 4u;
    if (!found) {
        r->a[1] = 0u;
        return 0;
    }
    wr16(m, a1, (uint16_t)r->d[3]);                     /* 0x03A3FC */
    wr32(m, a1 + 0x04u,
         rd32(m, 0x0003904Cu + (r->d[3] & 0xFFFFu) * 4u)); /* 0x03A3FE */
    wr32(m, a1 + 0x08u, r->d[0]);
    wr32(m, a1 + 0x0Cu, r->d[1]);
    wr32(m, a1 + 0x10u, r->d[2]);
    wr32(m, a1 + 0x40u, r->d[4]);
    wr32(m, a1 + 0x3Cu, 0u);
    wr16(m, a1 + 0x34u, 0u);
    wr16(m, a1 + 0x3Au, 0u);
    wr16(m, a1 + 0x24u, 0x07FFu);
    wr16(m, a1 + 0x26u, 0x07FFu);
    r->a[1] = a1;
    return 0;
}

/* ---- ROM 0x03BBAA: spawn object type 0x0B with A0 as its sprite table. --- */
static int Gl_03BBAA_(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    r->d[4] = rd32(m, r->a[4] + 0x46u);                 /* 0x03BBAA */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)r->d[0];
    r->d[3] = 0x0Bu;                                    /* 0x03BBB0 */
    push_long(m, r, 0x03BBB8u);                         /* 0x03BBB2 jsr 0x3A3B8 */
    if (Gl_03A3B8_(m, r) < 0) {
        return -1;
    }
    if (r->a[1] == 0u) {
        r->a[7] = sp + 4u;
        return 0;
    }
    wr32(m, r->a[1] + 0x64u, r->a[0]);                  /* 0x03BBBA */
    r->a[0] = r->a[4] + 0x08u;                          /* 0x03BBBE */
    wr32(m, r->a[1] + 0x60u, r->a[0]);                  /* 0x03BBC2 */
    r->a[7] = sp + 4u;                                  /* 0x03BBC6 rts */
    return 0;
}

/* ---- ROM 0x062B30: spawn a 0x0B explosion piece at A4's A0/A4/A8. ------- */
static int Gl_062B30_(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    r->d[0] = rd32(m, r->a[4] + 0xA0u);                 /* 0x062B30 */
    r->d[1] = rd32(m, r->a[4] + 0xA4u);
    r->d[2] = rd32(m, r->a[4] + 0xA8u);
    r->d[3] = 0x0Fu;                                    /* 0x062B3C moveq #$f,d3 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | 0x0030u;        /* 0x062B3E move.w #$30,d4 */
    r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);        /* 0x062B42 swap d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | rd16(m, r->a[5] - 0x7F08u); /* 0x062B44 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | ((uint16_t)r->d[4] & 3u); /* 0x062B48 andi.w #$3 */
    push_long(m, r, 0x062B52u);                         /* 0x062B4C jsr 0x3A3B8 */
    if (Gl_03A3B8_(m, r) < 0) {
        return -1;
    }
    if (r->a[1] == 0u) {                                /* 0x062B52 beq */
        r->a[7] = sp + 4u;                              /* 0x062B68 rts */
        return 0;
    }
    wr32(m, r->a[1] + 0x28u, 0x00062B1Eu);              /* 0x062B54 */
    wr32(m, r->a[1] + 0x18u, 0u);                       /* 0x062B5C clr.l $18(a1) */
    wr32(m, r->a[1] + 0x1Cu, 0u);                       /* 0x062B60 clr.l $1c(a1) */
    wr32(m, r->a[1] + 0x18u, 0u);                       /* 0x062B64 clr.l $18(a1) */
    r->a[7] = sp + 4u;                                  /* 0x062B68 rts */
    return 0;
}

/* ---- ROM 0x0257EA: collision / range test against the 0x404310 table. The
 * copy in gunlock/src/gl_0257EA.c drops the `movea.l ...,a1` side effect, so
 * this draft carries its own (otherwise identical) version to keep A1 right. */
static int Gl_0257EA_(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0, a1;
    uint16_t d7w;
    int32_t v;

    /* 0x0257EA move.l d7,-(a7) */
    sp -= 4u;
    wr32(m, sp, r->d[7]);

    /* 0x0257EC move.w -$3cf8(a5),d7 ; 0x0257F0 bpl.b $257f6 */
    d7w = rd16(m, a5 - 0x3CF8u);
    if (d7w & 0x8000u) {
        /* 0x0257F2 move.l (a7)+,d7 ; 0x0257F4 rts */
        r->d[7] = rd32(m, sp);
        r->a[7] = sp + 8u;
        return 0;
    }

    /* 0x0257F6 lea.l -$3cf0(a5),a0 */
    a0 = a5 - 0x3CF0u;

    for (;;) {
        /* 0x0257FA cmp.l (a0)+,d5 ; 0x0257FC ble.b $25816 */
        v = (int32_t)rd32(m, a0); a0 += 4u;
        if ((int32_t)r->d[5] <= v) {
            a0 += 0x1Cu;                            /* 0x025816 lea.l $1c(a0),a0 */
        } else {
            /* 0x0257FE cmp.l (a0)+,d4 ; 0x025800 bgt.b $25822 */
            v = (int32_t)rd32(m, a0); a0 += 4u;
            if ((int32_t)r->d[4] > v) {
                a0 += 0x18u;                        /* 0x025822 lea.l $18(a0),a0 */
            } else {
                /* 0x025802 cmp.l (a0)+,d3 ; 0x025804 ble.b $2582e */
                v = (int32_t)rd32(m, a0); a0 += 4u;
                if ((int32_t)r->d[3] <= v) {
                    a0 += 0x14u;                    /* 0x02582E lea.l $14(a0),a0 */
                } else {
                    /* 0x025806 cmp.l (a0)+,d2 ; 0x025808 ble.b $2583a */
                    v = (int32_t)rd32(m, a0); a0 += 4u;
                    if ((int32_t)r->d[2] <= v) {
                        /* 0x02583A tst.w (a0)+ ; 0x02583C bne.b $25850 */
                        v = (int32_t)rd16(m, a0); a0 += 2u;
                        if (v == 0) {
                            /* 0x02583E lea.l $a(a0),a0 ; 0x025842 movea.l (a0)+,a1
                             * ; 0x025844 andi.b #$fc,(a1) */
                            a0 += 0xAu;
                            a1 = rd32(m, a0); a0 += 4u;
                            r->a[1] = a1;                 /* 0x025842 movea.l (a0)+,a1 */
                            wr8(m, a1, (uint8_t)(rd8(m, a1) & 0xFCu));
                        } else {
                            /* 0x025850 cmp.l $2(a0),d2 ; 0x025854 bgt.b $2585e */
                            if ((int32_t)r->d[2] > (int32_t)rd32(m, a0 + 2u)) {
                                /* nothing */
                            } else {
                                /* 0x025856 movea.l $a(a0),a1 ; 0x02585A andi.b #$fe,(a1) */
                                a1 = rd32(m, a0 + 0xAu);
                                r->a[1] = a1;             /* 0x025856 movea.l $a(a0),a1 */
                                wr8(m, a1, (uint8_t)(rd8(m, a1) & 0xFEu));
                            }
                            /* 0x02585E cmp.l $6(a0),d3 ; 0x025862 ble.b $2586c */
                            if ((int32_t)r->d[3] > (int32_t)rd32(m, a0 + 6u)) {
                                /* 0x025864 movea.l $a(a0),a1 ; 0x025868 andi.b #$fd,(a1) */
                                a1 = rd32(m, a0 + 0xAu);
                                r->a[1] = a1;             /* 0x025864 movea.l $a(a0),a1 */
                                wr8(m, a1, (uint8_t)(rd8(m, a1) & 0xFDu));
                            }
                            a0 += 0xEu;                 /* 0x02586C lea.l $e(a0),a0 */
                        }
                    } else {
                        a0 += 0x10u;                    /* 0x02580A lea.l $10(a0),a0 */
                    }
                }
            }
        }

        /* 0x02580E / 0x02581A / 0x025826 / 0x025832 / 0x025848 / 0x025870 dbra d7 */
        d7w = (uint16_t)(d7w - 1u);
        if (d7w == 0xFFFFu)
            break;
    }

    /* 0x025812 / 0x02581E / 0x02582A / 0x025836 / 0x02584C / 0x025874
     * move.l (a7)+,d7 ; rts */
    r->d[7] = rd32(m, sp);
    r->a[0] = a0;
    r->a[7] = sp + 8u;
    return 0;
}

/* ---- ROM 0x0256A2: `jsr 0x257EA ; bra.w 0x25930`. ---------------------- */
static int Gl_0256A2_(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0256A6u);                         /* 0x0256A2 jsr 0x257EA */
    if (Gl_0257EA_(m, r) < 0) {
        return -1;
    }
    return Gl_025930(m, r);                             /* 0x0256A6 bra.w 0x25930 */
}

/* ---- ROM 0x025676: same tail shape, through 0x256AA. ------------------- */
static int Gl_025676_(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x02567Au);                         /* 0x025676 jsr 0x256AA */
    if (Gl_0256AA(m, r) < 0) {
        return -1;
    }
    return Gl_025930(m, r);                             /* 0x02567A bra.w 0x25930 */
}

/* ---- ROM 0x062EEE: hit-test the four 0x290(A4) sub-parts; destroy them and
 * spawn the explosion piece when their HP runs out. ----------------------- */
static int Gl_062EEE_(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a2 = a4 + 0x290u;                          /* 0x062EEE lea $290(a4),a2 */
    int d7;

    r->d[7] = 3u;                                       /* 0x062EF2 moveq #$3,d7 */
    d7 = 3;
    for (;;) {
        if ((rd16(m, a2) & 0x8000u) != 0u) {            /* 0x062EF4 tst.w (a2) ; bmi */
            goto next;
        }
        r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x062ECEu + (uint32_t)d7 * 2u); /* 0x062EFA */
        r->d[3] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x062ED6u + (uint32_t)d7 * 2u); /* 0x062EFE */
        r->d[4] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x062EDEu + (uint32_t)d7 * 2u); /* 0x062F02 */
        r->d[5] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x062EE6u + (uint32_t)d7 * 2u); /* 0x062F06 */
        r->d[2] <<= 8;                                  /* 0x062F12..0x062F18 */
        r->d[3] <<= 8;
        r->d[4] <<= 8;
        r->d[5] <<= 8;
        r->d[2] += rd32(m, a4 + 0x08u);                 /* 0x062F1A */
        r->d[3] += rd32(m, a4 + 0x08u);                 /* 0x062F1E */
        r->d[4] += rd32(m, a4 + 0x0Cu);                 /* 0x062F22 */
        r->d[5] += rd32(m, a4 + 0x0Cu);                 /* 0x062F26 */
        push_long(m, r, 0x062F30u);                     /* 0x062F2A jsr 0x25676 */
        if (Gl_025676_(m, r) < 0) {
            return -1;
        }
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)r->d[1]; /* 0x062F30 move.w d1,d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | ((uint16_t)r->d[0] & 0x3FFFu); /* 0x062F32 */
        if ((uint16_t)r->d[0] == 0u) {                  /* 0x062F36 beq.w */
            goto next;
        }
        wr16(m, a2, (uint16_t)(rd16(m, a2) - (uint16_t)r->d[0])); /* 0x062F3A sub.w d0,(a2) */
        if ((rd16(m, a2) & 0x8000u) == 0u) {            /* 0x062F3C bpl.w $62fde */
            if ((rd16(m, a2 + 2u) & 0x8000u) == 0u) {   /* 0x062FDE tst.w $2(a2) ; bpl */
                goto next;
            }
            wr16(m, a2 + 2u, 0xFFFFu);                  /* 0x062FE4 */
            goto next;
        }
        /* destroyed (0x062F40) */
        r->d[0] = 0x00002000u;                          /* 0x062F40 move.l #$2000,d0 */
        push_long(m, r, 0x062F4Cu);                     /* 0x062F46 jsr 0x1F24 */
        if (Gl_001F24(m, r) < 0) {
            return -1;
        }
        wr16(m, r->a[5] - 0x4732u,
             (uint16_t)(rd16(m, r->a[5] - 0x4732u) + 5u)); /* 0x062F4C addq.w #$5 */
        if (!(((uint16_t)rd16(m, a4 + 0x36u) - 0x0E00u) & 0x8000u)) { /* 0x062F50 cmpi.w #$e00 ; bmi */
            wr16(m, a4 + 0x36u, (uint16_t)(rd16(m, a4 + 0x36u) - 0xE0u)); /* 0x062F58 */
        }
        wr16(m, a4 + 0x280u + (uint32_t)d7 * 2u, 1u);   /* 0x062F62 move.w #$1,(a3,d7.w*2) */
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x062FCEu + (uint32_t)d7 * 2u); /* 0x062F68 */
        r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x062FD6u + (uint32_t)d7 * 2u); /* 0x062F6E */
        r->d[0] <<= 8;                                  /* 0x062F78 */
        r->d[1] <<= 8;                                  /* 0x062F7A */
        r->d[0] += rd32(m, a4 + 0x08u);                 /* 0x062F7C */
        r->d[1] += rd32(m, a4 + 0x0Cu);                 /* 0x062F80 */
        wr32(m, a4 + 0xA0u, r->d[0]);                   /* 0x062F84 */
        wr32(m, a4 + 0xA4u, r->d[1]);                   /* 0x062F88 */
        wr32(m, a4 + 0xA8u, 0u);                        /* 0x062F8C clr.l $a8(a4) */
        push_long(m, r, r->a[2]);                       /* 0x062F90 move.l a2,-(a7) */
        push_long(m, r, 0x062F96u);                     /* 0x062F92 jsr 0x62B30 */
        if (Gl_062B30_(m, r) < 0) {
            return -1;
        }
        r->a[2] = rd32(m, r->a[7]);                     /* 0x062F96 movea.l (a7)+,a2 */
        r->a[7] += 4u;
        r->d[6] = (r->d[6] & 0xFFFF0000u)
                  | (uint16_t)((uint16_t)d7 << 3);      /* 0x062F98..0x062F9A */
        r->a[0] = rd32(m, 0x062FAEu + (r->d[6] & 0xFFFFu)); /* 0x062F9C movea.l */
        r->d[0] = rd32(m, 0x062FB2u + (r->d[6] & 0xFFFFu)); /* 0x062FA0 move.l */
        push_long(m, r, 0x062FAAu);                     /* 0x062FA4 jsr 0x3BBAA */
        if (Gl_03BBAA_(m, r) < 0) {
            return -1;
        }
    next:
        /* 0x062FEA */
        r->a[2] = a2 + 4u;
        a2 += 4u;
        r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(d7 - 1); /* 0x062FEE dbra d7 */
        d7 = (int)(int16_t)(uint16_t)r->d[7];
        if (d7 < 0) {
            break;
        }
    }
    r->a[7] += 4u;                                      /* 0x062FF2 rts */
    return 0;
}

int Gl_05F5EE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    int i;

    if (rd16(m, r->a[5] - 0x5CE4u) != 0u) {             /* 0x05F5EE tst.w -$5ce4(a5) */
        r->a[7] = sp + 4u;                              /* 0x05F5F4 rts */
        return 0;
    }
    if (rd32(m, a4 + 0x10u) != 0u) {                    /* 0x05F5F6 tst.l $10(a4) */
        r->a[7] = sp + 4u;                              /* 0x05F5FC rts */
        return 0;
    }
    push_long(m, r, 0x05F602u);                         /* 0x05F5FE jsr 0x062EEE */
    if (Gl_062EEE_(m, r) < 0) {
        return -1;
    }

    r->d[7] = 10u;                                      /* 0x05F602 moveq #$a,d7 */
    wr16(m, a4 + 0x88u, 0u);                            /* 0x05F604 clr.w $88(a4) */
    for (i = 10; i >= 0; i--) {
        r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x05F690u + (uint32_t)i * 2u); /* 0x05F608 */
        r->d[3] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x05F6A6u + (uint32_t)i * 2u); /* 0x05F60E */
        r->d[4] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x05F6BCu + (uint32_t)i * 2u); /* 0x05F614 */
        r->d[5] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x05F6E8u + (uint32_t)i * 2u); /* 0x05F61A */
        r->d[2] <<= 8;                                  /* 0x05F628 asl.l #8,d2 */
        r->d[3] <<= 8;                                  /* 0x05F62A */
        r->d[4] <<= 8;                                  /* 0x05F62C */
        r->d[5] <<= 8;                                  /* 0x05F62E */
        r->d[2] += rd32(m, a4 + 0x08u);                 /* 0x05F630 */
        r->d[3] += rd32(m, a4 + 0x08u);                 /* 0x05F634 */
        r->d[4] += rd32(m, a4 + 0x0Cu);                 /* 0x05F638 */
        r->d[5] += rd32(m, a4 + 0x0Cu);                 /* 0x05F63C */
        push_long(m, r, r->d[7]);                       /* 0x05F640 move.l d7,-(a7) */
        push_long(m, r, 0x05F648u);                     /* 0x05F642 jsr 0x256A2 */
        if (Gl_0256A2_(m, r) < 0) {
            return -1;
        }
        r->d[7] = rd32(m, r->a[7]);                     /* 0x05F648 move.l (a7)+,d7 */
        r->a[7] += 4u;
        r->d[7] = (r->d[7] & 0xFFFF0000u)
                  | (uint16_t)((uint16_t)(r->d[7] & 0xFFFFu) - 1u); /* 0x05F64A dbra */
        if ((uint16_t)r->d[7] == 0xFFFFu) {
            break;
        }
    }
    if (rd8(m, a4 + 0x99u) == 0u) {                     /* 0x05F64E tst.b $99(a4) */
        r->a[7] = sp + 4u;                              /* 0x05F654 rts */
        return 0;
    }
    /* 0x05F656 */
    r->d[2] = 0xFFFFF000u;
    r->d[3] = 0x00001000u;
    r->d[4] = 0xFFFFD000u;
    r->d[5] = 0xFFFFF000u;
    r->d[2] += rd32(m, a4 + 0x08u);
    r->d[3] += rd32(m, a4 + 0x08u);
    r->d[4] += rd32(m, a4 + 0x0Cu);
    r->d[5] += rd32(m, a4 + 0x0Cu);
    push_long(m, r, 0x05F684u);                         /* 0x05F67E jsr 0x25676 */
    if (Gl_025676_(m, r) < 0) {
        return -1;
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)r->d[1]; /* 0x05F684 move.w d1,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | ((uint16_t)r->d[0] & 0x3FFFu); /* 0x05F686 */
    wr16(m, a4 + 0x88u, (uint16_t)r->d[0]);             /* 0x05F68A */
    r->a[7] = sp + 4u;                                  /* 0x05F68E rts */
    return 0;
}

/* Exported entry for the differential test of 0x062B30 (its own capture). */
int Gl_062B30(const f3mem_t *m, f3regs_t *r)
{
    return Gl_062B30_(m, r);
}
