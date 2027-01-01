/* ROM 0x0AD2D4: update and draw mode-2 playfield ceiling bar, chain/pulley sprites, and drop/rise motion. */
#include "pb_auto.h"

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

    wr8(m, a0, (uint8_t)(rd8(m, a0) & ~0x04u));         /* 0x0AE0EC */
    a1 = rd32(m, 0x000C80DCu + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[2] * 4)); /* 0x0AE0F0..0x0AE0F6 */
    d2w = rd16(m, a1);                                  /* 0x0AE0FA */
    a1 += 2u;
    if (d2w == 0xFFFFu) {                               /* 0x0AE0FC..0x0AE100 */
        r->d[2] = (uint32_t)(uint16_t)((uint16_t)rd8(m, a0 + 2u) - 1u + 0x0108u);
    } else {
        r->d[2] = set_word(r->d[2], d2w);
    }

    d0b = rd8(m, a1++);                                 /* 0x0AE112..0x0AE114 */
    if (d0b == 0u) {                                    /* 0x0AE116 */
        r->d[2] = set_word(r->d[2], 0xFFFFu);           /* 0x0AE118 */
    } else {
        d1b = rd8(m, a1++);                             /* 0x0AE11E */
        if (d1b == 0u || d1b <= rd8(m, a0 + 7u)) {      /* 0x0AE120..0x0AE128 */
            wr8(m, a0 + 7u, 0u);
            wr8(m, a0 + 6u, (uint8_t)(rd8(m, a0 + 6u) + 1u));
        } else {
            wr8(m, a0 + 7u, (uint8_t)(rd8(m, a0 + 7u) + 1u));
        }
        if (d0b <= rd8(m, a0 + 6u)) {                   /* 0x0AE138..0x0AE13E */
            wr8(m, a0 + 7u, 0u);
            wr8(m, a0 + 6u, 0u);
            wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x04u));
        }
        a1 = rd32(m, a1 + (uint32_t)rd8(m, a0 + 6u) * 4u); /* 0x0AE14E..0x0AE152 */
    }

    r->a[1] = a1;
    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x0AE156 movem.l (a7)+,d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                      /* 0x0AE15A rts */
    return 0;
}

/* ROM 0x0AD798: pick chain/ceiling sprite table index D2.w from 0x41F77E and step animation via sub_0AE0E8. */
static int sub_0AD798(const f3mem_t *m, f3regs_t *r)
{
    uint16_t v = rd16(m, 0x0041F77Eu);
    uint16_t d2w;

    switch (v) {                                        /* 0x0AD798..0x0AD7F8 */
    case 1u:  d2w = 0x0060u; break;
    case 3u:  d2w = 0x0067u; break;
    case 6u:  d2w = 0x0061u; break;
    case 8u:  d2w = 0x0062u; break;
    case 10u: d2w = 0x0063u; break;
    case 12u: d2w = 0x0064u; break;
    default:  d2w = 0x005Fu; break;
    }
    r->d[2] = set_word(r->d[2], d2w);
    return sub_0AE0E8(m, r);                            /* 0x0AD7FC jmp $ae0e8 */
}

