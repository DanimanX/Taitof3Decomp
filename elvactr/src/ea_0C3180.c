/* ROM 0x0C3180: per-frame step of the object at A4.
 *
 *   0C3180  jsr 0x0C0E92                     shared object preamble
 *   0C3186  jsr 0x0C3C44                     spawn the "contact" objects
 *   0C318C  jsr 0x0C2062                     refresh the camera/view block
 *   0C3192  tst.w A5+0x1BEE ; bne 0x0C31DA   global "blocked" mode?
 *   0C3198  jsr 0x0C216E ; beq 0x0C31BA      may the object step that way?
 *   0C31A0  jsr 0x0C2216                     (yes) re-init the pose from 0x0C21EC
 *   0C31A6  clr.l A4+0x52 ; bsr 0x0C38F0     play the pose sound
 *   0C31AE  movea.l ([A4+0x72],4),A0 ; jmp (A0)   run the pose handler
 *   0C31BA  jsr 0x0C20D6 ; beq 0x0C31DA      (no) landing probe
 *   0C31C2  jsr 0x0C2204                     re-init the pose from 0x0C21F8
 *   0C31C8  clr.l A4+0x52 ; bsr 0x0C38F0 ; movea.l ([A4+0x72],4),A0 ; jmp (A0)
 *   0C31DA  jsr 0x0C2416                     tick the pose animation
 *   0C31E0  jsr 0x0C2706
 *   0C31E6  jmp 0x0C24D4                     tail-jump: floor contact + sound
 *
 * The pose handler is the long at [A4+0x72]+4; the pose tables hold
 * 0x0C382A / 0x0C3880 there, i.e. code that is not part of this routine.
 * If either jmp (a0) is ever reached the draft returns -1 (not decompiled).
 *
 * 0x0C20D6 always answers D2 = 0: its 0x0C2140 bpl follows 0x0BD546, which
 * leaves D0 = 0/1/2 (N clear), so the 0x0C216A moveq #$0 wins on every input
 * and 0x0C31C2 is dead. 0x0C2204 is kept as the prologue-only helper. */
#include "ea_auto.h"

/* bftst (a0){d0:1} at 0x0BD538: the bit offset is the column in D0 (dynamic), counted from the MSB of (a0). */
#define EA_MAP_BIT(m, a0, col) (rd8((m), (a0) + ((uint32_t)(uint16_t)(col) >> 3)) & (0x80u >> ((uint16_t)(col) & 7u)))

/* ---- 0x0BD516 / 0x0BD546: the object probes 0x0C20D6 uses ---------------- */

static int s_outside(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea), hi = (int16_t)rd16(m, ea + 2u);
    return (int16_t)v < lo || (int16_t)v > hi;
}

static uint16_t s_asr16(uint16_t v, unsigned n)
{
    int16_t s = (int16_t)v;
    return s >= 0 ? (uint16_t)(s >> n) : (uint16_t)~((uint16_t)(~s) >> n);
}

/* 0x0BD516: probe one tile: D0.b = 0xFF when bit 7 of the tile byte is set. */
static void s_BD516(const f3mem_t *m, uint32_t a5, uint32_t *d0p, uint32_t *d1p,
                    uint32_t *a0p)
{
    uint32_t d0 = *d0p, d1 = *d1p, a0 = *a0p;
    uint16_t v;

    v = (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x0998u));
    v = s_asr16(v, 2);
    d0 = set_word(d0, v);
    if ((uint16_t)d0 >= rd16(m, a5 + 0x099Cu)) {           /* 0x0BD520 bcc */
        d0 = 0u;
        *d0p = d0; *d1p = d1; *a0p = a0;
        return;
    }
    v = (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x099Au));
    v = s_asr16(v, 1);
    d1 = set_word(d1, v);
    if ((uint16_t)d1 >= rd16(m, a5 + 0x099Eu)) {           /* 0x0BD52C bcc */
        d0 = 0u;
        *d0p = d0; *d1p = d1; *a0p = a0;
        return;
    }
    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;         /* 0x0BD52E ext.l */
    a0 = rd32(m, a5 + 0x0994u);                            /* 0x0BD530 */
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d1 * 2u);
    /* 0x0BD538 bftst (a0){0:1} ; sne.b d0 ; ext.w d0 */
    d0 = set_word(d0, (EA_MAP_BIT(m, a0, d0)) ? 0xFFFFu : 0x0000u);

    *d0p = d0; *d1p = d1; *a0p = a0;
}

