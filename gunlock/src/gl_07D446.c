/* ROM 0x07D446: update turret/gunship enemy velocity, screen coords, depth scale, state handler *(A4+0x84), hitboxes, and wing sub-parts *(A4+0xA4) / *(A4+0xE4). */
#include "gl_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t v)
{
    return (reg & 0xFFFFFF00u) | v;
}

/* ROM 0x04B4F0: aim toward active player via Gl_00A6EA. */
static int sGl_04B4F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint8_t d2b = rd8(m, a5 - 0x34EFu);                 /* 0x04B4F6 move.b -$34ef(a5), d2 */
    uint32_t a1;

    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x24u); /* 0x04B4F0 movem.w $24(a4), d0-d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x26u);
    r->d[2] = set_byte(r->d[2], d2b);

    if ((d2b & 0x02u) == 0u) {                          /* 0x04B4FA..0x04B4FE */
        a1 = a5 - 0x34ECu;                              /* 0x04B552 */
    } else if ((d2b & 0x01u) == 0u) {                   /* 0x04B500..0x04B504 */
        a1 = a5 - 0x33ECu;                              /* 0x04B56E */
    } else {
        /* 0x04B506..0x04B550 (2-player branch, no capture reaches it yet, not counted) */
        return -1;
    }

    r->a[1] = a1;
    r->d[2] = (uint32_t)((int32_t)rd32(m, a1 + 0x18u) >> 5); /* 0x04B556..0x04B55C */
    r->d[3] = (uint32_t)((int32_t)rd32(m, a1 + 0x1Cu) >> 5); /* 0x04B55E */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + rd16(m, a1 + 0x24u))); /* 0x04B560 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + rd16(m, a1 + 0x26u))); /* 0x04B564 */
    return Gl_00A6EA(m, r);                             /* 0x04B568/0x04B584 jmp $a6ea.l */
}

/* ROM 0x04B6BC: quantize angle D0 to 8-step/4-step with hysteresis against D1. */
static int sGl_04B6BC(const f3mem_t *m, f3regs_t *r)
{
    uint8_t d0b = (uint8_t)(((uint8_t)r->d[0] + 2u) & 0xFCu); /* 0x04B6BC..0x04B6BE */
    uint8_t d1b = (uint8_t)r->d[1];
    uint8_t bit2 = d0b & 0x04u;                         /* 0x04B6C2 bclr.b #$2, d0 */

    (void)m;
    d0b &= (uint8_t)~0x04u;
    r->d[0] = set_byte(r->d[0], d0b);
    if (bit2 != 0u) {                                   /* 0x04B6C6 beq.b $4b6da */
        int8_t diff = (int8_t)(d0b - d1b);              /* 0x04B6C8..0x04B6CA */
        if (diff < 0) {                                 /* 0x04B6CC bpl.b $4b6d0 */
            diff = (int8_t)(-diff);                     /* 0x04B6CE neg.b d2 */
        }
        r->d[2] = set_byte(r->d[2], (uint8_t)diff);
        if ((uint8_t)diff <= 8u) {                      /* 0x04B6D0..0x04B6D4 */
            r->d[0] = set_byte(r->d[0], d1b);           /* 0x04B6D6 move.b d1, d0 */
            r->a[7] += 4u;                              /* 0x04B6D8 rts */
            return 0;
        }
    }
    r->d[1] = set_byte(r->d[1], d0b);                   /* 0x04B6DA move.b d0, d1 */
    r->a[7] += 4u;                                      /* 0x04B6DC rts */
    return 0;
}

