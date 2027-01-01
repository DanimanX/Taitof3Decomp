/* ROM 0x0AC20C: tick bubble animation frame and select sprite/palette ID in D1.b/D2.w. */
#include "pb_auto.h"

/* ROM 0x000F1E: advance LCG RNG at A5-0x250A and return high word in D0.w. */
static int sub_000F1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x250Au;
    uint32_t d0 = (uint32_t)((int32_t)rd32(m, addr) * 7) + 5u; /* 0x000F1E..0x000F2A */
    wr32(m, addr, d0);                                  /* 0x000F2C move.l d0,-$250a(a5) */
    r->d[0] = (d0 >> 16) | (d0 << 16);                  /* 0x000F30 swap d0 */
    r->a[7] += 4u;                                      /* 0x000F32 rts */
    return 0;
}

/* ROM 0x0AC320: select warning/hurry-up sprite palette/ID in D2.w from bubble type A0+0x02 and game mode. */
static int sub_0AC320(const f3mem_t *m, f3regs_t *r)
{
    uint8_t type = rd8(m, r->a[0] + 2u);
    uint16_t d2;

    if (type >= 9u) {                                   /* 0x0AC320..0x0AC326 */
        if (type == 0x21u) {
            d2 = 0x019Bu;                               /* 0x0AC330 */
        } else if (type == 0x24u) {
            d2 = 0x019Au;                               /* 0x0AC340 */
        } else if (type == 0x23u) {
            d2 = 0x019Cu;                               /* 0x0AC350 */
        } else if (type == 0x22u) {
            d2 = 0x019Bu;                               /* 0x0AC35E */
        } else {
            d2 = 0x0190u;                               /* 0x0AC364 */
        }
    } else {
        if (rd16(m, 0x0041F76Cu) == 1u) {
            d2 = (rd16(m, 0x0041F76Eu) == 2u) ? 0x0176u : 0x0116u; /* 0x0AC374..0x0AC38A */
        } else {
            d2 = 0x0115u;                               /* 0x0AC384 */
        }
    }

    r->d[2] = set_word(r->d[2], d2);
    r->a[7] += 4u;                                      /* 0x0AC38E rts */
    return 0;
}

/* ROM 0x0AE0BE: fetch first frame pointer A1 and base ID D2.w for animation index D2.w. */
static int sub_0AE0BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = rd32(m, 0x000C80DCu + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[2] * 4)); /* 0x0AE0BE..0x0AE0C4 */
    uint16_t d2w = rd16(m, a1);                         /* 0x0AE0C8 move.w (a1),d2 */

    if (d2w == 0xFFFFu) {                               /* 0x0AE0CA..0x0AE0CE */
        r->d[2] = (uint32_t)(uint16_t)((uint16_t)rd8(m, a0 + 2u) - 1u + 0x0108u); /* 0x0AE0D0..0x0AE0DA */
    } else {
        r->d[2] = set_word(r->d[2], d2w);
    }
    a1 += 4u;                                           /* 0x0AE0DE adda.l #4,a1 */
    r->a[1] = rd32(m, a1);                              /* 0x0AE0E4 movea.l (a1),a1 */
    r->a[7] += 4u;                                      /* 0x0AE0E6 rts */
    return 0;
}