/* ROM 0x0AD544: update the 8 orbiting/falling ceiling-chain particles at 0x41F090..0x41F10F. */
static int sub_0AD544(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d3w = (uint16_t)((uint16_t)r->d[0] - 6u);  /* 0x0AD544..0x0AD546 */
    uint32_t a0 = 0x0041F090u;                          /* 0x0AD54A */
    uint16_t d1w = 7u;                                  /* 0x0AD550 */
    uint16_t st = rd16(m, 0x0041F772u);

    r->d[3] = set_word(r->d[3], d3w);

    for (;;) {
        r->d[1] = set_word(r->d[1], d1w);
        r->a[0] = a0;
        r->a[7] -= 16u;                                 /* 0x0AD554 movem.l d1-d3/a0,-(a7) */
        wr32(m, r->a[7] + 0u, r->d[1]);
        wr32(m, r->a[7] + 4u, r->d[2]);
        wr32(m, r->a[7] + 8u, r->d[3]);
        wr32(m, r->a[7] + 12u, r->a[0]);

        if (st == 4u || st == 5u) {                     /* 0x0AD558..0x0AD56A */
            int16_t dx = (int16_t)(int8_t)rd8(m, a0 + 2u); /* 0x0AD56C..0x0AD570 */
            uint8_t idx = rd8(m, a0 + 3u);              /* 0x0AD576..0x0AD578 */
            int16_t dy = (int16_t)(int8_t)rd8(m, 0x000AD61Cu + idx); /* 0x0AD57C..0x0AD586 */
            uint16_t y = (uint16_t)(rd16(m, a0 + 0xEu) + (uint16_t)dy);

            wr16(m, a0 + 0xCu, (uint16_t)(rd16(m, a0 + 0xCu) + (uint16_t)dx)); /* 0x0AD572 */
            wr16(m, a0 + 0xEu, y);                      /* 0x0AD588 */
            if (y >= 0x0100u) {                         /* 0x0AD58C..0x0AD592 */
                wr16(m, a0 + 0xEu, 0x0100u);            /* 0x0AD596..0x0AD59C */
            } else {
                wr8(m, a0 + 3u, (uint8_t)(idx + 1u));   /* 0x0AD5A0..0x0AD5A6 */
            }
            r->d[1] = (uint32_t)(uint16_t)dy;
            r->a[1] = 0x000AD61Cu;
        } else {
            uint8_t ang = (uint8_t)(rd8(m, a0 + 1u) + 1u); /* 0x0AD5AA..0x0AD5AC */
            int16_t off0, off1;
            uint32_t d0l, d1l;
            uint16_t x, y;

            wr8(m, a0 + 1u, ang);
            off0 = (int16_t)((int16_t)(int8_t)ang * 4); /* 0x0AD5B2..0x0AD5BA */
            off1 = (int16_t)(off0 - 0x0100);            /* 0x0AD5BC..0x0AD5BE */
            d1l = rd32(m, (uint32_t)((int32_t)0x0000A65C + (int32_t)off1)) >> 8; /* 0x0AD5C2..0x0AD5D2 */
            d0l = rd32(m, (uint32_t)((int32_t)0x0000A65C + (int32_t)off0)) >> 8;
            d0l = ((uint32_t)((int32_t)0x20 * (int32_t)(int16_t)(uint16_t)d0l)) >> 8; /* 0x0AD5D4..0x0AD5DA */
            x = (uint16_t)d0l;
            if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {  /* 0x0AD5DC..0x0AD5E4 */
                x = (uint16_t)(x + 0x0025u);            /* 0x0AD5E6..0x0AD5EA */
            } else {
                x = (uint16_t)(x + 0x010Du);            /* 0x0AD5EC */
            }
            wr16(m, a0 + 0xCu, x);                      /* 0x0AD5F0 */

            d1l = ((uint32_t)((int32_t)0x20 * (int32_t)(int16_t)(uint16_t)d1l)) >> 8; /* 0x0AD5F4..0x0AD5F6 */
            d1l >>= 1;                                  /* 0x0AD5F8 */
            y = (uint16_t)((uint16_t)d1l + d3w + 0x0038u); /* 0x0AD5FA..0x0AD5FC */
            wr16(m, a0 + 0xEu, y);                      /* 0x0AD600 */
            wr16(m, a0 + 8u, 0u);                       /* 0x0AD604 */
            wr16(m, a0 + 0xAu, 0u);                     /* 0x0AD608 */

            r->d[0] = set_word(d0l, x);
            r->d[1] = set_word(d1l, y);
            r->d[2] = set_word(r->d[2], 0x0020u);
            r->a[1] = 0x0000A65Cu;
        }

        r->d[1] = rd32(m, r->a[7] + 0u);                /* 0x0AD60C movem.l (a7)+,d1-d3/a0 */
        r->d[2] = rd32(m, r->a[7] + 4u);
        r->d[3] = rd32(m, r->a[7] + 8u);
        r->a[0] = rd32(m, r->a[7] + 12u);
        r->a[7] += 16u;

        a0 += 0x10u;                                    /* 0x0AD610 */
        d1w = (uint16_t)((uint16_t)r->d[1] - 1u);       /* 0x0AD616 dbra d1,$ad554 */
        if (d1w == 0xFFFFu)
            break;
    }

    r->d[1] = set_word(r->d[1], d1w);
    r->a[0] = a0;
    r->a[7] += 4u;                                      /* 0x0AD61A rts */
    return 0;
}