/* ROM 0x048FA0: look up 2D offset pair (D0, D1) from angle D0 and radius D1 in octant table at 0x049078. */
static int sGl_048FA0(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d2w = d1w;                                 /* 0x048FA0 move.w d1, d2 */
    uint16_t d0w;
    uint8_t ang;
    uint16_t oct;
    uint32_t a0, x, y;

    d1w = (uint16_t)((((d1w << 2) + d2w) & 0xFFFFu) << 3); /* 0x048FA2..0x048FA6 */
    ang = (uint8_t)((uint8_t)r->d[0] + 4u);             /* 0x048FA8 addq.b #$4, d0 */
    d0w = (uint16_t)((((uint16_t)r->d[0] & 0xFF00u) | ang) & 0x00F8u); /* 0x048FAA andi.w #$f8, d0 */
    oct = d0w >> 5;                                     /* 0x048FAE..0x048FB0 */

    switch (oct) {                                      /* 0x048FB2 jmp ([$48fb8, pc, d2.w * 4]) */
    case 0u:
        d0w = (uint16_t)(d0w + d1w);                    /* 0x048FD8 */
        a0 = 0x00049078u + (uint32_t)(int16_t)d0w;      /* 0x048FDA */
        x = rd32(m, a0); y = rd32(m, a0 + 4u); a0 += 4u;
        break;
    case 1u:
        ang = (uint8_t)(-(int8_t)(uint8_t)d0w + 0x40);  /* 0x048FE6..0x048FE8 */
        d0w = (uint16_t)((d0w & 0xFF00u) | ang) + d1w;  /* 0x048FEC */
        a0 = 0x00049078u + (uint32_t)(int16_t)d0w;      /* 0x048FEE */
        y = rd32(m, a0); x = rd32(m, a0 + 4u); a0 += 4u;
        break;
    case 2u:
        ang = (uint8_t)((uint8_t)d0w - 0x40u);          /* 0x048FFA */
        d0w = (uint16_t)((d0w & 0xFF00u) | ang) + d1w;
        a0 = 0x00049078u + (uint32_t)(int16_t)d0w;      /* 0x049000 */
        y = rd32(m, a0); x = (uint32_t)(-(int32_t)rd32(m, a0 + 4u)); a0 += 4u;
        break;
    case 3u:
        ang = (uint8_t)(-(int8_t)(uint8_t)d0w + 0x80);  /* 0x04900E..0x049010 */
        d0w = (uint16_t)((d0w & 0xFF00u) | ang) + d1w;
        a0 = 0x00049078u + (uint32_t)(int16_t)d0w;      /* 0x049016 */
        x = (uint32_t)(-(int32_t)rd32(m, a0)); y = rd32(m, a0 + 4u); a0 += 4u;
        break;
    case 4u:
        ang = (uint8_t)((uint8_t)d0w - 0x80u);          /* 0x049024 */
        d0w = (uint16_t)((d0w & 0xFF00u) | ang) + d1w;
        a0 = 0x00049078u + (uint32_t)(int16_t)d0w;      /* 0x04902A */
        x = (uint32_t)(-(int32_t)rd32(m, a0)); y = (uint32_t)(-(int32_t)rd32(m, a0 + 4u)); a0 += 4u;
        break;
    case 5u:
        ang = (uint8_t)(-(int8_t)(uint8_t)d0w + 0xC0);  /* 0x04903A..0x04903C */
        d0w = (uint16_t)((d0w & 0xFF00u) | ang) + d1w;
        a0 = 0x00049078u + (uint32_t)(int16_t)d0w;      /* 0x049042 */
        y = (uint32_t)(-(int32_t)rd32(m, a0)); x = (uint32_t)(-(int32_t)rd32(m, a0 + 4u)); a0 += 4u;
        break;
    case 6u:
        ang = (uint8_t)((uint8_t)d0w - 0xC0u);          /* 0x049052 */
        d0w = (uint16_t)((d0w & 0xFF00u) | ang) + d1w;
        a0 = 0x00049078u + (uint32_t)(int16_t)d0w;      /* 0x049058 */
        y = (uint32_t)(-(int32_t)rd32(m, a0)); x = rd32(m, a0 + 4u); a0 += 4u;
        break;
    default: /* 7u */
        ang = (uint8_t)(-(int8_t)(uint8_t)d0w);         /* 0x049066 */
        d0w = (uint16_t)((d0w & 0xFF00u) | ang) + d1w;
        a0 = 0x00049078u + (uint32_t)(int16_t)d0w;      /* 0x04906A */
        x = rd32(m, a0); y = (uint32_t)(-(int32_t)rd32(m, a0 + 4u)); a0 += 4u;
        break;
    }

    r->a[0] = a0;
    r->d[0] = x;
    r->d[1] = y;
    r->d[2] = set_word(r->d[2], oct);
    r->a[7] += 4u;                                      /* rts */
    return 0;
}