/* ROM 0x0AE0E8: advance animation timer/frame on object A0 for table entry D2.w -> A1/D2.w. */
static int sub_0AE0E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1;
    uint16_t d2w;
    uint8_t d0b, d1b;

    r->a[7] -= 8u;                                      /* 0x0AE0E8 movem.l d0-d1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);

    wr8(m, a0, (uint8_t)(rd8(m, a0) & ~0x04u));         /* 0x0AE0EC bclr #2,(a0) */
    a1 = rd32(m, 0x000C80DCu + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[2] * 4)); /* 0x0AE0F0..0x0AE0F6 */
    d2w = rd16(m, a1);                                  /* 0x0AE0FA move.w (a1)+,d2 */
    a1 += 2u;
    if (d2w == 0xFFFFu) {                               /* 0x0AE0FC..0x0AE100 */
        r->d[2] = (uint32_t)(uint16_t)((uint16_t)rd8(m, a0 + 2u) - 1u + 0x0108u); /* 0x0AE102..0x0AE10C */
    } else {
        r->d[2] = set_word(r->d[2], d2w);
    }

    d0b = rd8(m, a1++);                                 /* 0x0AE110 move.b (a1)+,d0 */
    if (d0b == 0u) {                                    /* 0x0AE112 beq $ae152 */
        r->d[2] = set_word(r->d[2], 0xFFFFu);           /* 0x0AE152 move.w #$ffff,d2 */
    } else {
        d1b = rd8(m, a1++);                             /* 0x0AE114 move.b (a1)+,d1 */
        if (d1b == 0u || d1b <= rd8(m, a0 + 7u)) {      /* 0x0AE116..0x0AE11E */
            wr8(m, a0 + 7u, 0u);                        /* 0x0AE128 clr.b $7(a0) */
            wr8(m, a0 + 6u, (uint8_t)(rd8(m, a0 + 6u) + 1u)); /* 0x0AE12C addi.b #1,$6(a0) */
        } else {
            wr8(m, a0 + 7u, (uint8_t)(rd8(m, a0 + 7u) + 1u)); /* 0x0AE120 addi.b #1,$7(a0) */
        }
        if (d0b <= rd8(m, a0 + 6u)) {                   /* 0x0AE132..0x0AE138 */
            wr8(m, a0 + 7u, 0u);                        /* 0x0AE13A clr.b $7(a0) */
            wr8(m, a0 + 6u, 0u);                        /* 0x0AE13E clr.b $6(a0) */
            wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x04u));  /* 0x0AE142 bset #2,(a0) */
        }
        a1 = rd32(m, a1 + (uint32_t)rd8(m, a0 + 6u) * 4u); /* 0x0AE146..0x0AE14C */
    }

    r->a[1] = a1;
    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x0AE156 movem.l (a7)+,d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                      /* 0x0AE15A rts */
    return 0;
}

