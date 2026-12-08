/* ROM 0x05FA6C: the right-hand counterpart of 0x05F6FE: pick part index
 * A4+0xD4 (0..15), look its frame up in the ROM tables at 0x05F9AC / 0x05FA4C,
 * draw through 0x2DB44 or 0x29BD8, then run the 0x03A606 hit test; the slow
 * A4+0x84 path animates through 0x2DBC4/0x2DA44 and widens the scan box with
 * 0x25930. */
#include "gl_auto.h"

int Gl_05FA6C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];

    r->d[2] = 0u;                                       /* 0x05FA6C moveq #0,d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u); /* 0x05FA6E */
    r->d[0] = rd32(m, a4 + 0x08u) + 0x1A00u;            /* 0x05FA72..0x05FA7A */
    r->d[1] = rd32(m, a4 + 0x0Cu) - 0x1800u;            /* 0x05FA76..0x05FA80 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x0Bu); /* 0x05FA86 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a4 + 0x0Fu); /* 0x05FA8A */
    r->a[0] = 0x000C2F32u;                              /* 0x05FA8E lea $c2f32.l,a0 */

    if (rd8(m, a4 + 0x136u) == 0u) {                    /* 0x05FA94 */
        if (rd8(m, a4 + 0x84u) != 0u) {                 /* 0x05FA9A bne.w $5fb40 */
            /* 0x05FB40 (no capture reaches it yet, not counted) */
            if (rd8(m, a4 + 0x85u) != 0u) {
                /* 0x05FB94 */
                wr16(m, a4 + 0xD0u, (uint16_t)(rd16(m, a4 + 0xD0u) + 1u)); /* 0x05FB94 */
                wr32(m, a4 + 0xA0u, r->d[0]);           /* 0x05FB98 move.l d0,$a0(a4) */
                wr32(m, a4 + 0xA4u, r->d[1]);           /* 0x05FB9C */
                r->a[0] = 0x000C2F32u;                  /* 0x05FBA0 */
                r->d[5] = 4u;                           /* 0x05FBA6 moveq #4,d5 */
                r->d[6] = (r->d[6] & 0xFFFF0000u)
                          | (uint16_t)((int16_t)rd16(m, a4 + 0xD0u) >> 1); /* 0x05FBA8..0x05FBAC asr.w #1 */
                r->d[6] &= 1u;                          /* 0x05FBAE andi.l #$1,d6 */
                r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[5] + (uint16_t)r->d[6]); /* 0x05FBB4 add.w d6,d5 */
                wr16(m, a4 + 0xA8u, (uint16_t)r->d[6]); /* 0x05FBB6 */
                r->d[4] = (r->d[4] & 0xFFFF0000u) | rd16(m, a4 + 0xEAu); /* 0x05FBBA */
                push_long(m, r, 0x05FBC4u);             /* 0x05FBBE jsr 0x2DBC4 */
                if (Gl_02DBC4(m, r) < 0) {
                    return -1;
                }
                wr32(m, a4 + 0xA4u, rd32(m, a4 + 0xA4u) - 0x2000u); /* 0x05FBC4 */
                r->d[0] = rd32(m, a4 + 0xA0u);          /* 0x05FBCC */
                r->d[1] = rd32(m, a4 + 0xA4u) - 0x10000u; /* 0x05FBD0..0x05FBD4 */
                if ((r->d[1] & 0x80000000u) != 0u) { /* 0x05FBDA tst.l d1 ; bmi */
                    r->d[4] = 0u;                       /* 0x05FBDE moveq #0,d4 */
                }
                r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u); /* 0x05FBE0 */
                r->d[4] = (r->d[4] & 0xFFFF0000u) | rd16(m, a4 + 0xEAu); /* 0x05FBE4 */
                r->d[2] = rd32(m, a4 + 0x10u);          /* 0x05FBE8 */
                r->a[0] = (rd8(m, a4 + 0xA9u) != 0u) ? 0x000C2FF6u : 0x000C2F7Cu; /* 0x05FBEC..0x05FBF8 */
                push_long(m, r, 0x05FC06u);             /* 0x05FC00 jsr 0x2DA44 */
                if (Gl_02DA44(m, r) < 0) {
                    return -1;
                }
                if (rd16(m, r->a[5] - 0x5CE4u) != 0u) { /* 0x05FC06 */
                    r->a[7] = sp + 4u;                  /* 0x05FC44 rts */
                    return 0;
                }
                /* 0x05FC0C */
                r->d[2] = rd32(m, a4 + 0xA0u) + 0x400u;
                r->d[3] = r->d[2];
                r->d[5] = rd32(m, a4 + 0x0Cu) - 0x1800u;
                r->d[4] = 0xFFFF4000u;
                r->d[1] = 0x000000FFu;
                r->d[1] = (r->d[1] & 0xFFFFFF00u)
                          | (uint8_t)((uint8_t)r->d[1] - rd8(m, a4 + 0xEAu)); /* 0x05FC2E sub.b */
                if (((uint16_t)(uint16_t)r->d[1] - 0x40u) & 0x8000u) { /* 0x05FC32 cmpi.w #$40 ; bmi */
                    r->a[7] = sp + 4u;                  /* 0x05FC44 rts */
                    return 0;
                }
                r->d[1] <<= 3;                          /* 0x05FC38 asl.l #3,d1 */
                r->d[2] -= r->d[1];                     /* 0x05FC3A */
                r->d[3] += r->d[1];                     /* 0x05FC3C */
                push_long(m, r, 0x05FC44u);             /* 0x05FC3E jsr 0x25930 */
                if (Gl_025930(m, r) < 0) {
                    return -1;
                }
                r->a[7] = sp + 4u;                      /* 0x05FC44 rts */
                return 0;
            }
            if (((uint16_t)rd16(m, a4 + 0xD0u) - 0x3Fu) & 0x8000u) { /* 0x05FB46 */
                r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a4 + 0xD0u); /* 0x05FB52 */
                wr16(m, a4 + 0xD0u, (uint16_t)(rd16(m, a4 + 0xD0u) + 1u)); /* 0x05FB56 */
                if (((uint16_t)r->d[5] - 0x30u) & 0x8000u) { /* 0x05FB5A cmpi.w #$30 ; bmi */
                    r->d[5] = (r->d[5] & 0xFFFF0000u)
                              | rd16(m, 0x05F9CCu + ((uint16_t)r->d[5] & 0xFFFFu) * 2u); /* 0x05FB6C */
                } else {
                    r->d[5] = (r->d[5] & 0xFFFF0000u)
                              | rd16(m, 0x05FA2Cu + ((uint16_t)r->d[5] & 0xFu) * 2u); /* 0x05FB60..0x05FB64 */
                }
                if (r->d[5] & 0x8000u) {                /* 0x05FB72 tst.w d5 ; bpl */
                    r->a[0] = 0x000C2F6Eu;              /* 0x05FB76 */
                    r->d[5] = (r->d[5] & 0xFFFF0000u) | 0u; /* 0x05FB7C moveq #0,d5 */
                    push_long(m, r, 0x05FB84u);         /* 0x05FB7E jsr 0x2D9C4 */
                    if (Gl_02D9C4(m, r) < 0) {
                        return -1;
                    }
                    r->a[7] = sp + 4u;                  /* 0x05FB84 rts */
                    return 0;
                }
                r->a[0] = 0x000C2F32u;                  /* 0x05FB86 */
                push_long(m, r, 0x05FB92u);             /* 0x05FB8C jsr 0x2DB44 */
                if (Gl_02DB44(m, r) < 0) {
                    return -1;
                }
                r->a[7] = sp + 4u;                      /* 0x05FB92 rts */
                return 0;
            }
            wr8(m, a4 + 0x85u, 0xFFu);                  /* 0x05FB4E st.b $85(a4) */
            r->a[7] = sp + 4u;                          /* 0x05FB3E rts */
            return 0;
        }
    }
    /* 0x05FAA2 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (rd16(m, a4 + 0xD4u) & 0xFu); /* 0x05FAA2..0x05FAA6 */
    wr16(m, a4 + 0xD4u, (uint16_t)(rd16(m, a4 + 0xD4u) + 1u)); /* 0x05FAAA */
    r->d[5] = (r->d[5] & 0xFFFF0000u)
              | rd16(m, 0x05F9ACu + ((uint16_t)r->d[5] & 0xFu) * 2u); /* 0x05FAAE */
    if (rd8(m, a4 + 0x26Cu) != 0u) {                    /* 0x05FAB4 */
        r->d[5] = (r->d[5] & 0xFFFF0000u)
                  | rd16(m, 0x05FA4Cu + ((uint16_t)r->d[5] & 0xFu) * 2u); /* 0x05FABA */
        if (r->d[5] & 0x8000u) {                        /* 0x05FABE bmi */
            r->a[7] = sp + 4u;                          /* 0x05FADA rts */
            return 0;
        }
        push_long(m, r, 0x05FAC6u);                     /* 0x05FAC0 jsr 0x2DB44 */
        if (Gl_02DB44(m, r) < 0) {
            return -1;
        }
        r->a[7] = sp + 4u;                              /* 0x05FAC6 rts */
        return 0;
    }
    r->d[2] = rd32(m, a4 + 0x10u);                      /* 0x05FAC8 */
    if (r->d[2] != 0u) {                                /* 0x05FACC bne */
        r->d[2] -= 0x100u;                              /* 0x05FADC */
        push_long(m, r, 0x05FAE8u);                     /* 0x05FAE2 jsr 0x29BD8 */
        if (Gl_029BD8(m, r) < 0) {
            return -1;
        }
        if (rd8(m, a4 + 0x136u) == 0u) {                /* 0x05FAE8 */
            r->a[7] = sp + 4u;                          /* 0x05FAEE rts */
            return 0;
        }
    } else {
        push_long(m, r, 0x05FAD4u);                     /* 0x05FACE jsr 0x2DB44 */
        if (Gl_02DB44(m, r) < 0) {
            return -1;
        }
        if (rd8(m, a4 + 0x136u) == 0u) {                /* 0x05FAD4 */
            r->a[7] = sp + 4u;                          /* 0x05FADA rts */
            return 0;
        }
    }
    /* 0x05FAF0 */
    if ((rd16(m, a4 + 0xE0u) & 7u) != 0u) {             /* 0x05FAF0..0x05FAF8 */
        r->a[7] = sp + 4u;                              /* 0x05FB3E rts */
        return 0;
    }
    r->d[0] = rd32(m, a4 + 0x08u) + 0x1A00u;            /* 0x05FAFA..0x05FB02 */
    r->d[1] = rd32(m, a4 + 0x0Cu) - 0x1800u;            /* 0x05FAFE..0x05FB08 */
    r->d[2] = rd32(m, a4 + 0x10u) - 0x100u;             /* 0x05FB0E..0x05FB12 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | rd16(m, a4 + 0x46u); /* 0x05FB18 */
    r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);        /* 0x05FB1C swap d4 */
    r->d[4] &= 0xFFFF0000u;                             /* 0x05FB1E clr.w d4 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x42u;          /* 0x05FB20 move.w #$42,d3 */
    /* 0x05FB24 jsr 0x03A606 -- not translated (no capture reaches it yet) */
    return -1;
}