/* 0x0BD546: find the object under (D0,D1); 0 none, 1 body hit, 2 extra box. */
static uint16_t s_BD546(const f3mem_t *m, uint32_t a5, uint32_t *d0p, uint32_t *d1p,
                        uint32_t *a0p)
{
    uint32_t d0 = *d0p, d1 = *d1p, a0 = *a0p;
    uint16_t sd0 = (uint16_t)d0, sd1 = (uint16_t)d1;
    uint32_t d2, a1;

    s_BD516(m, a5, &d0, &d1, &a0);
    if ((uint16_t)d0 != 0u) {                              /* 0x0BD550 bne */
        d0 = (d0 & 0xFFFF0000u) | sd0;
        d1 = (d1 & 0xFFFF0000u) | sd1;
        *d0p = d0; *d1p = d1; *a0p = a0;
        return (uint16_t)d0;
    }
    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)(sd0);                         /* 0x0BD54C movem.w */
    d1 = (uint32_t)(int32_t)(int16_t)(uint16_t)(sd1);
    if ((int16_t)rd16(m, 0x41B818u) < 0) {                 /* 0x0BD558 bmi */
        d0 = 0u;
        *d0p = d0; *d1p = d1; *a0p = a0;
        return 0u;
    }
    d2 = rd16(m, 0x41B818u);
    a1 = 0x41B81Cu;
    for (;;) {
        a0 = rd32(m, a1);
        a1 += 4u;
        if (!s_outside(m, a0 + 0x34u, (uint16_t)d0)) {
            if (!s_outside(m, a0 + 0x3Cu, (uint16_t)d1)) {
                d0 = 1u;
                break;
            }
        }
        if (rd32(m, a0 + 0x24u) != 0u) {
            if (!s_outside(m, a0 + 0x24u, (uint16_t)d0)) {
                if (!s_outside(m, a0 + 0x2Cu, (uint16_t)d1)) {
                    d0 = 2u;
                    break;
                }
            }
        }
        if (d2 == 0u) {
            d0 = 0u;
            break;
        }
        d2--;
    }
    *d0p = d0; *d1p = d1; *a0p = a0;
    return (uint16_t)d0;
}

/* ---- 0x0C20D6: may the object step / land the way it points? ----------- */

/* 0x0C20D6: reject a dead (+0x9C null), falling (+0x86 negative) or
 * non-airborne (+0x42 <= 0) or otherwise flagged (+0x46 non-zero) object,
 * offset the surface height A4+0xE2+A4+0xA0 by +-6 when bit 13 of the
 * [A4+0xAE]+0xC record is set, probe the floor with 0x0BD8CE and the object
 * box with 0x0BD546, and return D2 = 0 (the ROM's moveq at 0x0C216A). */