/* ROM 0x0AC426: animate bubble A0 in mode 2 using character-specific pose tables at 0x0AC720. */
static int sub_0AC426(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint8_t type = rd8(m, a0 + 2u);                     /* 0x0AC426..0x0AC428 */
    uint16_t d0w, d2w, d4w;
    uint32_t a2;

    if (type >= 9u) {                                   /* 0x0AC42C..0x0AC430 */
        if (type >= 0x25u) {                            /* 0x0AC4FC..0x0AC500 */
            d2w = (uint8_t)((uint8_t)(type - 0x25u) + 0xD8u); /* 0x0AC502..0x0AC506 */
        } else {
            d2w = (uint16_t)((uint16_t)type - 0x0018u); /* 0x0AC50C subi.w #$18,d2 */
        }
        r->d[2] = (uint32_t)d2w;
        push_long(m, r, 0x000AC516u);                   /* 0x0AC510 jsr $ae0e8 */
        sub_0AE0E8(m, r);
        r->a[7] += 4u;                                  /* 0x0AC516 rts */
        return 0;
    }

    a2 = 0x000AC720u;                                   /* 0x0AC434 lea $ac720,a2 */
    if (rd16(m, 0x0041F76Eu) == 2u) {                   /* 0x0AC43A..0x0AC442 */
        d0w = (uint16_t)((rd16(m, 0x0041F804u) & 1u) + 1u); /* 0x0AC454..0x0AC45E */
    } else if (rd16(m, 0x0041F76Cu) == 1u) {            /* 0x0AC444..0x0AC44C */
        d0w = 0u;                                       /* 0x0AC44E */
    } else {
        d0w = (uint16_t)((rd16(m, 0x0041F806u) & 1u) + 1u); /* 0x0AC464..0x0AC46E */
    }
    a2 = rd32(m, a2 + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x0AC472 */
    d2w = (uint16_t)(((uint16_t)type - 1u) << 3);       /* 0x0AC476..0x0AC480 */
    a2 += (uint32_t)(int32_t)(int16_t)d2w;              /* 0x0AC482 */
    r->d[0] = set_word(r->d[0], d0w);

    if ((rd8(m, a0) & 0x18u) != 0u) {                   /* 0x0AC484..0x0AC48A */
        d4w = 0u;                                       /* 0x0AC48C */
        d2w = rd16(m, a2);                              /* 0x0AC48E */
        r->d[4] = set_word(r->d[4], d4w);
        r->d[2] = (uint32_t)d2w;
        push_long(m, r, a2);                            /* 0x0AC492 movem.l a2,-(a7) */
        push_long(m, r, 0x000AC4F2u);                   /* 0x0AC4EC jsr $ae0be */
        sub_0AE0BE(m, r);
    } else {
        if ((rd8(m, a0 + 1u) & 0x08u) != 0u) {          /* 0x0AC49A..0x0AC4A0 */
            wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) & ~0x08u)); /* 0x0AC4A2 */
            push_long(m, r, 0x000AC4AEu);               /* 0x0AC4A8 jsr $f1e */
            sub_000F1E(m, r);
            d4w = (uint16_t)(r->d[0] & 3u);             /* 0x0AC4AE..0x0AC4B0 */
            if (d4w == 3u)
                d4w = 2u;                               /* 0x0AC4BA */
            wr8(m, a0 + 8u, (uint8_t)d4w);              /* 0x0AC4BE */
        }
        d4w = rd8(m, a0 + 8u);                          /* 0x0AC4C2..0x0AC4C4 */
        d2w = rd16(m, a2 + (uint32_t)((int32_t)(int16_t)d4w * 2)); /* 0x0AC4C8 */
        r->d[4] = (uint32_t)d4w;
        r->d[2] = (uint32_t)d2w;
        push_long(m, r, a2);                            /* 0x0AC4CC movem.l a2,-(a7) */
        if ((rd8(m, a0 + 1u) & 0x10u) != 0u) {          /* 0x0AC4D0..0x0AC4D6 */
            push_long(m, r, 0x000AC4DEu);               /* 0x0AC4D8 jsr $ae0e8 */
            sub_0AE0E8(m, r);
            if ((rd8(m, a0) & 0x04u) != 0u) {           /* 0x0AC4DE..0x0AC4E2 */
                wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) & ~0x10u)); /* 0x0AC4E4 */
            }
        } else {
            push_long(m, r, 0x000AC4F2u);               /* 0x0AC4EC jsr $ae0be */
            sub_0AE0BE(m, r);
        }
    }

    a2 = rd32(m, r->a[7]);                              /* 0x0AC4F2 movem.l (a7)+,a2 */
    r->a[7] += 4u;
    r->a[2] = a2;
    r->d[2] = set_word(r->d[2], rd16(m, a2 + 6u));     /* 0x0AC4F6 move.w $6(a2),d2 */
    r->a[7] += 4u;                                      /* 0x0AC516 rts */
    return 0;
}