/* ROM 0x049E78: draw muzzle/charge effect for A3 slot with D7=2. */
static int sGl_049E78(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a5 = r->a[5];
    uint16_t d5w;

    r->d[7] = 2u;                                       /* 0x049E78 moveq #$2, d7 */
    if ((int8_t)rd8(m, a3 + 1u) < 0) {                  /* 0x049E88..0x049E8C */
        r->a[7] += 4u;
        return 0;
    }
    if (rd8(m, a5 - 0x34EFu) == 0u || rd8(m, a5 - 0x5CE4u) != 0u) { /* 0x049E8E..0x049E98 */
        wr16(m, a3 + 1u, 0xFFFFu);                      /* 0x049E80 */
        r->a[7] += 4u;
        return 0;
    }
    {
        uint8_t b = (uint8_t)(rd8(m, a3 + 1u) - 1u);    /* 0x049E9A subq.b #$1, $1(a3) */
        wr8(m, a3 + 1u, b);
        if ((int8_t)b < 0) {                            /* 0x049E9E bmi.b $49e86 */
            r->a[7] += 4u;
            return 0;
        }
        d5w = (uint16_t)b;                              /* 0x049EA2..0x049EA4 */
    }
    if (d5w > 0x11u) {                                  /* 0x049EA8..0x049EAC */
        d5w = (uint16_t)((d5w & 1u) + 0x12u);           /* 0x049EAE..0x049EB2 */
    }
    d5w = rd16(m, 0x00049F26u + (uint32_t)(int16_t)d5w * 2u); /* 0x049EB6 */
    r->d[3] = 0x0Cu;                                    /* 0x049EA0 */
    r->d[5] = (uint32_t)d5w;
    r->a[0] = rd32(m, 0x00049F1Au + 2u * 4u);           /* 0x049EBC */
    {
        uint16_t anim = (uint16_t)(rd16(m, a3 + 2u) + 1u); /* 0x049EC2 */
        if (anim >= 0x0Au) {                            /* 0x049EC6..0x049ECC */
            anim = 0u;                                  /* 0x049ECE */
        }
        wr16(m, a3 + 2u, anim);
    }
    if (rd8(m, a3) == 0u) {                             /* 0x049ED2..0x049ED4 */
        push_long(m, r, r->d[1]);                       /* 0x049ED6 movem.l d0-d1, -(a7) */
        push_long(m, r, r->d[0]);
        push_long(m, r, 0x00049EE0u);                   /* 0x049EDA jsr $2d184.l */
        if (Gl_02D184(m, r) < 0)
            return -1;
        r->d[0] = rd32(m, r->a[7]);                     /* 0x049EE0 movem.l (a7)+, d0-d1 */
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        r->d[3] = 0x0Cu;                                /* 0x049EE4 */
        r->d[5] = set_word(r->d[5], rd16(m, a3 + 2u) >> 1); /* 0x049EE6..0x049EEA */
        r->a[0] = 0x000C0BF6u;                          /* 0x049EEC */
        return Gl_02D184(m, r);                         /* 0x049EF2 jmp $2d184.l */
    }
    /* 0x049EF8 (no capture reaches it yet, not counted) */
    return -1;
}

/* ROM 0x07D958..0x07DA5C / 0x07DCB8..0x07DD8E: left/right wing sprite + shadow tail. */
static int sGl_07D7B6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t st = rd32(m, a4 + 0xA4u);

    if (st == 0x0007D7B6u) {                            /* 0x07D7B6 */
        if (rd32(m, a4 + 0x14u) >= rd32(m, a4 + 0xC0u)) { /* 0x07D7BA..0x07D7BE */
            return -1;                                  /* 0x07D7C2 (no capture reaches it yet, not counted) */
        }
    } else {
        return -1;                                      /* other states (no capture reaches yet, not counted) */
    }

    r->a[0] = a4 + 0xA8u;                               /* 0x07D8D0 lea.l $a8(a4), a0 */
    push_long(m, r, 0x0007D8DAu);                       /* 0x07D8D4 jsr $307f8.l */
    if (Gl_0307F8(m, r) < 0)
        return -1;
    if ((uint16_t)r->d[1] != 0u) {                      /* 0x07D8DA beq.b $7d904 */
        uint16_t dmg = (uint16_t)r->d[1] & 0x3FFFu;     /* 0x07D8DC..0x07D8DE */
        if (rd8(m, a4 + 0x69u) != 0u) {                 /* 0x07D8E2 */
            dmg >>= 3;                                  /* 0x07D8E8 */
        }
        r->d[0] = set_word(r->d[0], dmg);
        {
            uint16_t hp = (uint16_t)(rd16(m, a4 + 0xA2u) - dmg); /* 0x07D8EA */
            wr16(m, a4 + 0xA2u, hp);
            if ((int16_t)hp < 0) {                      /* 0x07D8EE */
                return -1;                              /* 0x07DA5E (no capture reaches it yet, not counted) */
            }
        }
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0 && (int16_t)rd16(m, a4 + 0xACu) < 0) { /* 0x07D8F2..0x07D8FC */
            wr16(m, a4 + 0xACu, 1u);                    /* 0x07D8FE */
        }
    }

    {
        uint32_t d0 = rd32(m, a4 + 0x08u) - 0x4000u;    /* 0x07D904..0x07D90A */
        uint32_t d1 = rd32(m, a4 + 0x0Cu) + 0x1000u;    /* 0x07D910 */
        uint32_t d2 = rd32(m, a4 + 0x10u);
        uint16_t d3w = rd16(m, a4 + 0x46u);             /* 0x07D91C */
        uint16_t d5w;
        uint16_t mode;

        wr32(m, a4 + 0xC4u, d0);                        /* 0x07D916 movem.l d0-d2, $c4(a4) */
        wr32(m, a4 + 0xC8u, d1);
        wr32(m, a4 + 0xCCu, d2);
        r->d[0] = d0; r->d[1] = d1; r->d[2] = d2;

        if ((int16_t)rd16(m, a4 + 0xACu) >= 0) {        /* 0x07D920..0x07D924 */
            uint16_t flash = (uint16_t)(rd16(m, a4 + 0xACu) - 1u); /* 0x07D926 */
            wr16(m, a4 + 0xACu, flash);
            if ((int16_t)flash >= 0) {                  /* 0x07D92A */
                d3w = (uint16_t)((d3w & 0x00C0u) + 2u); /* 0x07D932..0x07D936 */
            }
        } else if ((int16_t)rd16(m, a4 + 0x3Au) >= 0) { /* 0x07D92C..0x07D930 */
            d3w = (uint16_t)((d3w & 0x00C0u) + 2u);
        }
        d5w = rd16(m, a4 + 0xAEu);                      /* 0x07D938 */
        r->d[3] = set_word(r->d[3], d3w);
        r->d[5] = set_word(r->d[5], d5w);
        r->a[0] = 0x000C3D0Eu;                          /* 0x07D93C */
        mode = rd16(m, a4 + 0x66u);                     /* 0x07D942 */
        if (mode == 1u) {                               /* 0x07D946 jmp ([$7d94c, pc, d0.w * 4]) */
            r->d[0] = set_word(r->d[0], mode);
            return Gl_07D986(m, r);                     /* 0x07D986 */
        }
        /* 0x07D958 / 0x07D9A2 (no capture reaches it yet, not counted) */
        return -1;
    }
}

