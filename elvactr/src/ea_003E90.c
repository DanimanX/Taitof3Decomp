/* ROM 0x003E90: spawn a "thrown" object of the type staged at A5-0x60C2.
 * It recycles a block from the A5-0x60D2 free list (0x003F06 empties it),
 * attaches a sprite block to it (0x0A68FE), links it into the A5-0x60BA list,
 * copies the staged origin/frame words (-0x60C6/-0x60C4/-0x60C0/-0x60C2) and
 * runs the type's start script from the 0x0A62A2 table (id 2 -> 0x0A7F5A).
 * D0 leaves as the new object. */
#include "ea_auto.h"

enum { CARRY = 1u, OVERFLOW = 2u, ZERO = 4u, NEGATIVE = 8u, EXTEND = 16u };

static uint32_t logic_cc(unsigned cc, uint32_t result, unsigned bits)
{
    const uint32_t sign = 1u << (bits - 1u);
    result &= UINT32_MAX >> (32u - bits);
    return (cc & EXTEND) | (result == 0u ? ZERO : 0u)
           | (result & sign ? NEGATIVE : 0u);
}

static uint32_t alu(unsigned *cc, uint32_t lhs, uint32_t rhs,
                    unsigned bits, int subtract, int set_extend)
{
    const uint32_t mask = UINT32_MAX >> (32u - bits);
    const uint32_t sign = 1u << (bits - 1u);
    lhs &= mask;
    rhs &= mask;
    const uint32_t result = (subtract ? lhs - rhs : lhs + rhs) & mask;
    const int carry = subtract ? lhs < rhs : rhs > mask - lhs;
    const uint32_t overflow = (lhs ^ result) & (subtract ? lhs ^ rhs : ~(lhs ^ rhs));
    *cc = logic_cc(*cc, result, bits) | (carry ? CARRY : 0u)
          | (overflow & sign ? OVERFLOW : 0u);
    if (set_extend)
        *cc = (*cc & ~EXTEND) | (carry ? EXTEND : 0u);
    return result;
}

static inline uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