int Pb_0AC20C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t entry_pc = r->pc;
    uint32_t a0 = r->a[0];
    uint8_t type = rd8(m, a0 + 2u);

    switch (entry_pc) {
    case 0x000AC294u: goto L_0AC294;
    case 0x000AC2A6u: goto L_0AC2A6;
    default: break;
    }

    if (rd16(m, 0x0041F76Eu) == 2u) {                   /* 0x0AC20C..0x0AC214 cmpi.w #2,$41f76e ; beq $ac3d2 */
        push_long(m, r, r->d[0]);                       /* 0x0AC3D2 movem.l d0,-(a7) */
        push_long(m, r, 0x000AC3DAu);                   /* 0x0AC3D6 bsr.w $ac426 */
        sub_0AC426(m, r);
        type = rd8(m, a0 + 2u);                         /* 0x0AC3DA move.b $2(a0),d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | type;
        if (type < 0x30u) {                             /* 0x0AC3DE..0x0AC3E8 */
            if ((rd8(m, a0 + 1u) & 0x01u) != 0u && (rd8(m, 0x0041F84Cu) & 0x02u) != 0u) { /* 0x0AC3EA..0x0AC3FA */
                r->d[2] = set_word(r->d[2], 0x014Fu);   /* 0x0AC3FC */
            }
            if (rd16(m, 0x0041F772u) >= 6u) {           /* 0x0AC400..0x0AC408 */
                uint16_t d0w = rd16(m, 0x0041F7BAu);    /* 0x0AC40A */
                r->d[0] = set_word(r->d[0], d0w);
                if ((uint8_t)d0w >= rd8(m, a0 + 3u)) {  /* 0x0AC410..0x0AC414 */
                    push_long(m, r, 0x000AC41Au);       /* 0x0AC416 bsr.w $ac320 */
                    sub_0AC320(m, r);
                }
            }
        }
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[2] & 0x00FFu)); /* 0x0AC41A..0x0AC41C */
        r->d[0] = rd32(m, r->a[7]);                     /* 0x0AC420 movem.l (a7)+,d0 */
        r->a[7] += 4u;
        r->a[7] += 4u;                                  /* 0x0AC424 rts */
        return 0;
    }

    push_long(m, r, r->d[0]);                           /* 0x0AC218 movem.l d0,-(a7) */
    type = rd8(m, a0 + 2u);
    if (rd16(m, 0x0041F76Cu) == 1u) {                   /* 0x0AC21C..0x0AC224 */
        if ((rd8(m, a0 + 1u) & 0x20u) != 0u) {          /* 0x0AC228..0x0AC22E */
            if (type >= 9u) {                           /* 0x0AC230..0x0AC23A */
                goto L_0AC2A8;
            }
            r->d[2] = (uint32_t)(uint16_t)((uint16_t)type - 1u + 0x0098u); /* 0x0AC23C subi.w #$1, d2 ; 0x0AC240 addi.w #$98, d2 */
            push_long(m, r, 0x000AC24Au);               /* 0x0AC244 jsr $ae0e8 */
            sub_0AE0E8(m, r);
            if ((rd8(m, a0) & 0x04u) == 0u)             /* 0x0AC24A btst.b #$2, (a0) ; 0x0AC24E beq.w $ac2d4 */
                goto L_0AC2D4;
            wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) & ~0x20u)); /* 0x0AC252 bclr.b #$5, $1(a0) */
            wr8(m, a0 + 6u, 0u);                        /* 0x0AC258 clr.b $6(a0) */
            wr8(m, a0 + 7u, 0u);                        /* 0x0AC25C clr.b $7(a0) */
        }
        if (type >= 9u) {                               /* 0x0AC260..0x0AC26A */
            goto L_0AC2A8;
        }
        r->d[2] = (uint32_t)(uint16_t)((uint16_t)type + 0x008Fu); /* 0x0AC26C */