/* ROM 0x07DAE8..0x07DD8E: right wing part. */
static int sGl_07DAE8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t st = rd32(m, a4 + 0xE4u);

    if (st == 0x0007DAE8u) {                            /* 0x07DAE8 */
        if (rd32(m, a4 + 0x14u) >= rd32(m, a4 + 0x100u)) { /* 0x07DAEC..0x07DAF0 */
            return -1;                                  /* 0x07DAF4 (no capture reaches it yet, not counted) */
        }
    } else {
        return -1;                                      /* other states (no capture reaches yet, not counted) */
    }

    r->a[0] = a4 + 0xE8u;                               /* 0x07DC02 lea.l $e8(a4), a0 */
    push_long(m, r, 0x0007DC0Cu);                       /* 0x07DC06 jsr $307f8.l */
    if (Gl_0307F8(m, r) < 0)
        return -1;
    if ((uint16_t)r->d[1] != 0u) {                      /* 0x07DC0C beq.b $7dc36 */
        uint16_t dmg = (uint16_t)r->d[1] & 0x3FFFu;     /* 0x07DC0E..0x07DC10 */
        if (rd8(m, a4 + 0x69u) != 0u) {                 /* 0x07DC14 */
            dmg >>= 3;                                  /* 0x07DC1A */
        }
        r->d[0] = set_word(r->d[0], dmg);
        {
            uint16_t hp = (uint16_t)(rd16(m, a4 + 0xE2u) - dmg); /* 0x07DC1C */
            wr16(m, a4 + 0xE2u, hp);
            if ((int16_t)hp < 0) {                      /* 0x07DC20 */
                return -1;                              /* 0x07DD90 (no capture reaches it yet, not counted) */
            }
        }
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0 && (int16_t)rd16(m, a4 + 0xECu) < 0) { /* 0x07DC24..0x07DC2E */
            wr16(m, a4 + 0xECu, 1u);                    /* 0x07DC30 */
        }
    }

    {
        uint32_t d0 = rd32(m, a4 + 0x08u) + 0x4000u;    /* 0x07DC36..0x07DC3C */
        uint32_t d1 = rd32(m, a4 + 0x0Cu) + 0x1000u;    /* 0x07DC42 */
        uint32_t d2 = rd32(m, a4 + 0x10u);
        uint16_t d3w = rd16(m, a4 + 0x46u);             /* 0x07DC4E */
        uint16_t d5w;
        uint16_t mode;

        wr32(m, a4 + 0x104u, d0);                       /* 0x07DC48 movem.l d0-d2, $104(a4) */
        wr32(m, a4 + 0x108u, d1);
        wr32(m, a4 + 0x10Cu, d2);
        r->d[0] = d0; r->d[1] = d1; r->d[2] = d2;

        if ((int16_t)rd16(m, a4 + 0xECu) >= 0) {        /* 0x07DC52..0x07DC56 */
            uint16_t flash = (uint16_t)(rd16(m, a4 + 0xECu) - 1u); /* 0x07DC58 */
            wr16(m, a4 + 0xECu, flash);
            if ((int16_t)flash >= 0) {                  /* 0x07DC5C */
                d3w = (uint16_t)((d3w & 0x00C0u) + 2u); /* 0x07DC64..0x07DC68 */
            }
        } else if ((int16_t)rd16(m, a4 + 0x3Au) >= 0) { /* 0x07DC5E..0x07DC62 */
            d3w = (uint16_t)((d3w & 0x00C0u) + 2u);
        }
        d5w = rd16(m, a4 + 0xEEu);                      /* 0x07DC6A */
        r->d[3] = set_word(r->d[3], d3w);
        r->d[5] = set_word(r->d[5], d5w);
        r->a[0] = 0x000C3D32u;                          /* 0x07DC6E */
        mode = rd16(m, a4 + 0x66u);                     /* 0x07DC74 */
        if (mode == 1u) {                               /* 0x07DC78 jmp ([$7dc7e, pc, d0.w * 4]) */
            r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u); /* 0x07DCB8 */
            r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
            push_long(m, r, 0x0007DCC4u);               /* 0x07DCBE jsr $2a514.l */
            if (Gl_02A514(m, r) < 0)
                return -1;
            r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x20u)); /* 0x07DCC4 */
            r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x08u)); /* 0x07DCC8 */
            wr16(m, a4 + 0x110u, (uint16_t)r->d[0]);    /* 0x07DCCC */
            wr16(m, a4 + 0x112u, (uint16_t)r->d[1]);
        } else {
            return -1;                                  /* other modes (no capture reaches yet, not counted) */
        }
    }

    if (rd8(m, a4 + 0x114u) != 0u) {                    /* 0x07DCEE (no capture reaches it yet, not counted) */
        return -1;
    }
    if (rd8(m, a4 + 0x115u) != 0u) {                    /* 0x07DD14 (no capture reaches it yet, not counted) */
        return -1;
    }

    if ((int16_t)rd16(m, a4 + 0x36u) >= 0) {            /* 0x07DD58..0x07DD5C */
        uint16_t hp = rd16(m, a4 + 0xE2u);              /* 0x07DD5E */
        r->d[2] = set_word(r->d[2], hp);
        if ((int16_t)hp >= 0 && rd32(m, a5 - 0x2960u) >= 0x40000u) { /* 0x07DD62..0x07DD6C */
            r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x110u); /* 0x07DD6E */
            r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x112u);
            r->d[2] = ((r->d[2] << 16) | (r->d[2] >> 16)); /* 0x07DD74 swap d2 */
            r->d[2] = set_word(r->d[2], 2u);            /* 0x07DD76 */
            r->d[3] = 3u;                               /* 0x07DD7A */
            r->d[4] = 0u;                               /* 0x07DD7C */
            r->d[5] = rd32(m, a4 + 0x104u);             /* 0x07DD7E */
            r->d[6] = rd32(m, a4 + 0x108u);
            r->d[7] = rd32(m, a4 + 0x10Cu);
            r->a[0] = a4 + 0xE8u;                       /* 0x07DD84 */
            push_long(m, r, 0x0007DD8Eu);               /* 0x07DD88 jsr $30446.l */
            if (Gl_030446(m, r) < 0)
                return -1;
        }
    }
    r->a[7] += 4u;                                      /* 0x07DD8E rts */
    return 0;
}