/* ROM 0x0AD750: draw upper-half ceiling-chain sprites (offset+1 >= 0x80 and Y != 0x100) with attr 1. */
static int sub_0AD750(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x0041F090u;                          /* 0x0AD750 */
    uint16_t d0w = 7u;                                  /* 0x0AD756 */

    for (;;) {
        r->a[0] = a0;
        r->d[0] = set_word(r->d[0], d0w);
        if (rd8(m, a0 + 1u) >= 0x80u && rd16(m, a0 + 0xEu) != 0x0100u) { /* 0x0AD75A..0x0AD768 */
            push_long(m, r, 0x000AD76Eu);               /* 0x0AD76A bsr.w $ad798 */
            sub_0AD798(m, r);

            push_word(m, r, 1u);                        /* 0x0AD76E */
            push_word(m, r, (uint16_t)r->d[2]);         /* 0x0AD772 */
            push_word(m, r, rd16(m, a0 + 0xEu));        /* 0x0AD774 */
            push_word(m, r, rd16(m, a0 + 0xCu));        /* 0x0AD778 */
            push_word(m, r, 0u);                        /* 0x0AD77C */
            push_long(m, r, r->a[1]);                   /* 0x0AD780 */
            push_long(m, r, 0x000AD788u);               /* 0x0AD782 jsr $2a70 */
            if (Pb_002A70(m, r) < 0)
                return -1;
            r->a[7] += 14u;                             /* 0x0AD788 */
        }
        a0 += 0x10u;                                    /* 0x0AD78C */
        d0w = (uint16_t)(d0w - 1u);                     /* 0x0AD792 dbra d0,$ad75a */
        if (d0w == 0xFFFFu)
            break;
    }

    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], d0w);
    r->a[7] += 4u;                                      /* 0x0AD796 rts */
    return 0;
}

static int draw_sprite_002A70(const f3mem_t *m, f3regs_t *r,
                              uint16_t w5, uint16_t w4, uint16_t w3,
                              uint16_t w2, uint16_t w1, uint32_t l0, uint32_t ret)
{
    push_word(m, r, w5);
    push_word(m, r, w4);
    push_word(m, r, w3);
    push_word(m, r, w2);
    push_word(m, r, w1);
    push_long(m, r, l0);
    push_long(m, r, ret);
    if (Pb_002A70(m, r) < 0)
        return -1;
    r->a[7] += 14u;
    return 0;
}

