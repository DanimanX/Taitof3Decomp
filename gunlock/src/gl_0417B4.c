/* ROM 0x0417B4: enemy frame body: follow $38(a4) toward $68(a4) through
 * 0x03A9AE while the two are more than 4 apart, integrate the $18/$1C
 * velocity into $8/$C, then run the 0x04192C body (collision, draw). When the
 * two are within 4 the routine snaps $7a(a4) to -1, requests sound 0x26 and
 * arms 0x04181A, which re-aims the velocity through the sin/cos tables. */
#include "gl_auto.h"

static int h_9E4E(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x9EF6u + (uint32_t)((r->d[0] & 0xFFu) * 2u));
    r->a[7] += 4u;                                      /* 0x009E5C rts */
    return 0;
}

/* 0x009E5E: word table at 0x9F76 indexed by the byte in D0, sign-extended */
static int h_9E5E(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x9F76u + (uint32_t)((r->d[0] & 0xFFu) * 2u));
    r->a[7] += 4u;                                      /* 0x009E6C rts */
    return 0;
}

static int h_B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t id;

    if ((rd8(m, a5 - 0x5D1Cu) & 0x80u) == 0u) {         /* 0x0B562A tst.b ; bmi */
        if (rd8(m, a5 - 0x5D50u) == 0u) {               /* 0x0B5630 beq.b rts */
            r->a[7] += 4u;
            return 0;
        }
        if (rd8(m, a5 - 0x5CF7u) == 0u) {               /* 0x0B5636 bne.b */
            r->a[7] += 4u;
            return 0;
        }
    }
    if ((rd8(m, a5 - 0x7F5Cu) & 0x80u) != 0u) {         /* 0x0B563E tst.b ; bmi rts */
        r->a[7] += 4u;
        return 0;
    }

    r->a[7] = sp - 24u;                                 /* 0x0B5644 movem.l d0-d2/a0-a2 */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[1]);
    wr32(m, r->a[7] + 20u, r->a[2]);

    id = (uint16_t)rd16(m, sp + 0x1Cu);                 /* 0x0B564E move.w $1c(a7),d0 */
    /* 0x0B5648 bne.b $b5688 (queue busy) / 0x0B5652 bmi / 0x0B565C bgt id-max */
    if (rd8(m, a5 + 0x70A0u) == 0u &&
        (int16_t)id >= 0 &&
        (int16_t)id <= (int16_t)rd16(m, 0x000B5EB4u)) {
        /* 0x0B565E..0x0B5684: dispatch through 0x0B568E, not decompiled;
         * still unwind the frame and the return address so the caller's stack
         * stays balanced, and report the gap. */
        (void)id;
        r->d[0] = rd32(m, r->a[7] + 0u);
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->d[2] = rd32(m, r->a[7] + 8u);
        r->a[0] = rd32(m, r->a[7] + 12u);
        r->a[1] = rd32(m, r->a[7] + 16u);
        r->a[2] = rd32(m, r->a[7] + 20u);
        r->a[7] = sp + 4u;
        return -1;
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x0B5688 movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[7] = sp + 4u;                                  /* 0x0B568C rts */
    return 0;
}