static void h_C20D6(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a0 = r->a[0], ptr;
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];

    if (rd32(m, a4 + 0x009Cu) == 0u)                       /* 0x0C20DA beq.w */
        goto L_C216A;
    if ((int16_t)rd16(m, a4 + 0x0086u) < 0)                /* 0x0C20E2 bmi.w */
        goto L_C216A;
    if ((int32_t)rd32(m, a4 + 0x0042u) <= 0)               /* 0x0C20EA ble.b */
        goto L_C216A;
    if (rd16(m, a4 + 0x0046u) != 0u)                       /* 0x0C20F0 bne.b */
        goto L_C216A;

    d2 = set_word(r->d[2], (uint16_t)(rd16(m, a4 + 0x00E2u) + rd16(m, a4 + 0x00A0u)));
    d3 = set_word(r->d[3], rd16(m, a4 + 0x0066u));         /* 0x0C20FA */
    /* 0x0C20FE move.l ([$ae,a4],$c),d0 */
    ptr = rd32(m, a4 + 0x00AEu);
    d0 = rd32(m, ptr + 0x000Cu) & 0x00002000u;             /* 0x0C2106 andi.l #$2000 */
    if (d0 != 0u) {                                        /* 0x0C210C beq */
        if (rd16(m, a4 + 0x006Au) != 0u)                   /* 0x0C2112 bne */
            d2 = set_word(d2, (uint16_t)((uint16_t)d2 + 6u)); /* 0x0C2118 */
        else
            d2 = set_word(d2, (uint16_t)((uint16_t)d2 - 6u)); /* 0x0C2114 */
    }

    d1 = set_word(r->d[1], (uint16_t)d3);                  /* 0x0C211A move.w d3,d1 */
    d0 = set_word(d0, (uint16_t)d2);                       /* 0x0C211C move.w d2,d0 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 1u));      /* 0x0C211E addq.w #1,d1 */
    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x000C2126u);                          /* 0x0C2120 jsr $bd8ce */
    Ea_0BD8CE(m, r);
    d0 = r->d[0];
    a0 = r->a[0];

    d1 = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x00EAu) + rd16(m, a4 + 0x00A4u)));
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 1u));      /* 0x0C212E subq.w #1,d1 */
    /* 0x0C2130 cmp.w d0,d1 ; 0x0C2132 bgt.b $c216a */
    if ((int16_t)(uint16_t)d1 > (int16_t)(uint16_t)d0)
        goto L_C216A;
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 - (uint16_t)d0)); /* 0x0C2134 sub.w d0,d3 */
    d1 = set_word(d1, (uint16_t)d0);                       /* 0x0C2136 move.w d0,d1 */
    d0 = set_word(d0, (uint16_t)d2);                       /* 0x0C2138 move.w d2,d0 */
    r->d[0] = d0;
    r->d[1] = d1;
    (void)s_BD546(m, a5, &d0, &d1, &a0);                   /* 0x0C213A jsr $bd546 */
    /* 0x0C2140 bpl.b $c216a: 0x0BD546 leaves D0 = 0/1/2, so N is always
     * clear here and the branch is always taken. The tail it skips
     * (0x0C2142..0x0C2168: A4+0xF4 probe, subq #2/bne, A0+4/A0+0x1E test,
     * neg.w d3, moveq #$ff,d2) is dead ROM code on every input. */

L_C216A:
    r->d[0] = d0;                                          /* 0x0C216A moveq #$0,d2 */
    r->d[1] = d1;
    r->d[2] = 0u;
    r->d[3] = d3;
    r->a[0] = a0;
    r->a[7] += 4u;                                         /* 0x0C216C rts */
}

/* ---- 0x0C2204: pose re-init from the second table ---------------------- */

/* 0x0C2204: 0x0C2216 with the other pose table - it stores 0x0C21F8[A4+0x4E]
 * in A4+0x72 and then falls into the shared tail at 0x0C2226 (Ea_0C2216's
 * body). That tail is not duplicated here; the path is reported as not
 * decompiled instead of being faked. It is unreachable from 0x0C3180 (the
 * 0x0C20D6 probe always answers D2 = 0). */
static int h_C2204(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t a0, d0;

    d0 = set_word(r->d[0], rd16(m, a4 + 0x004Eu));         /* 0x0C2208 move.w $4e(a4),d0 */
    /* 0x0C220C movea.l $c21f8(pc,d0.w),a0: EA = 0x0C21F8 + d0.w*4 */
    a0 = rd32(m, 0x000C21F8u + 4u * (uint32_t)(int32_t)(int16_t)(uint16_t)d0);
    wr32(m, a4 + 0x0072u, a0);                             /* 0x0C2210 move.l a0,$72(a4) */
    r->a[0] = a0;
    /* 0x0C2214 bra.b $c2226 -> shared tail, not translated */
    return -1;
}

/* ---- 0x0C2416: tick the pose animation --------------------------------- */

/* 0x0C2416: run 0x0C25A6, age the A4+0x70 timer, and when the object has a
 * live pose (A4+0x80, bit 9 of [A4+0x9C]+0x20) and its pose record's +0x2E
 * word is negative, latch A4+0xBA/0xBE into the screen position A4+0x82C/0x82E.
 * It then resolves the pose row at [[A4+0x9C]+0x2A], picks the frame for the
 * direction A4+4, samples 0xBDE8C one tile over, plays the step sound through
 * 0x002F3A (and the 0x34A0 spatial command when [A4+0x9C]+0x30 is negative),
 * and copies A4+0x80 to A4+0x830. */
