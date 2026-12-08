/* ROM 0x03E982: state switch of the 0x3E6xx flyer -- arm the countdown state
 * 0x3E9B8, and when the "hit"/locked byte +0x76 is set go straight to the
 * dive-recovery state 0x3EA42.  0x3E9B8 steps the frame byte +0x6E; until it
 * passes 0x80 it re-arms the hover state 0x3EA6A, past that the fall path
 * 0x3E9EE runs the sine vertical step and the 0x3EADA tail. */
#include "gl_auto.h"

/* ROM 0x009E5E: D0.l = (int16)0x9F76[(uint8)D0] (cosine table), A0 = 0x9F76. */
static void sub_9E5E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);                        /* 0x009E62 andi.w #$ff, d0 */

    r->a[0] = 0x00009F76u;                                             /* 0x009E5E lea.l $9f76(pc), a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, 0x00009F76u + (uint32_t)idx * 2u); /* 0x009E66 move.w (a0,d0.w*2), d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x009E6A ext.l d0 */
    r->a[7] += 4u;                                                     /* 0x009E6C rts */
}

/* ROM 0x009E4E: D0.l = (int16)0x9EF6[(uint8)D0] (sine table), A0 = 0x9EF6. */
static void sub_9E4E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);                        /* 0x009E52 andi.w #$ff, d0 */

    r->a[0] = 0x00009EF6u;                                             /* 0x009E4E lea.l $9ef6(pc), a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, 0x00009EF6u + (uint32_t)idx * 2u); /* 0x009E56 move.w (a0,d0.w*2), d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x009E5A ext.l d0 */
    r->a[7] += 4u;                                                     /* 0x009E5C rts */
}

/* ROM 0x03EADA / 0x03EA10: sine/cosine velocity step for the angle D1.b with
 * the speed +0x64, write +0x1C and add it to +0x0C, damp +0x18 and add it to
 * +0x08, then the sprite pass 0x03F436. */
static int s_vel_tail(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[1];              /* 0x03EADA move.b d1, d0 */
    r->d[2] = rd32(m, a4 + 0x64u);                                     /* 0x03EADC move.l $64(a4), d2 */
    push_long(m, r, 0x03EAE6u);                                        /* 0x03EAE0 jsr $9e5e.l */
    sub_9E5E(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);                       /* 0x03EAE6 asr.l #$8, d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)r->d[2]); /* 0x03EAE8 muls.w d2, d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);                       /* 0x03EAEA asr.l #$6, d0 */
    wr32(m, a4 + 0x1Cu, r->d[0]);                                      /* 0x03EAEC move.l d0, $1c(a4) */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]);                /* 0x03EAF0 add.l d0, $c(a4) */
    r->d[0] = 0u;                                                      /* 0x03EAF4 moveq #$0, d0 */
    r->d[0] -= rd32(m, a4 + 0x18u);                                    /* 0x03EAF6 sub.l $18(a4), d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);                       /* 0x03EAFA asr.l #$4, d0 */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + r->d[0]);                /* 0x03EAFC add.l d0, $18(a4) */
    r->d[0] = rd32(m, a4 + 0x18u);                                     /* 0x03EB00 move.l $18(a4), d0 */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]);                /* 0x03EB04 add.l d0, $8(a4) */
    return Gl_03F436(m, r);                                            /* 0x03EB08 jmp $3f436(pc) */
}