static int h_4181A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint8_t d4b;

    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0080u;        /* 0x04181A move.w #$80,d1 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x68u); /* 0x04181E move.b $68(a4),d2 */
    push_long(m, r, 0x041828u);                         /* 0x041822 jsr 03A9AE */
    Gl_03A9AE(m, r);

    d4b = rd8(m, a4 + 0x38u);                           /* 0x041828 move.b $38(a4),d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d4b;            /* 0x04182C move.b d4,d0 */
    push_long(m, r, 0x041834u);                         /* 0x04182E jsr 9E5E */
    h_9E5E(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);        /* 0x041834 asr.l #$6,d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu) *
                         (int32_t)(int16_t)rd16(m, a4 + 0x80u)); /* 0x041836 muls.w */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);        /* 0x04183A asr.l #$4,d0 */
    r->d[0] -= rd32(m, a4 + 0x18u);                     /* 0x04183C sub.l $18(a4),d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);        /* 0x041840 asr.l #$4,d0 */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + r->d[0]); /* 0x041842 add.l d0,$18(a4) */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d4b;            /* 0x041846 move.b d4,d0 */
    push_long(m, r, 0x04184Eu);                         /* 0x041848 jsr 9E4E */
    h_9E4E(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);        /* 0x04184E asr.l #$6,d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu) *
                         (int32_t)(int16_t)rd16(m, a4 + 0x80u)); /* 0x041850 muls.w */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);        /* 0x041854 asr.l #$4,d0 */
    r->d[0] -= rd32(m, a4 + 0x1Cu);                     /* 0x041856 sub.l $1c(a4),d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);        /* 0x04185A asr.l #$4,d0 */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + r->d[0]); /* 0x04185C add.l d0,$1c(a4) */

    r->d[0] = rd32(m, a4 + 0x18u);                      /* 0x041860 move.l $18(a4),d0 */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]); /* 0x041864 add.l d0,$8(a4) */
    r->d[0] = rd32(m, a4 + 0x1Cu);                      /* 0x041868 move.l $1c(a4),d0 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]); /* 0x04186C add.l d0,$c(a4) */

    push_long(m, r, 0x041874u);                         /* 0x041870 jsr $41878(pc) */
    Gl_041878(m, r);

    return Gl_04192C(m, r);                             /* 0x041874 bra.w $4192c */
}


int Gl_0417B4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;
    uint8_t b;

    /* 0x0417B4 move.b $68(a4),d0 ; 0x0417B8 sub.b $38(a4),d0 */
    b = (uint8_t)(rd8(m, a4 + 0x68u) - rd8(m, a4 + 0x38u));
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    if ((int8_t)b < 0) {                                    /* 0x0417BC bpl.b $417c0 */
        b = (uint8_t)(0u - b);                              /* 0x0417BE neg.b d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    }
    /* 0x0417C0 cmpi.b #$4,d0 ; 0x0417C4 bls.b $41800 */
    if (b <= 4u) {
        wr16(m, a4 + 0x7Au, 0xFFFFu);                       /* 0x041800 move.w #$ffff,$7a(a4) */
        push_word(m, r, 0x0026u);                           /* 0x041806 move.w #$26,-(a7) */
        push_long(m, r, 0x00041810u);                       /* 0x04180A jsr $b562a.l */
        if (h_B562A(m, r) < 0) return -1;
        r->a[7] += 2u;                                      /* 0x041810 addq.l #$2,a7 */
        wr32(m, a4 + 0x04u, 0x0004181Au);                   /* 0x041812 move.l #$4181a,$4(a4) */
        return h_4181A(m, r);                               /* falls into 0x04181A */
    }

    /* 0x0417C6 move.w $82(a4),d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x82u);
    /* 0x0417CA move.b $38(a4),d2 ; 0x0417CE add.b $84(a4),d2 */
    b = (uint8_t)(rd8(m, a4 + 0x38u) + rd8(m, a4 + 0x84u));
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | b;
    push_long(m, r, 0x000417D8u);                           /* 0x0417D2 jsr $3a9ae.l */
    if (Gl_03A9AE(m, r) < 0) return -1;

    /* 0x0417D8 move.l $18(a4),d0 ; 0x0417DC asr.l #$6,d0 ; 0x0417DE sub.l d0,$18(a4) */
    d0 = (uint32_t)((int32_t)rd32(m, a4 + 0x18u) >> 6);
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) - d0);
    /* 0x0417E2 move.l $18(a4),d0 ; 0x0417E6 add.l d0,$8(a4) */
    d0 = rd32(m, a4 + 0x18u);
    r->d[0] = d0;
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d0);

    /* 0x0417EA move.l $1c(a4),d0 ; 0x0417EE asr.l #$6,d0 ; 0x0417F0 sub.l d0,$1c(a4) */
    d0 = (uint32_t)((int32_t)rd32(m, a4 + 0x1Cu) >> 6);
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) - d0);
    /* 0x0417F4 move.l $1c(a4),d0 ; 0x0417F8 add.l d0,$c(a4) */
    d0 = rd32(m, a4 + 0x1Cu);
    r->d[0] = d0;
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0);

    /* 0x0417FC bra.w $4192c */
    return Gl_04192C(m, r);
}