static void h_C2416(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a1, d0, d1, d2, d3;
    uint16_t w;

    push_long(m, r, 0x000C241Au);                          /* 0x0C2416 bsr.w $c25a6 */
    Ea_0C25A6(m, r);

    a4 = r->a[4];
    wr16(m, a4 + 0x0846u, 0u);                             /* 0x0C241A clr.w $846(a4) */
    if ((int16_t)rd16(m, a4 + 0x0070u) >= 0)               /* 0x0C241E tst.w/bmi */
        wr16(m, a4 + 0x0070u, (uint16_t)(rd16(m, a4 + 0x0070u) - 1u)); /* 0x0C2424 */

    if (rd16(m, a4 + 0x0080u) == 0u)                       /* 0x0C2428 tst.w/beq.w */
        goto L_C24CC;
    /* 0x0C2430 bftst ([$9c,a4],$20){9:1}: memory bit offset 9 = mask 0x40 of
     * byte +0x21 (the MSB of the first byte is offset 0). */
    if ((rd8(m, rd32(m, a4 + 0x009Cu) + 0x0021u) & 0x40u) == 0u) /* 0x0C243A beq.w */
        goto L_C24CC;
    /* 0x0C243E tst.w ([$9c,a4],$2e) ; 0x0C2446 bpl.b $c2462 */
    if ((int16_t)rd16(m, rd32(m, a4 + 0x009Cu) + 0x002Eu) >= 0)
        goto L_C2462;
    if ((int16_t)rd16(m, a4 + 0x0070u) < 0)                /* 0x0C2448 bmi.w */
        goto L_C24CC;
    wr16(m, a4 + 0x082Cu, rd16(m, a4 + 0x00BAu));          /* 0x0C2450 */
    wr16(m, a4 + 0x082Eu, rd16(m, a4 + 0x00BEu));          /* 0x0C2456 */
    wr16(m, a4 + 0x0070u, 0xFFFFu);                        /* 0x0C245C */

L_C2462:
    a1 = rd32(m, rd32(m, a4 + 0x009Cu) + 0x002Au);         /* 0x0C2462 movea.l ([$9c,a4],$2a),a1 */
    d1 = set_word(r->d[1], rd16(m, a1));                   /* 0x0C246A move.w (a1)+,d1 */
    a1 += 2u;
    if ((uint16_t)d1 == 0u)                                /* 0x0C246C beq.b $c2484 */
        goto L_C2484;
    d0 = set_word(r->d[0], rd16(m, a5 - 0x785Eu));         /* 0x0C246E move.w -$785e(a5),d0 */
    w = (uint16_t)d0;
    w = (uint16_t)((uint16_t)(w << 8) | (uint16_t)(w >> 8)); /* 0x0C2472 rol.w #8,d0 */
    d0 = set_word(d0, w);
    d0 = (uint32_t)(uint16_t)d0 * (uint32_t)(uint16_t)d1;  /* 0x0C2474 mulu.w d1,d0 */
    d0 = (d0 << 16) | (d0 >> 16);                          /* 0x0C2476 swap d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 << 3));      /* 0x0C2478 lsl.w #3,d0 */
    /* 0x0C247A tst.l (a1,d0.w) ; 0x0C247E ble.w $c24cc */
    if ((int32_t)rd32(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d0) <= 0)
        goto L_C24CC;
    a1 += (uint32_t)(int32_t)(int16_t)(uint16_t)d0;        /* 0x0C2482 adda.w d0,a1 */

L_C2484:
    d0 = set_word(r->d[0], rd16(m, a4 + 0x0004u));         /* 0x0C2484 */
    /* 0x0C2488 movea.l (a1,d0.w*4),a1 */
    a1 = rd32(m, a1 + 4u * (uint32_t)(int32_t)(int16_t)(uint16_t)d0);
    r->a[1] = a1;
    d1 = set_word(r->d[1], rd16(m, a4 + 0x082Eu));         /* 0x0C248C */
    d0 = set_word(r->d[0], rd16(m, a4 + 0x082Cu));         /* 0x0C2490 */
    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x000C249Au);                          /* 0x0C2494 jsr $bde8c */
    Ea_0BDE8C(m, r);
    a1 = r->a[1];
    d0 = r->d[0];
    d3 = set_word(r->d[3], rd16(m, a1 + 2u * (uint32_t)(int32_t)(int16_t)(uint16_t)d0)); /* 0x0C249A */
    d2 = set_word(r->d[2], rd16(m, a4 + 0x082Cu));         /* 0x0C249E */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 - rd16(m, a5 + 0x1BC8u))); /* 0x0C24A2 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 - 0x00A0u)); /* 0x0C24A6 subi.w */
    d2 = set_word(d2, s_asr16((uint16_t)d2, 1));           /* 0x0C24AA asr.w #1,d2 */
    r->d[2] = d2;
    r->d[3] = d3;
    push_word(m, r, (uint16_t)r->d[3]);                    /* 0x0C24AC move.w d3,-(a7) */
    push_long(m, r, 0x000C24B4u);                          /* 0x0C24AE jsr $2f3a */
    Ea_002F3A(m, r);
    r->a[7] += 2u;                                         /* 0x0C24B4 addq.l #2,a7 */

    /* 0x0C24B6 tst.w ([$9c,a4],$30) ; 0x0C24BE bpl.b $c24cc */
    if ((int16_t)rd16(m, rd32(m, a4 + 0x009Cu) + 0x0030u) >= 0)
        goto L_C24CC;
    push_word(m, r, (uint16_t)r->d[2]);                    /* 0x0C24C0 move.w d2,-(a7) */
    push_word(m, r, (uint16_t)r->d[3]);                    /* 0x0C24C2 move.w d3,-(a7) */
    push_long(m, r, 0x000C24CAu);                          /* 0x0C24C4 jsr $34a0 */
    Ea_0034A0(m, r);
    r->a[7] += 4u;                                         /* 0x0C24CA addq.l #4,a7 */