L_0AC270:
        if ((rd8(m, a0 + 1u) & 0x10u) != 0u) {          /* 0x0AC270..0x0AC276 */
            push_long(m, r, 0x000AC27Eu);               /* 0x0AC278 jsr $ae0e8 */
            sub_0AE0E8(m, r);
            if ((rd8(m, a0) & 0x04u) == 0u) {           /* 0x0AC27E btst.b #$2, (a0) ; 0x0AC282 beq.b $ac2d4 */
                goto L_0AC2D4;
            }
            wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) & ~0x10u)); /* 0x0AC284 bclr.b #$4, $1(a0) */
            goto L_0AC2D4;                              /* 0x0AC28A bra.b $ac2d4 */
        }
        push_long(m, r, 0x000AC292u);                   /* 0x0AC28C jsr $ae0be */
        sub_0AE0BE(m, r);
        goto L_0AC2D4;                                  /* 0x0AC292 bra.b $ac2d4 */
    }

    /* Unreachable dead code in ROM (no caller or branch targets 0x0AC294 or 0x0AC2A6). */
    if (0) {
L_0AC294:
        r->d[2] = (uint32_t)rd8(m, a0 + 2u);            /* 0x0AC294 moveq #$0, d2 ; 0x0AC296 move.b $2(a0), d2 */
        if ((uint8_t)r->d[2] >= 9u) {                   /* 0x0AC29A cmpi.b #$9, d2 ; 0x0AC29E bcc.b $ac2a8 */
            goto L_0AC2A8;
        }
        r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 0x00CFu)); /* 0x0AC2A0 addi.w #$cf, d2 */
        goto L_0AC270;                                  /* 0x0AC2A4 bra.b $ac270 */
L_0AC2A6:
        goto L_0AC2CE;                                  /* 0x0AC2A6 bra.b $ac2ce */
    }

L_0AC2A8:
    if (type < 9u) {                                    /* 0x0AC2A8..0x0AC2B2 */
        r->d[2] = (uint32_t)(uint8_t)(type - 1u);       /* 0x0AC2CA subi.b #1,d2 */
    } else if (type < 0x25u) {                          /* 0x0AC2B4..0x0AC2B8 */
        r->d[2] = (uint32_t)(uint16_t)((uint16_t)type - 0x0018u); /* 0x0AC2C4 subi.w #$18,d2 */
        goto L_0AC2CE;                                  /* 0x0AC2C8 bra.b $ac2ce */
    } else {
        r->d[2] = (uint32_t)(uint8_t)((uint8_t)(type - 0x25u) + 0xD8u); /* 0x0AC2BA..0x0AC2BE */
        goto L_0AC2CE;                                  /* 0x0AC2C2 bra.b $ac2ce */
    }
L_0AC2CE:
    push_long(m, r, 0x000AC2D4u);                       /* 0x0AC2CE jsr $ae0e8 */
    sub_0AE0E8(m, r);

L_0AC2D4:
    type = rd8(m, a0 + 2u);                             /* 0x0AC2D4 move.b $2(a0),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | type;
    if (type < 0x30u) {                                 /* 0x0AC2D8..0x0AC2E2 */
        if ((rd8(m, a0 + 1u) & 0x01u) != 0u) {          /* 0x0AC2E4 btst.b #$0, $1(a0) ; 0x0AC2EA beq.b $ac2fa */
            if ((rd8(m, 0x0041F84Cu) & 0x02u) != 0u) {  /* 0x0AC2EC btst.b #$1, $41f84c.l ; 0x0AC2F4 beq.b $ac2fa */
                r->d[2] = set_word(r->d[2], 0x014Fu);   /* 0x0AC2F6 move.w #$14f, d2 */
            }
        }
        if (rd16(m, 0x0041F772u) >= 6u) {               /* 0x0AC2FA..0x0AC302 */
            uint16_t d0w = rd16(m, 0x0041F7BAu);        /* 0x0AC304 */
            r->d[0] = set_word(r->d[0], d0w);
            if ((uint8_t)d0w >= rd8(m, a0 + 3u)) {      /* 0x0AC30A..0x0AC30E */
                push_long(m, r, 0x000AC314u);           /* 0x0AC310 bsr.w $ac320 */
                sub_0AC320(m, r);
            }
        }
    }

    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[2] & 0x00FFu)); /* 0x0AC314..0x0AC316 */
    if (entry_pc == 0x000AC294u || entry_pc == 0x000AC2A6u) {
        r->pc = 0x000AC31Au;
        return 0;
    }
    r->d[0] = rd32(m, r->a[7]);                         /* 0x0AC31A movem.l (a7)+,d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                      /* 0x0AC31E rts */
    return 0;
}