/* ROM 0x03EA6A: hover state (see gl_03EA6A.c). */
static int s_3EA6A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    if ((rd8(m, a4 + 0x60u) & 0x80u) != 0u) {                          /* 0x03EA6A tst.b $60(a4) ; 0x03EA6E bpl.b $3eaa4 */
        if ((int32_t)rd32(m, a4 + 0x10u) < 0x00004000) {               /* 0x03EA70 cmpi.l #$4000, $10(a4) ; 0x03EA78 bmi.b $3ea8a */
            if ((int32_t)rd32(m, a4 + 0x20u) < 0x00000200)             /* 0x03EA8A cmpi.l #$200, $20(a4) ; 0x03EA92 bpl.b $3ea9c */
                wr32(m, a4 + 0x20u, rd32(m, a4 + 0x20u) + 0x40u);      /* 0x03EA94 addi.l #$40, $20(a4) */
        } else if ((int32_t)rd32(m, a4 + 0x20u) > 0) {                 /* 0x03EA7A tst.l $20(a4) ; 0x03EA7E ble.b $3ea9c */
            wr32(m, a4 + 0x20u, rd32(m, a4 + 0x20u) - 0x40u);          /* 0x03EA80 subi.l #$40, $20(a4) */
        }
        r->d[0] = rd32(m, a4 + 0x20u);                                 /* 0x03EA9C move.l $20(a4), d0 */
        wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) + r->d[0]);            /* 0x03EAA0 add.l d0, $10(a4) */
    }

    r->d[2] = rd32(m, a4 + 0x64u);                                     /* 0x03EAA4 move.l $64(a4), d2 */
    r->d[6] = 0u;                                                      /* 0x03EAA8 moveq #$0, d6 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | rd8(m, a4 + 0x60u);            /* 0x03EAAA move.b $60(a4), d6 */
    push_long(m, r, 0x03EAB2u);                                        /* 0x03EAAE jsr $3f2b2(pc) */
    Gl_03F2B2(m, r);
    {
        int rc = Gl_03F344(m, r);                                      /* 0x03EAB2 jmp $3f344(pc) */

        if (rc == 0) {
            /* 0x03F408 sne.b $d0(a4) uses the Z flag of the whole long D2;
             * the accepted Gl_03F344 tests only D2's low word, so the byte is
             * restored here from the full value. */
            wr8(m, a4 + 0xD0u, (r->d[2] != 0u) ? 0xFFu : 0x00u);
        }
        return rc;
    }
}

/* ROM 0x03EAB6: the dive continues -- count +0x6E, then the sine-driven
 * vertical step (+0x20/+0x10, +0x1C/+0x0C) and the 0x3EADA tail. */
static int s_3EAB6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr8(m, a4 + 0x6Eu, (uint8_t)r->d[0]);                              /* 0x03EAB6 move.b d0, $6e(a4) */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)r->d[0];              /* 0x03EABA move.b d0, d1 */
    if ((int32_t)rd32(m, a4 + 0x10u) >= 0x00002000) {                  /* 0x03EABC cmpi.l #$2000, $10(a4) ; 0x03EAC4 bmi.b $3eada */
        push_long(m, r, 0x03EACCu);                                    /* 0x03EAC6 jsr $9e4e.l */
        sub_9E4E(m, r);
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 7);                   /* 0x03EACC asr.l #$7, d0 */
        r->d[3] = r->d[0];                                             /* 0x03EACE move.l d0, d3 */
        r->d[0] = (uint32_t)(-(int32_t)r->d[0]);                       /* 0x03EAD0 neg.l d0 */
        wr32(m, a4 + 0x20u, r->d[0]);                                  /* 0x03EAD2 move.l d0, $20(a4) */
        wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) + r->d[0]);            /* 0x03EAD6 add.l d0, $10(a4) */
    }
    return s_vel_tail(m, r);                                           /* 0x03EADA */
}

static int s_3EA42(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x6Eu);            /* 0x03EA42 move.b $6e(a4), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] - 1u); /* 0x03EA46 subq.b #$1, d0 */
    if ((uint8_t)r->d[0] != 0u && (rd8(m, a4 + 0x6Eu) != 0u))         /* 0x03EA48 bhi.b $3eab6 */
        return s_3EAB6(m, r);

    wr8(m, a4 + 0xF2u, 0u);                                            /* 0x03EA4A sf.b $f2(a4) */
    wr32(m, a4 + 0x04u, 0x0003EA6Au);                                  /* 0x03EA4E move.l #$3ea6a, $4(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x4000u;                       /* 0x03EA56 move.w #$4000, d0 */
    wr16(m, a4 + 0x38u, 0x4000u);                                      /* 0x03EA5A move.w d0, $38(a4) */
    wr16(m, a4 + 0x60u, 0x4000u);                                      /* 0x03EA5E move.w d0, $60(a4) */
    wr32(m, a4 + 0x20u, 0u);                                           /* 0x03EA62 clr.l $20(a4) */
    wr8(m, a4 + 0xD4u, 0xFFu);                                         /* 0x03EA66 st.b $d4(a4) */
    return s_3EA6A(m, r);                                              /* falls into 0x03EA6A */
}