L_C24CC:
    a4 = r->a[4];
    wr16(m, a4 + 0x0830u, rd16(m, a4 + 0x0080u));          /* 0x0C24CC */
    r->a[7] += 4u;                                         /* 0x0C24D2 rts */
}

/* ---- entry ------------------------------------------------------------- */

int Ea_0C3180(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000C3186u);                          /* 0x0C3180 jsr $c0e92 */
    Ea_0C0E92(m, r);

    push_long(m, r, 0x000C318Cu);                          /* 0x0C3186 jsr $c3c44 */
    Ea_0C3C44(m, r);

    push_long(m, r, 0x000C3192u);                          /* 0x0C318C jsr $c2062 */
    Ea_0C2062(m, r);

    if (rd16(m, r->a[5] + 0x1BEEu) != 0u)                  /* 0x0C3192 tst.w/0x0C3196 bne */
        goto L_C31DA;

    push_long(m, r, 0x000C319Eu);                          /* 0x0C3198 jsr $c216e */
    Ea_0C216E(m, r);
    if (r->d[2] != 0u) {                                   /* 0x0C319E beq.b */
        push_long(m, r, 0x000C31A6u);                      /* 0x0C31A0 jsr $c2216 */
        Ea_0C2216(m, r);
        wr32(m, r->a[4] + 0x0052u, 0u);                    /* 0x0C31A6 clr.l $52(a4) */
        push_long(m, r, 0x000C31AEu);                      /* 0x0C31AA bsr.w $c38f0 */
        Ea_0C38F0(m, r);
        /* 0x0C31AE movea.l ([$72,a4],$4),a0 ; 0x0C31B6 jmp (a0): the pose
         * handler (0x0C382A / 0x0C3880 in the tables) is not translated. */
        r->a[0] = rd32(m, rd32(m, r->a[4] + 0x0072u) + 4u);
        return -1;
    }

    push_long(m, r, 0x000C31C0u);                          /* 0x0C31BA jsr $c20d6 */
    h_C20D6(m, r);
    if (r->d[2] == 0u)                                     /* 0x0C31C0 beq.b */
        goto L_C31DA;

    if (h_C2204(m, r) < 0)                                 /* 0x0C31C2 jsr $c2204 */
        return -1;
    wr32(m, r->a[4] + 0x0052u, 0u);                        /* 0x0C31C8 clr.l $52(a4) */
    push_long(m, r, 0x000C31D0u);                          /* 0x0C31CC bsr.w $c38f0 */
    Ea_0C38F0(m, r);
    r->a[0] = rd32(m, rd32(m, r->a[4] + 0x0072u) + 4u);    /* 0x0C31D0 */
    return -1;                                             /* 0x0C31D8 jmp (a0) */

L_C31DA:
    push_long(m, r, 0x000C31E0u);                          /* 0x0C31DA jsr $c2416 */
    h_C2416(m, r);
    push_long(m, r, 0x000C31E6u);                          /* 0x0C31E0 jsr $c2706 */
    Ea_0C2706(m, r);
    return Ea_0C24D4(m, r);                                /* 0x0C31E6 jmp $c24d4.l */
}