int Gl_07D446(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    int32_t d0s = (int32_t)r->d[0];
    int32_t d1s;
    uint16_t d2w;
    uint32_t next_pc;

    d0s -= (int32_t)rd32(m, a4 + 0x1Cu);                /* 0x07D446 sub.l $1c(a4), d0 */
    d0s >>= 4;                                          /* 0x07D44A asr.l #$4, d0 */
    d0s += (int32_t)rd32(m, a4 + 0x1Cu);                /* 0x07D44C add.l d0, $1c(a4) */
    wr32(m, a4 + 0x1Cu, (uint32_t)d0s);
    d0s = (int32_t)rd32(m, a4 + 0x1Cu);                 /* 0x07D450 move.l $1c(a4), d0 */
    wr32(m, a4 + 0x14u, rd32(m, a4 + 0x14u) + (uint32_t)d0s); /* 0x07D454 add.l d0, $14(a4) */
    d0s = (int32_t)(rd32(m, a4 + 0x14u) - rd32(m, a5 - 0x2964u)); /* 0x07D458..0x07D45C */
    wr32(m, a4 + 0x0Cu, (uint32_t)d0s);                 /* 0x07D460 move.l d0, $c(a4) */

    d0s = (int32_t)rd32(m, a4 + 0x08u) >> 9;            /* 0x07D464..0x07D46C */
    d1s = (int32_t)rd32(m, a4 + 0x0Cu) >> 9;            /* 0x07D46E */
    d2w = rd16(m, a4 + 0x66u);                          /* 0x07D470 move.w $66(a4), d2 */
    if (d2w != 0u) {                                    /* 0x07D474 beq.b $7d492 */
        if (d2w == 1u) {                                /* 0x07D476..0x07D47A */
            d1s = (int32_t)set_word((uint32_t)d1s, (uint16_t)((uint16_t)d1s - rd16(m, a5 - 0x4102u))); /* 0x07D47C */
        } else {
            d1s = (int32_t)set_word((uint32_t)d1s, (uint16_t)((uint16_t)d1s - rd16(m, a5 - 0x4702u))); /* 0x07D488 */
        }
        wr16(m, a4 + 0x48u, (uint16_t)d0s);             /* 0x07D480/0x07D48C movem.w d0-d1, $48(a4) */
        wr16(m, a4 + 0x4Au, (uint16_t)d1s);
    }

    d0s = (int32_t)rd32(m, a4 + 0x10u) >> 8;            /* 0x07D492..0x07D496 */
    d0s = (int32_t)set_word((uint32_t)d0s, (uint16_t)((uint16_t)d0s + 0x0100u)); /* 0x07D498 */
    {
        uint32_t a0 = 0x0002EE74u;                      /* 0x07D49C */
        uint8_t b = rd8(m, a0 + (uint32_t)(int16_t)(uint16_t)d0s); /* 0x07D4A2 */
        int8_t sb = (int8_t)(b - 0x80u);                /* 0x07D4A6 */
        if (sb < 0) {                                   /* 0x07D4AA */
            sb = 0;                                     /* 0x07D4AC */
        }
        d0s = (int32_t)set_byte((uint32_t)d0s, (uint8_t)sb);
        wr8(m, a4 + 0x44u, (uint8_t)sb);                /* 0x07D4AE */
        r->a[0] = a0;
    }

    r->d[0] = (uint32_t)d0s;
    r->d[1] = (uint32_t)d1s;
    r->d[2] = set_word(9u, d2w);                        /* d2 high word was 0 from moveq #9, d2 */

    next_pc = rd32(m, a4 + 0x84u);                      /* 0x07D4B2 jmp ([$84, a4]) */
    if (next_pc == 0x0007D4B8u) {
        uint8_t d2b;
        if (rd8(m, a4 + 0x96u) != 0u) {                 /* 0x07D4B8..0x07D4BC (no capture reaches it yet, not counted) */
            d2b = 0xC0u;
        } else {
            uint8_t diff;
            push_long(m, r, 0x0007D4CAu);               /* 0x07D4C4 jsr $4b4f0.l */
            if (sGl_04B4F0(m, r) < 0)
                return -1;
            d2b = (uint8_t)r->d[0];                     /* 0x07D4CA move.b d0, d2 */
            diff = (uint8_t)(d2b - 0xC0u);              /* 0x07D4CC */
            if ((int8_t)diff >= 0) {                    /* 0x07D4D0..0x07D4D2 */
                if ((int8_t)diff > 0x20) {              /* 0x07D4D4..0x07D4D8 */
                    d2b = 0xE0u;                        /* 0x07D4DA */
                }
            } else if ((int8_t)diff < (int8_t)0xE0u) {  /* 0x07D4E0..0x07D4E4 */
                d2b = 0xA0u;                            /* 0x07D4E6 */
            }
            r->d[0] = set_byte(r->d[0], diff);
        }
        r->d[2] = set_byte(r->d[2], d2b);
        r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x92u)); /* 0x07D4EA */
        r->d[1] = set_word(r->d[1], 0x0180u);           /* 0x07D4EE */
        push_long(m, r, 0x0007D4F8u);                   /* 0x07D4F2 jsr $3a982.l */
        if (Gl_03A982(m, r) < 0)
            return -1;
        wr16(m, a4 + 0x92u, (uint16_t)r->d[0]);         /* 0x07D4F8 */
        r->d[0] = set_byte(r->d[0], rd8(m, a4 + 0x92u)); /* 0x07D4FC */
        r->d[1] = set_byte(r->d[1], rd8(m, a4 + 0x94u)); /* 0x07D500 */
        push_long(m, r, 0x0007D50Au);                   /* 0x07D504 jsr $4b6bc.l */
        sGl_04B6BC(m, r);
        wr8(m, a4 + 0x90u, (uint8_t)r->d[0]);           /* 0x07D50A */
        wr8(m, a4 + 0x94u, (uint8_t)r->d[1]);           /* 0x07D50E */
        {
            uint8_t idx = (uint8_t)(((uint8_t)r->d[0] - 0xA0u) >> 3); /* 0x07D512..0x07D516 */
            r->d[0] = idx;                              /* 0x07D518 andi.w #$ff, d0 (move.b sets low byte) */
            wr16(m, a4 + 0x8Cu, idx);                   /* 0x07D51C */
        }
        if (rd8(m, a4 + 0x96u) == 0u) {                 /* 0x07D520..0x07D524 */
            uint16_t cnt = (uint16_t)(rd16(m, a4 + 0x80u) - 1u); /* 0x07D528 */
            wr16(m, a4 + 0x80u, cnt);
            if ((int16_t)cnt < 0) {                     /* 0x07D52C bpl.w $7d5f2 */
                wr32(m, a4 + 0x84u, 0x0007D552u);       /* 0x07D530 */
                {
                    uint16_t t = (uint16_t)(-(int16_t)(rd16(m, a5 - 0x5CF0u) >> 1) + 0x20); /* 0x07D538..0x07D540 */
                    r->d[0] = set_word(r->d[0], t);
                    wr16(m, a4 + 0x80u, t);             /* 0x07D544 */
                }
                r->a[3] = a4 + 0x120u;                  /* 0x07D548 */
                /* 0x07D54C jsr $49e5c.l */
                wr8(m, r->a[3], 0u);
                wr8(m, r->a[3] + 1u, (uint8_t)r->d[0]);
                wr16(m, r->a[3] + 2u, 0u);
                goto state_07D552;                      /* fall through to 0x07D552 */
            }
        }
    } else if (next_pc == 0x0007D552u) {
state_07D552:
        {
            uint16_t cnt = (uint16_t)(rd16(m, a4 + 0x80u) - 1u); /* 0x07D552 */
            wr16(m, a4 + 0x80u, cnt);
            if ((int16_t)cnt >= 0) {                    /* 0x07D556 bmi.b $7d582 */
                r->d[0] = set_byte(r->d[0], rd8(m, a4 + 0x90u)); /* 0x07D558 */
                r->d[1] = 0x10u;                        /* 0x07D55C */
                push_long(m, r, 0x0007D564u);           /* 0x07D55E jsr $48fa0.l */
                sGl_048FA0(m, r);
                {
                    int32_t dx = (int32_t)(rd32(m, a4 + 0x08u) + rd32(m, a5 - 0x2968u)) >> 1; /* 0x07D564..0x07D56E */
                    int32_t dy = (int32_t)rd32(m, a4 + 0x0Cu) >> 1; /* 0x07D570 */
                    r->d[2] = (uint32_t)dx;
                    r->d[3] = (uint32_t)dy;
                    r->d[0] = r->d[0] + (uint32_t)dx;   /* 0x07D572 */
                    r->d[1] = r->d[1] + (uint32_t)dy;   /* 0x07D574 */
                }
                r->a[3] = a4 + 0x120u;                  /* 0x07D576 */
                push_long(m, r, 0x0007D580u);           /* 0x07D57A jsr $49e78.l */
                if (sGl_049E78(m, r) < 0)
                    return -1;
            } else {                                    /* 0x07D582 */
                wr32(m, a4 + 0x84u, 0x0007D5C0u);       /* 0x07D582 */
                wr16(m, a4 + 0x80u, 0x000Cu);           /* 0x07D58A */
                r->d[0] = set_byte(r->d[0], rd8(m, a4 + 0x90u)); /* 0x07D590 */
                r->d[1] = 0x10u;                        /* 0x07D594 */
                push_long(m, r, 0x0007D59Cu);           /* 0x07D596 jsr $48fa0.l */
                sGl_048FA0(m, r);
                {
                    int32_t dx = (int32_t)(rd32(m, a4 + 0x08u) + rd32(m, a5 - 0x2968u)) >> 1; /* 0x07D59C..0x07D5A6 */
                    int32_t dy = (int32_t)rd32(m, a4 + 0x0Cu) >> 1; /* 0x07D5A8 */
                    r->d[2] = (uint32_t)dx;
                    r->d[3] = (uint32_t)dy;
                    r->d[0] = r->d[0] + (uint32_t)dx;   /* 0x07D5AA */
                    r->d[1] = r->d[1] + (uint32_t)dy;   /* 0x07D5AC */
                }
                r->d[4] = 1u;                           /* 0x07D5AE */
                r->d[5] = set_byte(r->d[5], rd8(m, a4 + 0x90u)); /* 0x07D5B0 */
                r->a[0] = a4 + 0x08u;                   /* 0x07D5B4 */
                push_long(m, r, 0x0007D5BEu);           /* 0x07D5B8 jsr $49c30.l */
                if (Gl_049C30(m, r) < 0)
                    return -1;
            }
        }
    } else {
        return -1;
    }

    /* 0x07D5F2..0x07D69A */
    if ((int16_t)rd16(m, a4 + 0x36u) >= 0) {            /* 0x07D5F2..0x07D5F6 */
        r->a[0] = a4 + 0x3Cu;                           /* 0x0307F4 */
        r->d[1] = 0u;
        push_long(m, r, 0x0007D600u);                   /* 0x07D5FA jsr $307f4.l */
        if (Gl_0307F8(m, r) < 0)
            return -1;
        if ((uint16_t)r->d[1] != 0u) {                  /* 0x07D600 */
            uint16_t dmg = (uint16_t)r->d[1] & 0x3FFFu; /* 0x07D604..0x07D606 */
            if (rd8(m, a4 + 0x69u) != 0u) {             /* 0x07D60A */
                dmg >>= 3;                              /* 0x07D610 */
            }
            r->d[0] = set_word(r->d[0], dmg);
            if ((int16_t)rd16(m, a4 + 0x82u) >= 0) {    /* 0x07D612..0x07D616 */
                uint16_t w = (uint16_t)(rd16(m, a4 + 0x82u) - dmg); /* 0x07D618 */
                wr16(m, a4 + 0x82u, w);
                wr16(m, a4 + 0x36u, w);                 /* 0x07D61C */
                if ((int16_t)w < 0) {                   /* 0x07D622 */
                    r->d[0] = 0x00010000u;              /* 0x07D632 */
                    push_long(m, r, 0x0007D63Eu);       /* 0x07D638 jsr $1f24.l */
                    if (Gl_001F24(m, r) < 0)
                        return -1;
                    wr16(m, a5 - 0x4732u, (uint16_t)(rd16(m, a5 - 0x4732u) + 5u)); /* 0x07D63E */
                    wr32(m, a4 + 0x84u, 0x0007D5E0u);   /* 0x07D642 */
                    wr16(m, a4 + 0x80u, 0x0024u);       /* 0x07D64A */
                    wr16(m, a4 + 0x36u, 0x08BFu);       /* 0x07D650 */
                    r->d[3] = 0x0Bu;                    /* 0x07D656 */
                    r->d[4] = rd32(m, a4 + 0x46u);      /* 0x07D658 */
                    /* 0x07D65C jsr $3a3b8.l (no capture reaches it yet, not counted) */
                    return -1;
                } else if ((int16_t)rd16(m, a4 + 0x8Au) < 0) { /* 0x07D624..0x07D628 */
                    wr16(m, a4 + 0x8Au, 1u);            /* 0x07D62A */
                }
            } else {                                    /* 0x07D686 */
                uint16_t hp = (uint16_t)(rd16(m, a4 + 0x36u) - dmg);
                wr16(m, a4 + 0x36u, hp);
                if ((int16_t)hp < 0) {                  /* 0x07D68A */
                    return -1;                          /* 0x07DE52 (no capture reaches it yet, not counted) */
                }
                if ((int16_t)rd16(m, a4 + 0x3Au) < 0) { /* 0x07D68E..0x07D692 */
                    wr16(m, a4 + 0x3Au, 1u);            /* 0x07D694 */
                }
            }
        }
    }

    /* 0x07D69A..0x07D708 */
    if (rd8(m, a4 + 0x97u) != 0u) {                     /* 0x07D69A..0x07D69E */
        uint16_t d3w = rd16(m, a4 + 0x46u);             /* 0x07D6A0 */
        uint16_t d5w, mode;
        if ((int16_t)rd16(m, a4 + 0x8Au) >= 0) {        /* 0x07D6A4..0x07D6A8 */
            uint16_t f = (uint16_t)(rd16(m, a4 + 0x8Au) - 1u); /* 0x07D6AA */
            wr16(m, a4 + 0x8Au, f);
            if ((int16_t)f >= 0) {                      /* 0x07D6AE */
                d3w = (uint16_t)((d3w & 0x00C0u) + 2u); /* 0x07D6B0..0x07D6B4 */
            }
        }
        d5w = rd16(m, a4 + 0x8Cu);                      /* 0x07D6B6 */
        r->d[3] = set_word(r->d[3], d3w);
        r->d[5] = set_word(r->d[5], d5w);
        r->a[0] = 0x000C3CD8u;                          /* 0x07D6BA */
        mode = rd16(m, a4 + 0x66u);                     /* 0x07D6C0 */
        if (mode == 1u) {                               /* 0x07D6C4 jmp ([$7d6ca, pc, d0.w * 4]) */
            r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u); /* 0x07D6EE */
            r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
            push_long(m, r, 0x0007D6FAu);               /* 0x07D6F4 jsr $2a514.l */
            if (Gl_02A514(m, r) < 0)
                return -1;
        } else {
            return -1;                                  /* other modes (no capture reaches yet, not counted) */
        }
    }

    /* 0x07D708..0x07D76C */
    {
        uint16_t d3w = rd16(m, a4 + 0x46u);             /* 0x07D708 */
        uint16_t mode;
        if ((int16_t)rd16(m, a4 + 0x3Au) >= 0) {        /* 0x07D70C..0x07D710 */
            uint16_t f = (uint16_t)(rd16(m, a4 + 0x3Au) - 1u); /* 0x07D712 */
            wr16(m, a4 + 0x3Au, f);
            if ((int16_t)f >= 0) {                      /* 0x07D716 */
                d3w = (uint16_t)((d3w & 0x00C0u) + 2u); /* 0x07D718..0x07D71C */
            }
        }
        r->d[3] = set_word(r->d[3], d3w);
        r->a[0] = 0x000C3CC4u;                          /* 0x07D71E */
        mode = rd16(m, a4 + 0x66u);                     /* 0x07D724 */
        if (mode == 1u) {                               /* 0x07D728 jmp ([$7d72e, pc, d0.w * 4]) */
            r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u); /* 0x07D752 */
            r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
            push_long(m, r, 0x0007D75Eu);               /* 0x07D758 jsr $2a494.l */
            if (Gl_02A494(m, r) < 0)
                return -1;
        } else {
            return -1;                                  /* other modes (no capture reaches yet, not counted) */
        }
    }
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);             /* 0x07D76C movem.w d0-d1, $24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);

    if ((int16_t)rd16(m, a4 + 0x36u) >= 0 && rd32(m, a5 - 0x2960u) >= 0x40000u) { /* 0x07D772..0x07D780 */
        r->d[4] = 0u;                                   /* 0x07D782 */
        r->d[2] = set_word(r->d[2], 5u);                /* 0x07D784 */
        push_long(m, r, 0x0007D78Eu);                   /* 0x07D788 jsr $3058a.l */
        if (Gl_03058A(m, r) < 0)
            return -1;
    }

    push_long(m, r, 0x0007D794u);                       /* 0x07D78E jsr ([$a4, a4]) */
    if (sGl_07D7B6(m, r) < 0)
        return -1;
    return sGl_07DAE8(m, r);                            /* 0x07D794 jmp ([$e4, a4]) */
}