int Gl_03E982(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x04u, 0x0003E9B8u);                                  /* 0x03E982 move.l #$3e9b8, $4(a4) */
    if (rd8(m, a4 + 0x76u) != 0u) {                                    /* 0x03E98A tst.b $76(a4) ; 0x03E98E beq.b $3e9b8 */
        wr32(m, a4 + 0x04u, 0x0003EA42u);                              /* 0x03E990 move.l #$3ea42, $4(a4) */
        return s_3EA42(m, r);                                          /* 0x03E998 jmp $3ea42(pc) */
    }

    /* 0x03E9B8: count the frame byte +0x6E up; bhi means > 0x80 after the +1. */
    r->d[0] = 0u;                                                      /* 0x03E9B8 moveq #$0, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x6Eu);            /* 0x03E9BA move.b $6e(a4), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] + 1u); /* 0x03E9BE addq.b #$1, d0 */
    if ((uint8_t)r->d[0] > 0x80u)                                      /* 0x03E9C0 cmpi.b #$80, d0 ; 0x03E9C4 bhi.b $3e9ee */
        goto l_3E9EE;

    wr8(m, a4 + 0xF2u, 0u);                                            /* 0x03E9C6 sf.b $f2(a4) */
    wr32(m, a4 + 0x04u, 0x0003EA6Au);                                  /* 0x03E9CA move.l #$3ea6a, $4(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xC000u;                       /* 0x03E9D2 move.w #$c000, d0 */
    wr16(m, a4 + 0x38u, 0xC000u);                                      /* 0x03E9D6 move.w d0, $38(a4) */
    wr16(m, a4 + 0x60u, 0xC000u);                                      /* 0x03E9DA move.w d0, $60(a4) */
    wr16(m, a4 + 0x62u, 0xC000u);                                      /* 0x03E9DE move.w d0, $62(a4) */
    wr32(m, a4 + 0x20u, 0u);                                           /* 0x03E9E2 clr.l $20(a4) */
    wr8(m, a4 + 0xD4u, 0xFFu);                                         /* 0x03E9E6 st.b $d4(a4) */
    return s_3EA6A(m, r);                                              /* 0x03E9EA jmp $3ea6a(pc) */

l_3E9EE:
    wr8(m, a4 + 0x6Eu, (uint8_t)r->d[0]);                              /* 0x03E9EE move.b d0, $6e(a4) */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)r->d[0];              /* 0x03E9F2 move.b d0, d1 */
    if ((int32_t)rd32(m, a4 + 0x10u) >= 0x00002000) {                  /* 0x03E9F4 cmpi.l #$2000, $10(a4) ; 0x03E9FC bmi.b $3ea10 */
        push_long(m, r, 0x03EA04u);                                    /* 0x03E9FE jsr $9e4e.l */
        sub_9E4E(m, r);
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 7);                   /* 0x03EA04 asr.l #$7, d0 */
        r->d[0] = (uint32_t)(-(int32_t)r->d[0]);                       /* 0x03EA06 neg.l d0 */
        wr32(m, a4 + 0x20u, r->d[0]);                                  /* 0x03EA08 move.l d0, $20(a4) */
        wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) + r->d[0]);            /* 0x03EA0C add.l d0, $10(a4) */
    }
    return s_vel_tail(m, r);                                           /* 0x03EA10 move.b d1, d0 ... */
}