int Pb_0AD2D4(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w, d1w, d2w;
    uint32_t d1l, a0;

    if (rd16(m, 0x0041F76Eu) != 2u) {                  /* 0x0AD2D4..0x0AD2DC */
        r->a[7] += 4u;                                  /* 0x0AD524 rts */
        return 0;
    }

    r->a[7] -= 36u;                                     /* 0x0AD2E0 movem.l d0-d3/a0-a4,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->a[0]);
    wr32(m, r->a[7] + 20u, r->a[1]);
    wr32(m, r->a[7] + 24u, r->a[2]);
    wr32(m, r->a[7] + 28u, r->a[3]);
    wr32(m, r->a[7] + 32u, r->a[4]);

    d0w = (uint16_t)(rd8(m, 0x0041F829u) - 9u);         /* 0x0AD2E4..0x0AD2EC */
    d1w = rd16(m, 0x0041F7E0u);                         /* 0x0AD2F0 */
    if (d1w >= 2u)                                      /* 0x0AD2F6..0x0AD2FA */
        d1w = (uint16_t)(d1w - 2u);                     /* 0x0AD2FC */
    d1l = set_word(r->d[1], d1w);
    if (d1w >= d0w) {                                   /* 0x0AD300..0x0AD302 */
        d1w = 0x0080u;                                  /* 0x0AD304..0x0AD308 */
        d1l = set_word(d1l, d1w);
    } else {
        d2w = 0x0080u;                                  /* 0x0AD30A */
        r->d[2] = set_word(r->d[2], d2w);
        d1l = (uint32_t)d1w * (uint32_t)d2w;            /* 0x0AD30E mulu.w d2,d1 */
        if (d0w != 0u) {                                /* 0x0AD310 divu.w d0,d1 */
            uint32_t q = d1l / d0w;
            if (q <= 0xFFFFu) {
                uint32_t rem = d1l % d0w;
                d1l = (rem << 16) | q;
                d1w = (uint16_t)q;
            }
        }
    }

    d0w = (uint16_t)(0x0098u - d1w);                    /* 0x0AD312..0x0AD316 */
    wr16(m, 0x0041F802u, d0w);                          /* 0x0AD318 */

    r->d[0] = (uint32_t)d0w;                            /* upper word 0 from moveq #0,d0 at 0AD2E4 */
    r->d[1] = d1l;
    push_long(m, r, r->d[0]);                           /* 0x0AD31E movem.l d0,-(a7) */
    push_long(m, r, 0x000AD326u);                       /* 0x0AD322 bsr.w $ad544 */
    sub_0AD544(m, r);
    push_long(m, r, 0x000AD32Au);                       /* 0x0AD326 bsr.w $ad750 */
    if (sub_0AD750(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7]);                         /* 0x0AD32A movem.l (a7)+,d0 */
    r->a[7] += 4u;
    push_long(m, r, r->d[0]);                           /* 0x0AD32E movem.l d0,-(a7) */

    if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {          /* 0x0AD332..0x0AD33A btst.b #$7,$41f83e ; bne.w $ad3f8 */
        if (draw_sprite_002A70(m, r, 0u, 0x0100u, 0x0010u, 0x001Eu, 0u, 0x00024054u, 0x000AD35Eu) < 0) /* 0x0AD33E..0x0AD35E */
            return -1;
        d0w = (uint16_t)r->d[0];
        if (rd16(m, 0x0041F772u) == 1u) {               /* 0x0AD362..0x0AD36A */
            uint8_t cur = rd8(m, 0x0041F879u);          /* 0x0AD36C..0x0AD36E */
            d0w = cur;
            d1w = (uint16_t)(rd16(m, 0x0041F802u) + 1u); /* 0x0AD374..0x0AD37A */
            r->d[0] = (uint32_t)d0w;
            r->d[1] = set_word(r->d[1], d1w);
            if (d0w >= d1w)                             /* 0x0AD37E..0x0AD380 */
                wr8(m, 0x0041F879u, (uint8_t)(cur - 2u)); /* 0x0AD382 */
        }
        if (draw_sprite_002A70(m, r, 0u, 0x0130u, d0w, 0x0026u, 0u, 0x0002401Eu, 0x000AD3A8u) < 0) /* 0x0AD38A..0x0AD3A8 */
            return -1;
        if (draw_sprite_002A70(m, r, 0u, 0x0100u, 0x0008u, 0x0018u, 0u, 0x00023FF6u, 0x000AD3CCu) < 0) /* 0x0AD3AC..0x0AD3CC */
            return -1;
        if (draw_sprite_002A70(m, r, 0u, 0x0101u, 0x00D8u, 0x0018u, 0u, 0x00024010u, 0x000AD3F0u) < 0) /* 0x0AD3D0..0x0AD3F4 */
            return -1;
    } else {
        if (draw_sprite_002A70(m, r, 0u, 0x0100u, 0x0010u, 0x0106u, 0u, 0x00024054u, 0x000AD418u) < 0) /* 0x0AD3F8..0x0AD418 */
            return -1;
        d0w = (uint16_t)r->d[0];
        if (rd16(m, 0x0041F772u) == 1u) {               /* 0x0AD41C..0x0AD424 */
            uint8_t cur = rd8(m, 0x0041F879u);          /* 0x0AD426..0x0AD428 */
            d0w = cur;
            d1w = (uint16_t)(rd16(m, 0x0041F802u) + 1u); /* 0x0AD42E..0x0AD434 */
            r->d[0] = (uint32_t)d0w;
            r->d[1] = set_word(r->d[1], d1w);
            if (d0w >= d1w)                             /* 0x0AD438..0x0AD43A */
                wr8(m, 0x0041F879u, (uint8_t)(cur - 2u)); /* 0x0AD43C */
        }
        if (draw_sprite_002A70(m, r, 0u, 0x0130u, d0w, 0x010Eu, 0u, 0x0002401Eu, 0x000AD462u) < 0) /* 0x0AD444..0x0AD462 */
            return -1;
        if (draw_sprite_002A70(m, r, 0u, 0x0100u, 0x0008u, 0x0100u, 0u, 0x00023FF6u, 0x000AD486u) < 0) /* 0x0AD466..0x0AD486 */
            return -1;
        if (draw_sprite_002A70(m, r, 0u, 0x0101u, 0x00D8u, 0x0100u, 0u, 0x00024010u, 0x000AD4AAu) < 0) /* 0x0AD48A..0x0AD4AA */
            return -1;
    }

    r->d[0] = rd32(m, r->a[7]);                         /* 0x0AD4AE movem.l (a7)+,d0 */
    r->a[7] += 4u;

    {
        uint16_t st = rd16(m, 0x0041F772u);             /* 0x0AD4B2..0x0AD4C4 */
        if (st == 4u || st == 5u) {
            uint8_t idx = rd8(m, 0x0041F879u);          /* 0x0AD4DE..0x0AD4E0 */
            int16_t dy;
            a0 = ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u)
                ? 0x00413410u                           /* 0x0AD4C6..0x0AD4D6 */
                : 0x00413510u;                          /* 0x0AD4D8 */
            dy = (int16_t)rd16(m, 0x000AD66Cu + (uint32_t)idx * 2u); /* 0x0AD4E6..0x0AD4EE */
            d0w = (uint16_t)(rd16(m, 0x0041F802u) + (uint16_t)dy); /* 0x0AD4F2..0x0AD4F8 */
            if (dy >= 0 && d0w >= 0x0098u) {            /* 0x0AD4FA..0x0AD502 */
                d0w = 0x0098u;                          /* 0x0AD506 */
                wr8(m, a0 + 0x56u, 8u);                 /* 0x0AD50A..0x0AD510 */
            } else {
                wr8(m, 0x0041F879u, (uint8_t)(idx + 1u)); /* 0x0AD512 */
            }
            wr16(m, 0x0041F802u, d0w);                  /* 0x0AD51A */
        }
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x0AD520 movem.l (a7)+,d0-d3/a0-a4 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[0] = rd32(m, r->a[7] + 16u);
    r->a[1] = rd32(m, r->a[7] + 20u);
    r->a[2] = rd32(m, r->a[7] + 24u);
    r->a[3] = rd32(m, r->a[7] + 28u);
    r->a[4] = rd32(m, r->a[7] + 32u);
    r->a[7] += 36u;
    r->a[7] += 4u;                                      /* 0x0AD524 rts */
    return 0;
}
