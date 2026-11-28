/* ROM 0x15B114: steer the "wanderer" object from the terrain gradient table.
 * The world position (relative to A5+0x1BC4/+0x1BC6) is folded to a cell index
 * (x >> 4 plus the low 6 bits of y << 3), the byte at 0x2674 gives a slope in
 * units of 4, and the two longs at 0x1C54 (index and index-0x100) become the
 * x/y velocities written to +0x64/+0x68 and integrated into +0x46/+0x4A.
 * The step then tail-jumps through the 0x3A9A thunk into the object's handler
 * chain, which for this state reaches 0x15B18E.
 *
 *   15B114  d0 = $46(a4)-$1bc4(a5) ; d1 = $4a(a4)-$1bc6(a5) ; a0 = $d4(a4)
 *   15B128  if (a0 != $4077be) d0 -= $140
 *   15B136  d1 -= $18 ; d0 = asr.w #4 ; d1 = (asl.w #3) & $ffc0 ; d1 += d0
 *   15B144  d0 = (int8) 0x2674(d1.w) ; d0 *= 4 ; d1 = d0 - $100
 *           d1 = (0x1c54,d1.w) << 3 ; d0 = (0x1c54,d0.w) << 3
 *   15B16C  $64(a4) = -d0 ; $68(a4) = -d1
 *   15B178  $46(a4) += $64(a4) ; $4a(a4) += $68(a4)
 *   15B188  jmp $3a9a */
#include "ea_auto.h"

/* .w writes to a data register keep the upper half (the capture convention). */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

/* asr.w/asl.w: 16-bit shifts on the low word. */
static uint16_t asr_w(uint16_t v, unsigned n)
{
    int16_t s = (int16_t)v;

    return s >= 0 ? (uint16_t)(s >> n) : (uint16_t)~((uint16_t)(~s) >> n);
}

static int outside(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea), hi = (int16_t)rd16(m, ea + 2u);

    return (int16_t)v < lo || (int16_t)v > hi;
}

/* 0x15B18E: same gradient step for the second half of the state, then either
 * park the object in the 0x15BA6E/0x15BA96 handler (depending on +0x5A) and
 * jump to the common step 0x003AAC. */
static int Sub_15B18E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0, d1, a0;

    d0 = wset(r->d[0], rd16(m, a4 + 0x0046u));    /* 0x15B18E move.w $46(a4) */
    d0 = wset(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BC4u))); /* 0x15B192 */
    d1 = wset(r->d[1], rd16(m, a4 + 0x004Au));    /* 0x15B196 */
    d1 = wset(d1, (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x1BC6u))); /* 0x15B19A */
    a0 = rd32(m, a4 + 0x00D4u);                   /* 0x15B19E movea.l $d4(a4),a0 */
    r->a[0] = a0;
    if (a0 != 0x004077BEu)                        /* 0x15B1A2 cmpa/beq */
        d0 = wset(d0, (uint16_t)((uint16_t)d0 - 0x130u)); /* 0x15B1AC */

    r->d[0] = d0;
    r->d[1] = d1;

    if (!outside(m, 0x15B202u, (uint16_t)d0) &&   /* 0x15B1B0 cmp2/bcs */
        !outside(m, 0x15B206u, (uint16_t)d1)) {   /* 0x15B1BA cmp2/bcs */
        d0 = wset(d0, rd16(m, a4 + 0x005Au));     /* 0x15B1C4 move.w $5a(a4) */
        d0 = wset(d0, (uint16_t)((uint16_t)d0 - 0x141u)); /* 0x15B1C8 */
        r->d[0] = d0;
        if ((int16_t)(uint16_t)d0 >= 2) {         /* 0x15B1CC cmpi/bge */
            wr32(m, a4 + 0x001Cu, 0x0015BA96u);   /* 0x15B1E8 */
        } else {
            wr32(m, a4 + 0x001Cu, 0x0015BA6Eu);   /* 0x15B1D2 */
        }
        r->a[0] = a4 + 0x0034u;                   /* 0x15B1DA/0x15B1F0 lea */
        wr32(m, a4 + 0x0020u, r->a[0]);           /* 0x15B1DE/0x15B1F4 */
        wr16(m, a4 + 0x0044u, 0u);                /* 0x15B1E2/0x15B1F8 */
    }

    return Ea_003AAC(m, r);                       /* 0x15B1FC jmp $3aac */
}