static int h_003F06(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int h_003F26(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int h_003F92(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int h_004D70(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int h_0A68FE(const f3mem_t *m, f3regs_t *r, unsigned *cc);
static int h_0A7F5A(const f3mem_t *m, f3regs_t *r, unsigned *cc);

/* ---- callee 0x003F26: blank the 0x100 bytes of the block at A4 ---------- */
static int h_003F26(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t a0 = r->a[4];                           /* 003F26 movea.l a4,a0 */
    (void)cc;
    uint32_t d1 = wset(r->d[1], 0u);                 /* 003F2C moveq #$0,d1 */
    uint32_t d2 = wset(r->d[2], 0x007Fu);            /* 003F28 move.w #$7f,d2 */

    do {                                             /* 003F2E move.w d1,(a0)+ */
        wr16(m, a0, (uint16_t)d1);
        a0 += 2u;
        d2 = wset(d2, (uint16_t)((uint16_t)d2 - 1u)); /* 003F30 dbra d2 */
    } while ((uint16_t)d2 != 0xFFFFu);
    r->a[0] = a0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[7] += 4u;                                   /* 003F34 rts */
    return 0;
}

/* ---- callee 0x003F06: recycle a block from the A5-0x60D2 free list ------ */
static int h_003F06(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    r->a[0] = rd32(m, r->a[5] - 0x60D2u);            /* 003F06 movea.l -$60d2(a5),a0 */
    (void)alu(cc, r->a[0], 0x00401F90u, 32u, 1, 0);  /* 003F0A cmpa.l #$401f90,a0 */
    if (!(*cc & CARRY))                              /* 003F10 bcc.b $3f22 */
        goto empty;
    r->a[4] = rd32(m, r->a[0]);                      /* 003F12 movea.l (a0),a4 */
    r->d[0] = r->a[4];                               /* 003F14 move.l a4,d0 */
    *cc = logic_cc(*cc, r->d[0], 32u);
    value = 0u;                                      /* 003F16 clr.l (a0)+ */
    wr32(m, r->a[0], value);
    *cc = logic_cc(*cc, value, 32u);
    r->a[0] += 4u;
    wr32(m, r->a[5] - 0x60D2u, r->a[0]);             /* 003F18 */
    push_long(m, r, 0x00003F20u);                    /* 003F1C bsr.w $3f26 */
    if (h_003F26(m, r, cc) < 0)
        return -1;
    r->a[7] += 4u;                                   /* 003F24 rts */
    return 0;
empty:
    r->d[0] = 0u;                                    /* 003F22 moveq #$0,d0 */
    *cc = logic_cc(*cc, 0u, 32u);
    r->a[7] += 4u;                                   /* 003F24 rts */
    return 0;
}

/* ---- callee 0x0A68FE: take a sprite block from the A5-0xAE8 free list --- */
static int h_0A68FE(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    uint32_t value;

    r->a[0] = rd32(m, r->a[5] - 0x0AE8u);            /* 0A68FE movea.l -$ae8(a5),a0 */
    (void)alu(cc, r->a[0], 0x00407518u, 32u, 1, 0);  /* 0A6902 cmpa.l #$407518,a0 */
    if (!(*cc & CARRY))                              /* 0A6908 bcc.b $a6936 */
        goto empty;
    r->a[1] = rd32(m, r->a[0]);                      /* 0A690A movea.l (a0),a1 */
    r->d[0] = r->a[1];                               /* 0A690C move.l a1,d0 */
    *cc = logic_cc(*cc, r->d[0], 32u);
    value = 0u;                                      /* 0A690E clr.l (a0)+ */
    wr32(m, r->a[0], value);
    *cc = logic_cc(*cc, value, 32u);
    r->a[0] += 4u;
    wr32(m, r->a[5] - 0x0AE8u, r->a[0]);             /* 0A6910 */
    wr32(m, r->a[4] + 0x4u, r->a[1]);                /* 0A6914 move.l a1,$4(a4) */
    wr16(m, r->a[1] + 0x0u, 0u);                     /* 0A6918 */
    wr16(m, r->a[1] + 0x8u, 0u);                     /* 0A691A */
    wr16(m, r->a[1] + 0x4u, 0u);                     /* 0A691E */
    wr16(m, r->a[1] + 0xCu, 0u);                     /* 0A6922 */
    wr16(m, r->a[1] + 0x10u, 0u);                    /* 0A6926 */
    wr8(m, r->a[1] + 0x12u, 0xFFu);                  /* 0A692A */
    wr8(m, r->a[1] + 0x13u, 0u);                     /* 0A6930 */
    r->a[7] += 4u;                                   /* 0A6938 rts */
    return 0;
empty:
    r->d[0] = 0u;                                    /* 0A6936 moveq #$0,d0 */
    *cc = logic_cc(*cc, 0u, 32u);
    r->a[7] += 4u;                                   /* 0A6938 rts */
    return 0;
}

/* ---- callee 0x004D70: arm the freshly spawned object's handlers --------- */
static int h_004D70(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    const uint32_t a4 = r->a[4];

    (void)cc;

    wr32(m, a4 + 0x0Cu, 0x00003FD8u);                /* 004D70 */
    wr32(m, a4 + 0x10u, 0x00003FDEu);                /* 004D78 */
    wr32(m, a4 + 0x14u, 0x00003FE4u);                /* 004D80 */
    wr32(m, a4 + 0x18u, 0x00003FEAu);                /* 004D88 */
    wr16(m, a4 + 0x70u, 0u);                         /* 004D90 */
    wr16(m, a4 + 0x72u, 0u);                         /* 004D94 */
    wr16(m, a4 + 0x74u, 0u);                         /* 004D98 */
    wr16(m, a4 + 0x76u, 0u);                         /* 004D9C */
    wr16(m, a4 + 0x78u, 0u);                         /* 004DA0 */
    r->a[7] += 4u;                                   /* 004DA4 rts */
    return 0;
}

/* ---- callee 0x003F92: count the live thrown objects and arm the task ---- */
static int h_003F92(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    uint32_t d2 = r->d[2];

    /* 003F92 tst.w $5c(a4) ; 003F96 blt.b $3fa2 */
    if ((int16_t)rd16(m, a4 + 0x5Cu) < 0) {
        /* 003FA2 addq.w #$1,-$60d4(a5) */
        wr16(m, a5 - 0x60D4u, (uint16_t)alu(cc, rd16(m, a5 - 0x60D4u), 1u, 16u, 0, 1));
    } else {
        /* 003F98 move.w -$60d6(a5),d2 ; 003F9C sub.w -$60d4(a5),d2 */
        d2 = wset(d2, rd16(m, a5 - 0x60D6u));
        d2 = wset(d2, alu(cc, d2, rd16(m, a5 - 0x60D4u), 16u, 1, 1));
        r->d[2] = d2;
    }
    /* 003FA6 addq.w #$1,-$60d6(a5) */
    wr16(m, a5 - 0x60D6u, (uint16_t)alu(cc, rd16(m, a5 - 0x60D6u), 1u, 16u, 0, 1));
    push_long(m, r, 0x00003FAEu);                    /* 003FAA jsr $4d70.w */
    if (h_004D70(m, r, cc) < 0)
        return -1;
    /* 003FAE lea.l $34(a4),a0 ; 003FB2 move.l a0,$20(a4) ;
     * 003FB6 lea.l $3fbe(pc),a6 ; 003FBA move.l a6,(a4) ; 003FBC rts */
    r->a[0] = a4 + 0x34u;
    wr32(m, a4 + 0x20u, r->a[0]);
    r->a[6] = 0x00003FBEu;
    wr32(m, a4 + 0x0u, r->a[6]);
    r->a[7] += 4u;
    return 0;
}

/* ---- start script 0x0A7F5A of the thrown object (table 0x0A62A2[1]) -----
 * Clears the object's control bits, seeds the RNG-driven variant and jumps
 * into the shared arming tail 0x003F92. */
static int h_0A7F5A(const f3mem_t *m, f3regs_t *r, unsigned *cc)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    uint32_t d0;
    uint16_t w;

    /* 0A7F5A bfclr {1:1} ; 0A7F60 {0:1} ; 0A7F66 {2:1} on $5e(a4) */
    wr8(m, a4 + 0x5Eu, (uint8_t)(rd8(m, a4 + 0x5Eu) & ~0x40u));
    wr8(m, a4 + 0x5Eu, (uint8_t)(rd8(m, a4 + 0x5Eu) & ~0x80u));
    wr8(m, a4 + 0x5Eu, (uint8_t)(rd8(m, a4 + 0x5Eu) & ~0x20u));
    /* 0A7F6C bfclr {12:1} -- the second byte */
    wr8(m, a4 + 0x5Fu, (uint8_t)(rd8(m, a4 + 0x5Fu) & ~0x08u));
    /* 0A7F72/0A7F76/0A7F7A */
    wr16(m, a4 + 0x8Cu, 0u);
    wr16(m, a4 + 0x90u, 0u);
    wr16(m, a4 + 0x94u, 0u);
    /* 0A7F7E bftst {11:1} ; 0A7F84 bne.b $a7fa4 */
    if ((rd8(m, a4 + 0x5Fu) & 0x10u) != 0u)
        goto L_A7FA4;

    /* 0A7F86 jsr $1338.l ; 0A7F8C andi.w #$f,d0 ; 0A7F90 beq.b $a7f9e */
    push_long(m, r, 0x000A7F8Cu);
    if (Ea_001338(m, r) < 0)
        return -1;
    d0 = wset(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x000Fu));
    r->d[0] = d0;
    if ((uint16_t)d0 != 0u) {
        /* 0A7F92 addq.w #$1,-$ad2(a5) ; 0A7F96 andi.w #$f,-$ad2(a5) ;
         * 0A7F9C bne.b $a7fa4 */
        wr16(m, a5 - 0x0AD2u, (uint16_t)(rd16(m, a5 - 0x0AD2u) + 1u));
        w = (uint16_t)(rd16(m, a5 - 0x0AD2u) & 0x000Fu);
        wr16(m, a5 - 0x0AD2u, w);
        if (w != 0u)
            goto L_A7FA4;
    }
    /* 0A7F9E bfset {14:1} */
    wr8(m, a4 + 0x5Fu, (uint8_t)(rd8(m, a4 + 0x5Fu) | 0x02u));

L_A7FA4:
    wr16(m, a4 + 0x56u, 0xFFFFu);                    /* 0A7FA4 move.w #$ffff,$56(a4) */
    /* 0A7FAA bftst {11:1} ; 0A7FB0 beq.b $a7fba */
    if ((rd8(m, a4 + 0x5Fu) & 0x10u) != 0u) {
        d0 = 0x000A8D8Au;                            /* 0A7FB2 move.l #$a8d8a,d0 */
    } else {
        /* 0A7FBA addi.w #$fff0,$46(a4) ; 0A7FC0 move.l #$a8d66,d0 ;
         * 0A7FC6 bftst {14:1} ; 0A7FCC beq.b $a7fd4 */
        wr16(m, a4 + 0x46u, (uint16_t)(rd16(m, a4 + 0x46u) + 0xFFF0u));
        d0 = 0x000A8D66u;
        if ((rd8(m, a4 + 0x5Fu) & 0x02u) != 0u)
            d0 = 0x000A8D78u;                        /* 0A7FCE */
    }
    wr32(m, a4 + 0x1Cu, d0);                         /* 0A7FD4 move.l d0,$1c(a4) */
    /* 0A7FD8 jmp $3f92.l (0x003F92 pops the caller's return address) */
    return h_003F92(m, r, cc);
}

int Ea_003E90(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a4, d1;
    unsigned cc = 0;

    push_movem(m, r, 0x1706u);                       /* 003E90 movem.l d1-d2/a0-a2/a4 */
    push_long(m, r, 0x00003E98u);                    /* 003E94 bsr.w $3f06 */
    if (h_003F06(m, r, &cc) < 0)
        return -1;
    /* 003E98 tst.l d0 ; 003E9A beq.w $3f00 */
    cc = logic_cc(cc, r->d[0], 32u);
    if (r->d[0] == 0u)
        goto L_003F00;
    /* 003E9E jsr $a68fe.l ; 003EA4 tst.l d0 ; 003EA6 beq.w $3f00 */
    push_long(m, r, 0x00003EA4u);
    if (h_0A68FE(m, r, &cc) < 0)
        return -1;
    cc = logic_cc(cc, r->d[0], 32u);
    if (r->d[0] == 0u)
        goto L_003F00;

    a4 = r->a[4];
    wr32(m, a4 + 0x38u, 0u);                         /* 003EAA move.l #$0,$38(a4) */
    /* 003EB2 move.l -$60ba(a5),d1 ; 003EB6 bne.b $3ebc */
    d1 = rd32(m, a5 - 0x60BAu);
    r->d[1] = d1;
    if (d1 == 0u)
        wr32(m, a5 - 0x60BEu, a4);                   /* 003EB8 move.l a4,-$60be(a5) */
    wr32(m, a5 - 0x60BAu, a4);                       /* 003EBC move.l a4,-$60ba(a5) */
    wr32(m, a4 + 0x34u, d1);                         /* 003EC0 move.l d1,$34(a4) */
    if (d1 != 0u) {                                  /* 003EC4 beq.b $3ecc */
        r->a[0] = d1;                                /* 003EC6 movea.l d1,a0 */
        wr32(m, r->a[0] + 0x38u, a4);                /* 003EC8 move.l a4,$38(a0) */
    }
    /* 003ECC move.w -$60c6(a5),$46(a4) ; 003ED2 move.w -$60c4(a5),$4a(a4) ;
     * 003ED8 move.w -$60c0(a5),$5c(a4) */
    wr16(m, a4 + 0x46u, rd16(m, a5 - 0x60C6u));
    wr16(m, a4 + 0x4Au, rd16(m, a5 - 0x60C4u));
    wr16(m, a4 + 0x5Cu, rd16(m, a5 - 0x60C0u));
    /* 003EDE move.w -$60c2(a5),d1 ; 003EE2 move.w d1,$5a(a4) ;
     * 003EE6 subq.w #$1,d1 ; 003EE8 lea.l $a62a2.l,a0 ;
     * 003EEE lsl.w #$2,d1 ; 003EF0 movea.l (a0,d1.w),a1 */
    d1 = wset(r->d[1], rd16(m, a5 - 0x60C2u));
    r->d[1] = d1;
    wr16(m, a4 + 0x5Au, (uint16_t)d1);
    d1 = wset(d1, (uint16_t)((uint16_t)d1 - 1u));
    d1 = wset(d1, (uint16_t)((uint16_t)d1 << 2));
    r->d[1] = d1;
    r->a[0] = 0x000A62A2u;
    r->a[1] = rd32(m, 0x000A62A2u + (uint32_t)(int32_t)(int16_t)d1);
    /* 003EF4 move.l a4,d0 ; 003EF6 movem.l d0,-(a7) ; 003EFA jsr (a1) */
    r->d[0] = a4;
    push_long(m, r, r->d[0]);
    push_long(m, r, 0x00003EFCu);
    switch (r->a[1]) {
    case 0x0A7F48u: if (Ea_0A7F48(m, r) < 0) return -1; break;
    case 0x0A7F4Eu: if (Ea_0A7F4E(m, r) < 0) return -1; break;
    case 0x0A7F5Au: if (h_0A7F5A(m, r, &cc) < 0) return -1; break;
    case 0x0AECA4u: if (Ea_0AECA4(m, r) < 0) return -1; break;
    case 0x0AECB0u: if (Ea_0AECB0(m, r) < 0) return -1; break;
    case 0x0AFF7Cu: if (Ea_0AFF7C(m, r) < 0) return -1; break;
    case 0x0AFF88u: if (Ea_0AFF88(m, r) < 0) return -1; break;
    default: return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                      /* 003EFC movem.l (a7)+,d0 */
    r->a[7] += 4u;

L_003F00:
    r->d[1] = rd32(m, r->a[7] + 0u);                 /* 003F00 movem.l (a7)+ */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[2] = rd32(m, r->a[7] + 16u);
    r->a[4] = rd32(m, r->a[7] + 20u);
    r->a[7] += 24u;
    r->a[7] += 4u;                                   /* 003F04 rts */
    return 0;
}