int Ea_15B114(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0, d1, a0;
    uint32_t v0, v1;
    uint8_t slope;

    d0 = wset(r->d[0], rd16(m, a4 + 0x0046u));    /* 0x15B114 move.w $46(a4),d0 */
    d0 = wset(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BC4u))); /* 0x15B118 */
    d1 = wset(r->d[1], rd16(m, a4 + 0x004Au));    /* 0x15B11C */
    d1 = wset(d1, (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x1BC6u))); /* 0x15B120 */

    a0 = rd32(m, a4 + 0x00D4u);                   /* 0x15B124 movea.l $d4(a4),a0 */
    if (a0 != 0x004077BEu)                        /* 0x15B128 cmpa/beq */
        d0 = wset(d0, (uint16_t)((uint16_t)d0 - 0x140u)); /* 0x15B132 */

    d1 = wset(d1, (uint16_t)((uint16_t)d1 - 0x18u));  /* 0x15B136 subi.w #$18 */
    d0 = wset(d0, asr_w((uint16_t)d0, 4));        /* 0x15B13A asr.w #4 */
    d1 = wset(d1, (uint16_t)((uint16_t)d1 << 3)); /* 0x15B13C asl.w #3 */
    d1 = wset(d1, (uint16_t)((uint16_t)d1 & 0xFFC0u)); /* 0x15B13E andi.w */
    d1 = wset(d1, (uint16_t)((uint16_t)d1 + (uint16_t)d0)); /* 0x15B142 add.w */

    slope = rd8(m, 0x002674u + (uint32_t)(int32_t)(int16_t)(uint16_t)d1); /* 0x15B14A */
    d0 = wset(d0, (uint16_t)(int16_t)(int8_t)slope); /* 0x15B14E ext.w */
    d0 = wset(d0, (uint16_t)(int16_t)(int8_t)slope); /* 0x15B150 ext.w */
    d0 = wset(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d0)); /* 0x15B152 */
    d0 = wset(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d0)); /* 0x15B154 */
    d1 = wset(d1, (uint16_t)d0);                  /* 0x15B156 move.w d0,d1 */
    d1 = wset(d1, (uint16_t)((uint16_t)d1 - 0x100u)); /* 0x15B158 subi.w #$100 */

    a0 = 0x00001C54u;                             /* 0x15B15C lea $1c54.w,a0 */
    v1 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d1); /* 0x15B160 */
    v0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d0); /* 0x15B164 */
    v0 = v0 << 3;                                 /* 0x15B168 asl.l #3 */
    v1 = v1 << 3;                                 /* 0x15B16A asl.l #3 */
    v0 = 0u - v0;                                 /* 0x15B16C neg.l */
    wr32(m, a4 + 0x0064u, v0);                    /* 0x15B16E move.l d0,$64(a4) */
    v1 = 0u - v1;                                 /* 0x15B172 neg.l */
    wr32(m, a4 + 0x0068u, v1);                    /* 0x15B174 move.l d1,$68(a4) */
    r->d[1] = v1;

    d0 = rd32(m, a4 + 0x0064u);                   /* 0x15B178 move.l $64(a4),d0 */
    wr32(m, a4 + 0x0046u, rd32(m, a4 + 0x0046u) + d0); /* 0x15B17C add.l */
    d0 = rd32(m, a4 + 0x0068u);                   /* 0x15B180 */
    wr32(m, a4 + 0x004Au, rd32(m, a4 + 0x004Au) + d0); /* 0x15B184 */
    r->d[0] = d0;

    /* 0x15B188 jmp $3a9a: A0 = *(A4+0x10) and then the 0x3AA0/0x3AA6 thunks. */
    {
        uint32_t t = rd32(m, a4 + 0x0010u);
        for (int i = 0; i < 4; i++) {
            if (t == 0x00003AA0u)
                t = rd32(m, a4 + 0x0014u);
            else if (t == 0x00003AA6u)
                t = rd32(m, a4 + 0x0018u);
            else
                break;
        }
        r->a[0] = t;
        switch (t) {
        case 0x0015B18Eu: return Sub_15B18E(m, r);
        case 0x00003AACu: return Ea_003AAC(m, r);
        case 0x00003B96u: return Ea_003B96(m, r);
        default: return -1;
        }
    }
}
