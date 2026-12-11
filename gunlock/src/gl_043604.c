/* ROM 0x043604: stage-3 boss phase dispatcher. When the phase word A4+0xF2
 * (or A4+0x13A when A4+0xF2 is negative) reads 1, (re)arm the two limb
 * handlers 0x459EE/0x461DE through 0x045938/0x046128 and clear the boss motion
 * vectors A4+0x18/0x1C; when it reads anything but 3 (and A4+0xF0/A4+0x138 are
 * not 3 either) fall straight into the shared monitor tail 0x043976.
 *
 * 0x043976 and the boss tick are not functions.tsv entries, so they travel with
 * this file exactly as in src/gl_0436A4.c. */
#include "gl_auto.h"

#define W16(reg, v) do { (reg) = ((reg) & 0xFFFF0000u) | (uint16_t)(v); } while (0)
#define B8(reg, v)  do { (reg) = ((reg) & 0xFFFFFF00u) | (uint8_t)(v); } while (0)
static int16_t boss_dec(const f3mem_t *m, uint32_t addr)
{
    uint16_t value = (uint16_t)(rd16(m, addr) - 1u);
    wr16(m, addr, value);
    return (int16_t)value;
}

/* ROM 0x03A8EA: pick player target slot into A1. */
static int sGl_03A8EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint8_t active = rd8(m, a5 - 0x34EEu);
    r->d[0] = rd32(m, a4 + 8u);
    r->d[1] = rd32(m, a4 + 12u);
    B8(r->d[4], active);
    if ((active & 2u) == 0u) {
        r->a[1] = a5 - 0x34ECu;
    } else {
        r->a[1] = a5 - 0x33ECu;
        if (active & 1u) {
            push_long(m, r, r->d[1]); push_long(m, r, r->d[0]);
            r->d[2] = rd32(m, a5 - 0x34E4u); r->d[3] = rd32(m, a5 - 0x34E0u);
            push_long(m, r, 0x0003A912u); if (Gl_00B7B6(m, r) < 0) return -1;
            W16(r->d[4], r->d[1]);
            r->d[0] = rd32(m, r->a[7]); r->d[1] = rd32(m, r->a[7] + 4u); r->a[7] += 8u;
            r->d[2] = rd32(m, a5 - 0x33E4u); r->d[3] = rd32(m, a5 - 0x33E0u);
            push_long(m, r, 0x0003A924u); if (Gl_00B7B6(m, r) < 0) return -1;
            if ((uint16_t)r->d[1] > (uint16_t)r->d[4]) {
                W16(r->d[1], r->d[4]); r->a[1] = a5 - 0x34ECu;
            }
        }
    }
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0464F4: limb 0x138 tick (airborne path). */
static int sGl_0466BE(const f3mem_t *m, f3regs_t *r);

static int sGl_0464F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    if (rd8(m, a4 + 0x174u) != 0u) {                    /* 0x0464F4 tst.b $174(a4) ; bne $4652c */
        r->d[0] = rd32(m, a4 + 0x154u);                 /* 0x046514 movem.l $154(a4), d0-d2 */
        r->d[1] = rd32(m, a4 + 0x158u);
        r->d[2] = rd32(m, a4 + 0x15Cu);
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);    /* 0x04651A asr.l #$4, d0 */
        r->d[1] = (uint32_t)((int32_t)r->d[1] >> 4);    /* 0x04651C */
        r->d[2] = (uint32_t)((int32_t)r->d[2] >> 4);    /* 0x04651E */
        wr32(m, a4 + 0x154u, rd32(m, a4 + 0x154u) - r->d[0]); /* 0x046520 */
        wr32(m, a4 + 0x158u, rd32(m, a4 + 0x158u) - r->d[1]); /* 0x046524 */
        wr32(m, a4 + 0x15Cu, rd32(m, a4 + 0x15Cu) - r->d[2]); /* 0x046528 */
        r->d[0] = rd32(m, a4 + 0x154u);                 /* 0x04652C movem.l $154(a4), d0-d2 */
        r->d[1] = rd32(m, a4 + 0x158u);
        r->d[2] = rd32(m, a4 + 0x15Cu);
        wr32(m, a4 + 0x148u, rd32(m, a4 + 0x148u) + r->d[0]); /* 0x046532 */
        wr32(m, a4 + 0x14Cu, rd32(m, a4 + 0x14Cu) + r->d[1]); /* 0x046536 */
        wr32(m, a4 + 0x150u, rd32(m, a4 + 0x150u) + r->d[2]); /* 0x04653A */
    } else {
        r->d[0] = rd32(m, a4 + 0x08u) + rd32(m, a4 + 0x160u); /* 0x0464FA..0x046500 */
        r->d[1] = rd32(m, a4 + 0x0Cu) + rd32(m, a4 + 0x164u); /* 0x046504 */
        r->d[2] = rd32(m, a4 + 0x10u) + rd32(m, a4 + 0x168u); /* 0x046508 */
        wr32(m, a4 + 0x148u, r->d[0]);                  /* 0x04650C movem.l d0-d2, $148(a4) */
        wr32(m, a4 + 0x14Cu, r->d[1]);
        wr32(m, a4 + 0x150u, r->d[2]);
    }

    /* 0x04653E */
    if ((int16_t)rd16(m, a4 + 0x13Au) < 0)              /* 0x04653E tst.w $13a(a4) ; bmi.w $46636 */
        goto tail;
    if (rd32(m, a4 + 0x150u) != 0u)                     /* 0x046546 tst.l $150(a4) ; bne.w $4660a */
        goto airborne;

    /* 0x04654E ground path */
    if (rd8(m, a4 + 0x142u) == 0u) {                    /* 0x04654E tst.b $142(a4) ; bne.b $465ac */
        r->d[2] = rd32(m, a4 + 0x148u);                 /* 0x046554 move.l $148(a4), d2 */
        r->d[4] = rd32(m, a4 + 0x14Cu);                 /* 0x046558 move.l $14c(a4), d4 */
        r->d[3] = r->d[2];                              /* 0x04655C move.l d2, d3 */
        r->d[5] = r->d[4];                              /* 0x04655E move.l d4, d5 */
        r->d[2] -= 0x1200u;                             /* 0x046560 subi.l #$1200, d2 */
        r->d[3] += 0x0800u;                             /* 0x046566 addi.l #$800, d3 */
        r->d[4] -= 0x2800u;                             /* 0x04656C subi.l #$2800, d4 */
        r->d[5] -= 0x1000u;                             /* 0x046572 subi.l #$1000, d5 */
        push_long(m, r, 0x0004657Eu);                   /* 0x046578 jsr $25676.l */
        push_long(m, r, 0x0002567Au);
        if (Gl_0256AA(m, r) < 0) return -1;
        if (Gl_025930(m, r) < 0) return -1;
        W16(r->d[0], (uint16_t)r->d[1]);                /* 0x04657E move.w d1, d0 */
        if ((uint16_t)r->d[0] != 0u) {                  /* 0x046580 beq.b $465ac */
            if (rd8(m, a4 + 0x6Fu) == 0u) {             /* 0x046582 tst.b $6f(a4) ; bne.b $465a0 */
                W16(r->d[0], (uint16_t)r->d[0] & 0x3FFFu); /* 0x046588 andi.w #$3fff, d0 */
                w = (uint16_t)(rd16(m, a4 + 0x13Au) - (uint16_t)r->d[0]); /* 0x04658C */
                wr16(m, a4 + 0x13Au, w);
                if ((w & 0x8000u) != 0u)                /* 0x046590 bmi.w $466e6 */
                    goto arm_break;
                if ((int16_t)rd16(m, a4 + 0x13Au) <= 0x0027) { /* 0x046594 cmpi.w #$27 ; bgt.b $465a0 */
                    push_long(m, r, 0x000465A0u);       /* 0x04659C jsr $466be(pc) */
                    if (sGl_0466BE(m, r) < 0) return -1;
                }
            }
            if ((int16_t)rd16(m, a4 + 0x140u) < 0)      /* 0x0465A0 tst.w $140(a4) ; bpl.b $465ac */
                wr16(m, a4 + 0x140u, 1u);               /* 0x0465A6 move.w #$1, $140(a4) */
        }
    }

    /* 0x0465AC second hit scan */
    r->d[2] = rd32(m, a4 + 0x148u);                     /* 0x0465AC movem.l $148(a4), d2/d4 */
    r->d[4] = rd32(m, a4 + 0x14Cu);
    r->d[3] = r->d[2];                                  /* 0x0465B4 move.l d2, d3 */
    r->d[5] = r->d[4];                                  /* 0x0465B6 move.l d4, d5 */
    r->d[2] -= 0x1000u;                                 /* 0x0465B8 subi.l #$1000, d2 */
    r->d[3] += 0x1000u;                                 /* 0x0465BE addi.l #$1000, d3 */
    r->d[4] -= 0x1000u;                                 /* 0x0465C4 subi.l #$1000, d4 */
    r->d[5] += 0x2600u;                                 /* 0x0465CA addi.l #$2600, d5 */
    push_long(m, r, 0x000465D6u);                       /* 0x0465D0 jsr $25676.l */
    push_long(m, r, 0x0002567Au);
    if (Gl_0256AA(m, r) < 0) return -1;
    if (Gl_025930(m, r) < 0) return -1;
    W16(r->d[0], (uint16_t)r->d[1]);                    /* 0x0465D6 move.w d1, d0 */
    if ((uint16_t)r->d[0] != 0u) {                      /* 0x0465D8 beq.b $4660a */
        if (rd8(m, a4 + 0x6Fu) == 0u) {                 /* 0x0465DA tst.b $6f(a4) ; bne.b $465fe */
            W16(r->d[0], (uint16_t)r->d[0] & 0x3FFFu);  /* 0x0465E0 andi.w #$3fff, d0 */
            w = (uint16_t)(rd16(m, a4 + 0x13Au) - (uint16_t)r->d[0]); /* 0x0465E4 */
            wr16(m, a4 + 0x13Au, w);
            if ((w & 0x8000u) != 0u)                    /* 0x0465E8 bmi.w $466e6 */
                goto arm_break;
            if (rd8(m, a4 + 0x142u) != 0u)              /* 0x0465EC tst.b $142(a4) ; bne.b $465fe */
                goto l_465FE;
            if ((int16_t)rd16(m, a4 + 0x13Au) <= 0x0027) { /* 0x0465F2 cmpi.w #$27 ; bgt.b $465fe */
                push_long(m, r, 0x000465FEu);           /* 0x0465FA jsr $466be(pc) */
                if (sGl_0466BE(m, r) < 0) return -1;
            }
        }
l_465FE:
        if ((int16_t)rd16(m, a4 + 0x140u) < 0)          /* 0x0465FE tst.w $140(a4) ; bpl.b $4660a */
            wr16(m, a4 + 0x140u, 1u);                   /* 0x046604 move.w #$1, $140(a4) */
    }

airborne: /* 0x04660A */
    r->a[0] = a4 + 0x16Cu;                              /* 0x04660A lea.l $16c(a4), a0 */
    push_long(m, r, 0x00046614u);                       /* 0x04660E jsr $307f8.l */
    if (Gl_0307F8(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] != 0u) {                      /* 0x046614 beq.b $46636 */
        if (rd8(m, a4 + 0x6Fu) == 0u) {                 /* 0x046616 tst.b $6f(a4) ; bne.b $4662a */
            W16(r->d[0], (uint16_t)r->d[1]);            /* 0x04661C move.w d1, d0 */
            W16(r->d[0], (uint16_t)r->d[0] & 0x3FFFu);  /* 0x04661E andi.w #$3fff, d0 */
            w = (uint16_t)(rd16(m, a4 + 0x13Au) - (uint16_t)r->d[0]); /* 0x046622 */
            wr16(m, a4 + 0x13Au, w);
            if ((w & 0x8000u) != 0u)                    /* 0x046626 bmi.w $466e6 */
                goto arm_break;
        }
        if ((int16_t)rd16(m, a4 + 0x140u) < 0)          /* 0x04662A tst.w $140(a4) ; bpl.b $46636 */
            wr16(m, a4 + 0x140u, 1u);                   /* 0x046630 move.w #$1, $140(a4) */
    }

tail: /* 0x046636 */
    r->a[0] = 0x000C144Au;                              /* 0x046636 lea.l $c144a.l, a0 */
    W16(r->d[3], 0x002Au);                              /* 0x04663C moveq #$2a, d3 */
    if (rd32(m, a4 + 0x150u) != 0u)                     /* 0x04663E tst.l $150(a4) ; beq.b $46646 */
        W16(r->d[3], 0x0030u);                          /* 0x046644 moveq #$30, d3 */
    if ((int16_t)rd16(m, a4 + 0x140u) >= 0) {           /* 0x046646 tst.w $140(a4) ; bmi.b $46654 */
        w = (uint16_t)(rd16(m, a4 + 0x140u) - 1u);      /* 0x04664C subq.w #$1, $140(a4) */
        wr16(m, a4 + 0x140u, w);
        if ((w & 0x8000u) == 0u)                        /* 0x046650 bmi.b $46654 */
            W16(r->d[3], 0x0002u);                      /* 0x046652 moveq #$2, d3 */
    }
    r->d[5] = 0u;                                       /* 0x046654 moveq #$0, d5 */
    if (rd8(m, a4 + 0x142u) != 0u)                      /* 0x046656 tst.b $142(a4) ; beq.b $4665e */
        r->d[5] = 1u;                                   /* 0x04665C moveq #$1, d5 */
    r->d[2] = rd32(m, a4 + 0x150u);                     /* 0x04665E move.l $150(a4), d2 */
    if (r->d[2] == 0u) {                                /* 0x046662 bne.b $46672 */
        r->d[0] = rd32(m, a4 + 0x148u);                 /* 0x046664 movem.l $148(a4), d0-d1 */
        r->d[1] = rd32(m, a4 + 0x14Cu);
        push_long(m, r, 0x00046670u);                   /* 0x04666A jsr $2db44.l */
        if (Gl_02DB44(m, r) < 0) return -1;
    } else {
        r->d[0] = rd32(m, a4 + 0x148u);                 /* 0x046672..0x046678 */
        r->d[1] = rd32(m, a4 + 0x14Cu);
        push_long(m, r, 0x0004667Eu);                   /* 0x046678 jsr $29bd8.l */
        if (Gl_029BD8(m, r) < 0) return -1;
    }

    /* 0x04667E */
    wr16(m, a4 + 0x144u, (uint16_t)r->d[0]); wr16(m, a4 + 0x146u, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x143u, (uint8_t)r->d[4]);
    W16(r->d[2], rd16(m, a4 + 0x13Au));
    if ((int16_t)(uint16_t)r->d[2] < 0) { r->a[7] += 4u; return 0; }
    r->a[0] = a4 + 0x16Cu;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x144u);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x146u);
    r->d[2] = (((r->d[2] << 16) | (r->d[2] >> 16)) & 0xFFFF0000u) | 2u;
    W16(r->d[3], 6u);
    B8(r->d[4], rd8(m, a4 + 0x143u));
    return Gl_030446(m, r);

arm_break: /* 0x0466E6 */
    return -1;                                          /* 0x0466E6 arm-destroyed path (no capture reaches it yet, not counted) */
}

/* ROM 0x0466BE: arm-hit reaction: start the 0x2000-point burst, bump the hit
 * counter A5-0x4732 by 2, set the damaged flag A4+0x142 and draw table 0x44BC4
 * over the limb position pair at A4+0x148. */
static int sGl_0466BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];

    r->d[0] = 0x00002000u;                              /* 0x0466BE move.l #$2000, d0 */
    push_long(m, r, 0x000466CAu);                       /* 0x0466C4 jsr $1f24.l */
    if (Gl_001F24(m, r) < 0) return -1;
    wr16(m, a5 - 0x4732u, (uint16_t)(rd16(m, a5 - 0x4732u) + 2u)); /* 0x0466CA addq.w #$2 */
    wr8(m, a4 + 0x142u, 0xFFu);                         /* 0x0466CE st.b $142(a4) */
    W16(r->d[3], rd16(m, a5 - 0x7F0Au) & 1u);           /* 0x0466D2..0x0466D6 */
    r->a[0] = 0x00044BC4u;                              /* 0x0466DA lea.l $44bc4(pc), a0 */
    r->a[2] = a4 + 0x148u;                              /* 0x0466DE lea.l $148(a4), a2 */
    return Gl_044BAA(m, r);                             /* 0x0466E2 jmp $44baa(pc) */
}

static int sGl_0474E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;
    if (rd8(m, a4 + 0x20Eu) != 0u) return -1;
    r->d[0] = rd32(m, a4 + 0x08u) - 0x2800u; r->d[1] = rd32(m, a4 + 0x0Cu); r->d[2] = rd32(m, a4 + 0x10u) + 0x100u;
    wr32(m, a4 + 0x1F0u, r->d[0]); wr32(m, a4 + 0x1F4u, r->d[1]); wr32(m, a4 + 0x1F8u, r->d[2]);
    r->a[0] = a4 + 0x208u;
    push_long(m, r, 0x00047542u); if (Gl_0307F8(m, r) < 0) return -1;
    if ((uint16_t)r->d[1] != 0u) {
        if (rd8(m, a4 + 0x6Fu) == 0u) {
            W16(r->d[0], (uint16_t)r->d[1] & 0x3FFFu);
            w = (uint16_t)(rd16(m, a4 + 0x1E2u) - (uint16_t)r->d[0]);
            wr16(m, a4 + 0x1E2u, w);
            if ((int16_t)w < 0) return -1;
        }
        if ((int16_t)rd16(m, a4 + 0x1E8u) < 0) wr16(m, a4 + 0x1E8u, 1u);
    }
    r->d[3] = 0x002Au;
    if ((int16_t)rd16(m, a4 + 0x1E8u) >= 0 && boss_dec(m, a4 + 0x1E8u) >= 0) r->d[3] = 2u;
    r->a[0] = 0x000C1400u;
    r->d[0] = rd32(m, a4 + 0x1F0u) - 0x1600u; r->d[1] = rd32(m, a4 + 0x1F4u) + 0x600u; r->d[2] = rd32(m, a4 + 0x1F8u) - 0x1800u;
    push_long(m, r, 0x00047598u); if (Gl_029AB2(m, r) < 0) return -1;
    r->d[0] = rd32(m, a4 + 0x1F0u) - 0x1400u; r->d[1] = rd32(m, a4 + 0x1F4u) + 0x400u; r->d[2] = rd32(m, a4 + 0x1F8u) - 0x1000u;
    push_long(m, r, 0x000475B6u); if (Gl_029AB2(m, r) < 0) return -1;
    r->d[0] = rd32(m, a4 + 0x1F0u) - 0x1200u; r->d[1] = rd32(m, a4 + 0x1F4u) + 0x200u; r->d[2] = rd32(m, a4 + 0x1F8u) - 0x0800u;
    push_long(m, r, 0x000475D4u); if (Gl_029AB2(m, r) < 0) return -1;
    r->d[0] = rd32(m, a4 + 0x1F0u) + 0x2800u; r->d[1] = rd32(m, a4 + 0x1F4u); r->d[2] = rd32(m, a4 + 0x1F8u);
    r->a[0] = 0x000C13F2u;
    push_long(m, r, 0x000475ECu); if (Gl_029B14(m, r) < 0) return -1;
    wr8(m, a4 + 0x1EBu, (uint8_t)r->d[4]);
    W16(r->d[4], (uint16_t)(((uint16_t)r->d[4] & 0x00FFu) << 6));
    W16(r->d[0], (uint16_t)r->d[0] - rd16(m, 0x00035050u + 0x0Au + (uint32_t)(int16_t)(uint16_t)r->d[4]));
    wr16(m, a4 + 0x1ECu, (uint16_t)r->d[0]); wr16(m, a4 + 0x1EEu, (uint16_t)r->d[1]);
    W16(r->d[2], rd16(m, a4 + 0x1E2u));
    if ((int16_t)(uint16_t)r->d[2] < 0) { r->a[7] += 4u; return 0; }
    r->a[0] = a4 + 0x208u;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x1ECu);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x1EEu);
    r->d[2] = (((r->d[2] << 16) | (r->d[2] >> 16)) & 0xFFFF0000u) | 2u;
    W16(r->d[3], 4u);
    B8(r->d[4], rd8(m, a4 + 0x1EBu));
    r->d[5] = rd32(m, a4 + 0x1F0u); r->d[6] = rd32(m, a4 + 0x1F4u); r->d[7] = rd32(m, a4 + 0x1F8u);
    push_long(m, r, 0x00047630u); if (Gl_030446(m, r) < 0) return -1;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x047764: limb 0x210 tick (airborne path). */
static int sGl_047764(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;
    if (rd8(m, a4 + 0x23Eu) != 0u) return -1;
    r->d[0] = rd32(m, a4 + 0x08u) + 0x2800u; r->d[1] = rd32(m, a4 + 0x0Cu); r->d[2] = rd32(m, a4 + 0x10u) + 0x100u;
    wr32(m, a4 + 0x220u, r->d[0]); wr32(m, a4 + 0x224u, r->d[1]); wr32(m, a4 + 0x228u, r->d[2]);
    r->a[0] = a4 + 0x238u;
    push_long(m, r, 0x000477BEu); if (Gl_0307F8(m, r) < 0) return -1;
    if ((uint16_t)r->d[1] != 0u) {
        if (rd8(m, a4 + 0x6Fu) == 0u) {
            W16(r->d[0], (uint16_t)r->d[1] & 0x3FFFu);
            w = (uint16_t)(rd16(m, a4 + 0x212u) - (uint16_t)r->d[0]);
            wr16(m, a4 + 0x212u, w);
            if ((int16_t)w < 0) return -1;
        }
        if ((int16_t)rd16(m, a4 + 0x218u) < 0) wr16(m, a4 + 0x218u, 1u);
    }
    r->d[3] = 0x002Au;
    if ((int16_t)rd16(m, a4 + 0x218u) >= 0 && boss_dec(m, a4 + 0x218u) >= 0) r->d[3] = 2u;
    r->a[0] = 0x000C1414u;
    r->d[0] = rd32(m, a4 + 0x220u) + 0x1600u; r->d[1] = rd32(m, a4 + 0x224u) + 0x600u; r->d[2] = rd32(m, a4 + 0x228u) - 0x1800u;
    push_long(m, r, 0x00047814u); if (Gl_029AB2(m, r) < 0) return -1;
    r->d[0] = rd32(m, a4 + 0x220u) + 0x1400u; r->d[1] = rd32(m, a4 + 0x224u) + 0x400u; r->d[2] = rd32(m, a4 + 0x228u) - 0x1000u;
    push_long(m, r, 0x00047832u); if (Gl_029AB2(m, r) < 0) return -1;
    r->d[0] = rd32(m, a4 + 0x220u) + 0x1200u; r->d[1] = rd32(m, a4 + 0x224u) + 0x200u; r->d[2] = rd32(m, a4 + 0x228u) - 0x0800u;
    push_long(m, r, 0x00047850u); if (Gl_029AB2(m, r) < 0) return -1;
    r->d[0] = rd32(m, a4 + 0x220u) - 0x2800u; r->d[1] = rd32(m, a4 + 0x224u); r->d[2] = rd32(m, a4 + 0x228u);
    r->a[0] = 0x000C1406u;
    push_long(m, r, 0x00047868u); if (Gl_029B14(m, r) < 0) return -1;
    wr8(m, a4 + 0x21Bu, (uint8_t)r->d[4]);
    W16(r->d[4], (uint16_t)(((uint16_t)r->d[4] & 0x00FFu) << 6));
    W16(r->d[0], (uint16_t)r->d[0] + rd16(m, 0x00035050u + 0x0Au + (uint32_t)(int16_t)(uint16_t)r->d[4]));
    wr16(m, a4 + 0x21Cu, (uint16_t)r->d[0]); wr16(m, a4 + 0x21Eu, (uint16_t)r->d[1]);
    W16(r->d[2], rd16(m, a4 + 0x212u));
    if ((int16_t)(uint16_t)r->d[2] < 0) { r->a[7] += 4u; return 0; }
    r->a[0] = a4 + 0x238u;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x21Cu);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x21Eu);
    r->d[2] = (((r->d[2] << 16) | (r->d[2] >> 16)) & 0xFFFF0000u) | 2u;
    W16(r->d[3], 4u);
    B8(r->d[4], rd8(m, a4 + 0x21Bu));
    r->d[5] = rd32(m, a4 + 0x220u); r->d[6] = rd32(m, a4 + 0x224u); r->d[7] = rd32(m, a4 + 0x228u);
    push_long(m, r, 0x000478ACu); if (Gl_030446(m, r) < 0) return -1;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x047A70: claw 0x90 tick (airborne path). */
static int sGl_047A70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    r->d[0] = rd32(m, a4 + 0x08u) + rd32(m, a4 + 0xB4u);
    r->d[1] = rd32(m, a4 + 0x0Cu) + rd32(m, a4 + 0xB8u);
    r->d[2] = rd32(m, a4 + 0x10u) + rd32(m, a4 + 0xBCu);
    wr32(m, a4 + 0x9Cu, r->d[0]); wr32(m, a4 + 0xA0u, r->d[1]); wr32(m, a4 + 0xA4u, r->d[2]);
    if (rd32(m, a4 + 0xA4u) == 0u) return -1;
    r->d[3] = 0x0030u; r->a[0] = 0x000C13DAu; r->d[5] = 0u;
    if ((int16_t)rd16(m, a4 + 0x92u) >= 0) {
        if ((int16_t)rd16(m, a4 + 0x98u) >= 0 && boss_dec(m, a4 + 0x98u) >= 0) r->d[3] = 2u;
    } else {
        r->d[5] = 1u;
        if (rd16(m, a4 + 0x3Au) == 0u) r->d[3] = 2u;
    }
    r->d[0] = rd32(m, a4 + 0x9Cu) + 0x2000u; r->d[1] = rd32(m, a4 + 0xA0u); r->d[2] = rd32(m, a4 + 0xA4u);
    return Gl_029BD8(m, r);
}

/* ROM 0x047C96: claw 0xC0 tick (airborne path). */
static int sGl_047C96(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    r->d[0] = rd32(m, a4 + 0x08u) + rd32(m, a4 + 0xE4u);
    r->d[1] = rd32(m, a4 + 0x0Cu) + rd32(m, a4 + 0xE8u);
    r->d[2] = rd32(m, a4 + 0x10u) + rd32(m, a4 + 0xECu);
    wr32(m, a4 + 0xCCu, r->d[0]); wr32(m, a4 + 0xD0u, r->d[1]); wr32(m, a4 + 0xD4u, r->d[2]);
    if (rd32(m, a4 + 0xD4u) == 0u) return -1;
    r->d[3] = 0x0030u; r->a[0] = 0x000C13E6u; r->d[5] = 0u;
    if ((int16_t)rd16(m, a4 + 0xC2u) >= 0) {
        if ((int16_t)rd16(m, a4 + 0xC8u) >= 0 && boss_dec(m, a4 + 0xC8u) >= 0) r->d[3] = 2u;
    } else {
        r->d[5] = 1u;
        if (rd16(m, a4 + 0x3Au) == 0u) r->d[3] = 2u;
    }
    r->d[0] = rd32(m, a4 + 0xCCu) - 0x2000u; r->d[1] = rd32(m, a4 + 0xD0u); r->d[2] = rd32(m, a4 + 0xD4u);
    return Gl_029BD8(m, r);
}

/* ROM 0x045A16: shared body of the 0x0459EE shadow script: advance it and run 0x045CF8. */
static int sGl_045A16(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t timer = (uint16_t)(rd16(m, a4 + 0x128u) - 1u); /* 0x045A16 subq.w #1,$128(a4) */
    wr16(m, a4 + 0x128u, timer);

    if ((int16_t)timer < 0) {                           /* 0x045A1A bpl.b $45a64 */
        r->a[0] = rd32(m, a4 + 0x134u);                 /* 0x045A1C movea.l $134(a4),a0 */
        uint16_t cmd = rd16(m, r->a[0]);                /* 0x045A20 move.w (a0)+,d0 */
        r->a[0] += 2u;
        r->d[0] = set_word(r->d[0], cmd);
        if ((int16_t)cmd < 0) {                         /* 0x045A22 bpl.b $45a3a */
            /* 0x045A24/0x045AC6 (no capture reaches it yet, not counted). */
            return -1;
        }
        wr16(m, a4 + 0x128u, cmd);                      /* 0x045A3A move.w d0,$128(a4) */
        wr16(m, a4 + 0x130u, rd16(m, r->a[0]));         /* 0x045A3E move.w (a0)+,$130(a4) */
        r->a[0] += 2u;
        uint16_t angle = rd16(m, r->a[0]);              /* 0x045A42 move.w (a0)+,d0 */
        r->a[0] += 2u;
        uint16_t even_angle = angle & 0xFFFEu;          /* 0x045A44 bclr #$0,d0 */
        if ((angle & 1u) != 0u)                         /* 0x045A48 beq.b $45a4e */
            wr16(m, a4 + 0x12Eu, even_angle);           /* 0x045A4A move.w d0,$12e(a4) */
        wr8(m, a4 + 0x12Du, (uint8_t)(even_angle >> 8)); /* 0x045A4E lsr.w #8,d0 ; 0x045A50 move.b d0,$12d(a4) */
        wr16(m, a4 + 0x132u, rd16(m, r->a[0]));         /* 0x045A54 move.w (a0)+,$132(a4) */
        r->a[0] += 2u;
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[0]); /* 0x045A58 move.w (a0)+,d0 ; 0x045A5A ext.l d0 */
        r->a[0] += 2u;
        wr32(m, a4 + 0x114u, r->d[0]);                  /* 0x045A5C move.l d0,$114(a4) */
        wr32(m, a4 + 0x134u, r->a[0]);                  /* 0x045A60 move.l a0,$134(a4) */
    }

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x12Eu));  /* 0x045A64 move.w $12e(a4),d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x130u));  /* 0x045A68 move.w $130(a4),d1 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x12Du); /* 0x045A6C move.b $12d(a4),d2 */
    push_long(m, r, 0x045A76u);                         /* 0x045A70 jsr $3a982.l */
    if (Gl_03A982(m, r) < 0)
        return -1;
    wr16(m, a4 + 0x12Eu, (uint16_t)r->d[0]);            /* 0x045A76 move.w d0,$12e(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x12Eu); /* 0x045A7A move.b $12e(a4),d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x132u));  /* 0x045A7E move.w $132(a4),d1 */
    push_long(m, r, 0x045A88u);                         /* 0x045A82 jsr $4b638.l */
    if (Gl_04B638(m, r) < 0)
        return -1;

    r->d[0] -= rd32(m, a4 + 0x10Cu);                    /* 0x045A88 sub.l $10c(a4),d0 */
    r->d[1] -= rd32(m, a4 + 0x110u);                    /* 0x045A8C sub.l $110(a4),d1 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);        /* 0x045A90..045A92 asr.l #2,d0 ; asr.l #2,d0 */
    wr32(m, a4 + 0x10Cu, rd32(m, a4 + 0x10Cu) + r->d[0]); /* 0x045A94 add.l d0,$10c(a4) */
    wr32(m, a4 + 0x110u, rd32(m, a4 + 0x110u) + r->d[1]); /* 0x045A98 add.l d1,$110(a4) */
    r->d[0] = rd32(m, a4 + 0x10Cu);                     /* 0x045A9C movem.l $10c(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x110u);
    r->d[2] = rd32(m, a4 + 0x114u);
    wr32(m, a4 + 0x118u, rd32(m, a4 + 0x118u) + r->d[0]); /* 0x045AA2 add.l d0,$118(a4) */
    wr32(m, a4 + 0x11Cu, rd32(m, a4 + 0x11Cu) + r->d[1]); /* 0x045AA6 add.l d1,$11c(a4) */
    uint32_t z = rd32(m, a4 + 0x120u) + r->d[2];        /* 0x045AAA add.l d2,$120(a4) */
    wr32(m, a4 + 0x120u, z);
    if ((int32_t)z > (int32_t)0xFFFFEC00u)              /* 0x045AAE cmpi.l #$ffffec00,$120(a4) ; ble.w $45cf8 */
        wr32(m, a4 + 0x120u, 0xFFFFEC00u);              /* 0x045ABA move.l #$ffffec00,$120(a4) */
    return Gl_045CF8(m, r);                             /* 0x045AC2 bra.w $45cf8 */
}

/* ROM 0x046206: shared body of the 0x0461DE limb script: advance it and run 0x0464F4. */
static int sGl_046206(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t timer = (uint16_t)(rd16(m, a4 + 0x170u) - 1u); /* 0x046206 subq.w #1,$170(a4) */
    wr16(m, a4 + 0x170u, timer);

    if ((int16_t)timer < 0) {                           /* 0x04620A bpl.b $4625a */
        r->a[0] = rd32(m, a4 + 0x17Cu);                 /* 0x04620C movea.l $17c(a4),a0 */
        uint16_t cmd = rd16(m, r->a[0]);                /* 0x046210 move.w (a0)+,d0 */
        r->a[0] += 2u;
        r->d[0] = set_word(r->d[0], cmd);
        if ((int16_t)cmd < 0) {                         /* 0x046212 bpl.b $46230 */
            /* 0x046214/0x0462BC (no capture reaches it yet, not counted). */
            return -1;
        }
        wr16(m, a4 + 0x170u, cmd);                      /* 0x046230 move.w d0,$170(a4) */
        wr16(m, a4 + 0x178u, rd16(m, r->a[0]));         /* 0x046234 move.w (a0)+,$178(a4) */
        r->a[0] += 2u;
        uint16_t angle = rd16(m, r->a[0]);              /* 0x046238 move.w (a0)+,d0 */
        r->a[0] += 2u;
        uint16_t even_angle = angle & 0xFFFEu;          /* 0x04623A bclr #$0,d0 */
        if ((angle & 1u) != 0u)                         /* 0x04623E beq.b $46244 */
            wr16(m, a4 + 0x176u, even_angle);           /* 0x046240 move.w d0,$176(a4) */
        wr8(m, a4 + 0x175u, (uint8_t)(even_angle >> 8)); /* 0x046244 lsr.w #8,d0 ; 0x046246 move.b d0,$175(a4) */
        wr16(m, a4 + 0x17Au, rd16(m, r->a[0]));         /* 0x04624A move.w (a0)+,$17a(a4) */
        r->a[0] += 2u;
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[0]); /* 0x04624E move.w (a0)+,d0 ; 0x046250 ext.l d0 */
        r->a[0] += 2u;
        wr32(m, a4 + 0x15Cu, r->d[0]);                  /* 0x046252 move.l d0,$15c(a4) */
        wr32(m, a4 + 0x17Cu, r->a[0]);                  /* 0x046256 move.l a0,$17c(a4) */
    }

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x176u));  /* 0x04625A move.w $176(a4),d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x178u));  /* 0x04625E move.w $178(a4),d1 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x175u); /* 0x046262 move.b $175(a4),d2 */
    push_long(m, r, 0x04626Cu);                         /* 0x046266 jsr $3a982.l */
    if (Gl_03A982(m, r) < 0)
        return -1;
    wr16(m, a4 + 0x176u, (uint16_t)r->d[0]);            /* 0x04626C move.w d0,$176(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x176u); /* 0x046270 move.b $176(a4),d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x17Au));  /* 0x046274 move.w $17a(a4),d1 */
    push_long(m, r, 0x04627Eu);                         /* 0x046278 jsr $4b638.l */
    if (Gl_04B638(m, r) < 0)
        return -1;

    r->d[0] -= rd32(m, a4 + 0x154u);                    /* 0x04627E sub.l $154(a4),d0 */
    r->d[1] -= rd32(m, a4 + 0x158u);                    /* 0x046282 sub.l $158(a4),d1 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);        /* 0x046286..046288 asr.l #2,d0 ; asr.l #2,d0 */
    wr32(m, a4 + 0x154u, rd32(m, a4 + 0x154u) + r->d[0]); /* 0x04628A add.l d0,$154(a4) */
    wr32(m, a4 + 0x158u, rd32(m, a4 + 0x158u) + r->d[1]); /* 0x04628E add.l d1,$158(a4) */
    r->d[0] = rd32(m, a4 + 0x154u);                     /* 0x046292 movem.l $154(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x158u);
    r->d[2] = rd32(m, a4 + 0x15Cu);
    wr32(m, a4 + 0x160u, rd32(m, a4 + 0x160u) + r->d[0]); /* 0x046298 add.l d0,$160(a4) */
    wr32(m, a4 + 0x164u, rd32(m, a4 + 0x164u) + r->d[1]); /* 0x04629C add.l d1,$164(a4) */
    uint32_t z = rd32(m, a4 + 0x168u) + r->d[2];        /* 0x0462A0 add.l d2,$168(a4) */
    wr32(m, a4 + 0x168u, z);
    if ((int32_t)z > (int32_t)0xFFFFEC00u)              /* 0x0462A4 cmpi.l #$ffffec00,$168(a4) ; ble.w $464f4 */
        wr32(m, a4 + 0x168u, 0xFFFFEC00u);              /* 0x0462B0 move.l #$ffffec00,$168(a4) */
    return sGl_0464F4(m, r);                            /* 0x0462B8 bra.w $464f4 */
}

static int boss_finish_436(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t height;
    uint32_t fn7c = rd32(m, a4 + 0x7Cu);

    push_long(m, r, 0x000444DAu);
    if (fn7c == 0x00044580u) {
        if (Gl_044580(m, r) < 0) return -1;
    } else if (fn7c == 0x00044560u) {
        if (Gl_044560(m, r) < 0) return -1;
    } else if (fn7c == 0x000445BCu) {
        if (Gl_0445BC(m, r) < 0) return -1;
    } else if (fn7c == 0x0004454Cu) {
        r->d[0] = rd32(m, a4 + 0x18u); r->d[1] = rd32(m, a4 + 0x1Cu);
        r->d[0] -= (uint32_t)((int32_t)r->d[0] >> 4);
        r->d[1] -= (uint32_t)((int32_t)r->d[1] >> 4);
        wr32(m, a4 + 0x18u, r->d[0]); wr32(m, a4 + 0x1Cu, r->d[1]);
        wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]);
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[1]);
        r->a[7] += 4u;
    } else {
        return -1;
    }
    if (rd32(m, a4 + 0x10u) == 0u) return -1;

    r->a[0] = a4 + 0x3Cu;
    push_long(m, r, 0x000446AEu);
    if (Gl_0307F8(m, r) < 0) return -1;
    if (rd8(m, a4 + 0x3Eu) != 0u) r->a[1] = r->a[5] + 0x6248u;
    else if (rd8(m, a4 + 0x3Cu) != 0u) r->a[1] = r->a[5] + 0x5448u;
    if ((uint16_t)r->d[1] != 0u && rd8(m, a4 + 0x6Fu) == 0u) {
        uint16_t damage = (uint16_t)r->d[1] & 0x3FFFu;
        W16(r->d[0], damage);
        int16_t hp = (int16_t)(rd16(m, a4 + 0x36u) - damage);
        wr16(m, a4 + 0x36u, hp < 0x7BB ? 0x7BBu : (uint16_t)hp);
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0) wr16(m, a4 + 0x3Au, 1u);
    }

    push_long(m, r, 0x000446EAu);
    if (sGl_03A8EA(m, r) < 0) return -1;
    wr32(m, a4 + 0x74u, r->a[1]);
    wr16(m, a4 + 0x60u, (uint16_t)(rd16(m, a4 + 0x60u) + 1u));
    height = rd32(m, a4 + 0x10u);
    r->d[3] = 0x30u;
    if ((int16_t)rd16(m, a4 + 0x3Au) >= 0 && boss_dec(m, a4 + 0x3Au) >= 0) r->d[3] = 2u;

    for (unsigned side = 0; side < 2u; ++side) {
        W16(r->d[5], (int16_t)rd16(m, a4 + 0x36u) < 0 ? 1u : 0u);
        r->d[0] = rd32(m, a4 + 8u); r->d[1] = rd32(m, a4 + 12u);
        r->a[0] = side == 0u ? 0x0C13B6u : 0x0C13C2u;
        r->d[2] = height;
        push_long(m, r, side == 0u ? 0x04472Cu : 0x044748u);
        if (Gl_029BD8(m, r) < 0) return -1;
    }
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]); wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    wr16(m, a4 + 0x44u, (uint16_t)r->d[4]);
    if ((int16_t)rd16(m, a4 + 0x36u) >= 0) {
        B8(r->d[4], rd8(m, a4 + 0x44u)); W16(r->d[2], 6u);
        push_long(m, r, 0x000447E2u); if (Gl_03058A(m, r) < 0) return -1;
    }

    if (rd16(m, a4 + 0x0F0u) != 0u) {                   /* 0x0447E2 tst.w $f0(a4) ; 0x0447E8 jsr ([$f4,a4]) */
        uint32_t f = rd32(m, a4 + 0x0F4u);
        push_long(m, r, 0x000447EEu);
        if (f == 0x000459EEu) { if (Gl_0459EE(m, r) < 0) return -1; }
        else if (f == 0x00045A16u) { if (sGl_045A16(m, r) < 0) return -1; }
        else if (f == 0x00045CF8u) { if (Gl_045CF8(m, r) < 0) return -1; }
        else return -1;
    }
    if (rd16(m, a4 + 0x138u) != 0u) {                   /* 0x0447EE ; 0x0447F4 jsr ([$13c,a4]) */
        uint32_t f = rd32(m, a4 + 0x13Cu);
        push_long(m, r, 0x000447FAu);
        if (f == 0x000461DEu) { if (Gl_0461DE(m, r) < 0) return -1; }
        else if (f == 0x00046206u) { if (sGl_046206(m, r) < 0) return -1; }
        else if (f == 0x000464F4u) { if (sGl_0464F4(m, r) < 0) return -1; }
        else return -1;
    }
    if (rd16(m, a4 + 0x180u) != 0u) { push_long(m, r, 0x00044806u); if (Gl_046AE4(m, r) < 0) return -1; }
    if (rd16(m, a4 + 0x1B0u) != 0u) { push_long(m, r, 0x00044812u); if (Gl_0470CE(m, r) < 0) return -1; }
    if (rd16(m, a4 + 0x1E0u) != 0u) { push_long(m, r, 0x0004481Eu); if (sGl_0474E8(m, r) < 0) return -1; }
    if (rd16(m, a4 + 0x210u) != 0u) { push_long(m, r, 0x0004482Au); if (sGl_047764(m, r) < 0) return -1; }
    push_long(m, r, 0x00044830u); if (sGl_047A70(m, r) < 0) return -1;
    push_long(m, r, 0x00044836u); if (sGl_047C96(m, r) < 0) return -1;

    if (rd16(m, a4 + 0x2C0u) | rd16(m, a4 + 0x240u) | rd16(m, a4 + 0x260u) | rd16(m, a4 + 0x280u) | rd16(m, a4 + 0x2A0u))
        return -1;
    r->a[7] += 4u;
    return 0;
}


/* ROM 0x043976: shared monitor tail of every stage-3 boss phase tick: sample
 * 0x0444DE and, when it reports nothing, advance the phase clock A4+0x68 and
 * switch to 0x043B5C after 0x780 frames or below 0x86F hit points; then run
 * the boss tick. */
static int sub_043976(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    /* 0x043976 monitor */
    push_long(m, r, 0x0004397Au);
    if (Gl_0444DE(m, r) < 0) return -1;
    if ((uint8_t)r->d[0] != 0u) {
        r->a[0] = 0x0439C0u;
        uint16_t mask = (uint16_t)r->d[0] >> 2;
        W16(r->d[2], mask >> 2);
        W16(r->d[1], (mask | (mask >> 2)) & 3u);
        if ((uint16_t)r->d[1] != 0u) {
            W16(r->d[1], r->d[1] - 1u);
            wr32(m, a4 + 4u, rd32(m, r->a[0] + 4u * (uint16_t)r->d[1]));
        } else {
            r->a[0] = 0x0439B4u;
            W16(r->d[0], r->d[0] & 3u);
            if ((uint16_t)r->d[0] != 0u) {
                W16(r->d[0], r->d[0] - 1u);
                wr32(m, a4 + 4u, rd32(m, r->a[0] + 4u * (uint16_t)r->d[0]));
            }
        }
    } else if ((int16_t)rd16(m, a4 + 0x68u) >= 0) {
        w = (uint16_t)(rd16(m, a4 + 0x68u) + 1u);
        wr16(m, a4 + 0x68u, w);
        if (w >= 0x780u) {
            if ((int16_t)rd16(m, a4 + 0x36u) > 0x923)
                wr16(m, a4 + 0x36u, 0x923u);
            wr32(m, a4 + 4u, 0x043B5Cu);
        } else if ((int16_t)rd16(m, a4 + 0x36u) <= 0x86F) {
            wr32(m, a4 + 4u, 0x043B5Cu);
        }
    }
    return boss_finish_436(m, r);
}

static int sub_0436A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t difficulty = rd16(m, a5 - 0x5CF0u);
    uint32_t dist;

    if (boss_dec(m, a4 + 0x62u) < 0) {                                  /* 0x0436A4 subq.w #$1, $62(a4) ; 0x0436A8 bpl.w $4387a */
        wr32(m, a4 + 0x04u, 0x000436BEu);                               /* 0x0436AC move.l #$436be, $4(a4) */
        wr8(m, a4 + 0x6Cu, 0x03u);                                      /* 0x0436B4 move.b #$3, $6c(a4) */
    }

    /* 0x04387A aim */
    dist = rd32(m, a4 + 0x80u) + rd32(m, a5 - 0x2968u) - rd32(m, a4 + 8u);
    if ((int32_t)dist < 0) dist = 0u - dist;
    if (dist <= 0x800u) {
        uint32_t target = rd32(m, a4 + 0x74u);
        uint32_t dy = (uint32_t)((int32_t)(int16_t)rd16(m, a5 - 0x7F0Au) >> 6);
        uint8_t side = (uint8_t)(rd8(m, a4 + 0x78u) + 1u);
        dy -= (uint16_t)(difficulty << 8);
        dy += (uint32_t)((int32_t)rd32(m, target + 12u) >> 2) + 0x6000u;
        wr32(m, a4 + 0x84u, dy);
        wr8(m, a4 + 0x78u, side);
        wr32(m, a4 + 0x80u, side & 1u ? 0xFFFFE200u : 0x1E00u);
    }
    r->d[0] = rd32(m, a4 + 8u);
    r->d[1] = rd32(m, a4 + 12u);
    r->d[2] = rd32(m, a4 + 0x80u) + rd32(m, a5 - 0x2968u);
    r->d[3] = rd32(m, a4 + 0x84u);
    push_long(m, r, 0x000438EEu);
    if (Gl_00AFA4(m, r) < 0) return -1;
    W16(r->d[1], 0x100u);
    push_long(m, r, 0x000438F8u);
    if (Gl_04B638(m, r) < 0) return -1;
    wr32(m, a4 + 0x88u, r->d[0]);
    wr32(m, a4 + 0x8Cu, r->d[1]);

    return sub_043976(m, r);

}

int Gl_043604(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0;

    if ((int16_t)rd16(m, a4 + 0xF2u) >= 0) {             /* 0x043604 tst.w $f2(a4) ; bmi.b $43610 */
        d0 = rd16(m, a4 + 0xF0u);                        /* 0x04360A move.w $f0(a4), d0 */
    } else {
        if ((int16_t)rd16(m, a4 + 0x13Au) < 0)           /* 0x043610 tst.w $13a(a4) ; bmi.b $43658 */
            goto arm;
        d0 = rd16(m, a4 + 0x138u);                       /* 0x043616 move.w $138(a4), d0 */
    }
    /* 0x04361A */
    if (d0 == 1u) {                                      /* 0x04361A cmpi.w #$1, d0 ; bne.b $43646 */
        wr32(m, a4 + 0x04u, 0x00043604u);                /* 0x043620 move.l #$43604, $4(a4) */
        r->a[0] = 0x000459EEu;                           /* 0x043628 lea.l $459ee(pc), a0 */
        push_long(m, r, 0x00043630u);                    /* 0x04362C jsr $45938(pc) */
        /* 0x045938: if limb A4+0xF2 is inactive, arm it with A0 */
        if ((int16_t)rd16(m, a4 + 0xF2u) >= 0)
            wr32(m, a4 + 0xF4u, r->a[0]);
        r->a[7] += 4u;
        r->a[0] = 0x000461DEu;                           /* 0x043630 lea.l $461de(pc), a0 */
        push_long(m, r, 0x00043638u);                    /* 0x043634 jsr $46128(pc) */
        /* 0x046128: if limb A4+0x13A is inactive, arm it with A0 */
        if ((int16_t)rd16(m, a4 + 0x13Au) >= 0)
            wr32(m, a4 + 0x13Cu, r->a[0]);
        r->a[7] += 4u;
        r->d[0] = 0u;                                    /* 0x043638 moveq #$0, d0 */
        wr32(m, a4 + 0x18u, 0u);                         /* 0x04363A move.l d0, $18(a4) */
        wr32(m, a4 + 0x1Cu, 0u);                         /* 0x04363E move.l d0, $1c(a4) */
        return sub_043976(m, r);                         /* 0x043642 bra.w $43976 */
    }
    /* 0x043646 */
    if (rd16(m, a4 + 0xF0u) == 3u)                       /* 0x043646 cmpi.w #$3, $f0(a4) ; beq.b $43658 */
        goto arm;
    if (rd16(m, a4 + 0x138u) != 3u)                      /* 0x04364E cmpi.w #$3, $138(a4) ; bne.w $43976 */
        return sub_043976(m, r);

arm: /* 0x043658 */
    wr16(m, a4 + 0x66u, 0u);                             /* 0x043658 clr.w $66(a4) */
    wr8(m, a4 + 0x78u, rd8(m, r->a[5] - 0x7F0Au));       /* 0x04365C move.b -$7f0a(a5), $78(a4) */
    wr32(m, a4 + 0x80u, 0u);                             /* 0x043662 clr.l $80(a4) */
    if (rd8(m, a4 + 0x18Au) != 0u) {                     /* 0x043666 tst.b $18a(a4) ; beq.b $43674 */
        if (rd8(m, a4 + 0x1BAu) != 0u)                   /* 0x04366C tst.b $1ba(a4) ; bne.w $43808 */
            return -1;                                   /* 0x043808 (no capture reaches it yet, not counted) */
    }
    /* 0x043674 */
    wr32(m, a4 + 0x04u, 0x000436A4u);                    /* 0x043674 move.l #$436a4, $4(a4) */
    wr32(m, a4 + 0x7Cu, 0x000445BCu);                    /* 0x04367C move.l #$445bc, $7c(a4) */
    r->a[0] = 0x00046920u;                               /* 0x043684 lea.l $46920(pc), a0 */
    push_long(m, r, 0x0004368Cu);                        /* 0x043688 jsr $46914(pc) */
    if ((int16_t)rd16(m, a4 + 0x182u) >= 0)
        wr32(m, a4 + 0x184u, r->a[0]);
    r->a[7] += 4u;
    r->a[0] = 0x00046F06u;                               /* 0x04368C lea.l $46f06(pc), a0 */
    push_long(m, r, 0x00043694u);                        /* 0x043690 jsr $46efa(pc) */
    if ((int16_t)rd16(m, a4 + 0x1B2u) >= 0)
        wr32(m, a4 + 0x1B4u, r->a[0]);
    r->a[7] += 4u;
    d0 = (uint16_t)(rd16(m, r->a[5] - 0x5CF0u));         /* 0x043694 move.w -$5cf0(a5), d0 */
    d0 = (uint16_t)(d0 >> 1);                            /* 0x043698 lsr.w #$1, d0 */
    d0 = (uint16_t)(0u - d0);                            /* 0x04369A neg.w d0 */
    d0 = (uint16_t)(d0 + 0x20u);                         /* 0x04369C addi.w #$20, d0 */
    wr16(m, a4 + 0x62u, d0);                             /* 0x0436A0 move.w d0, $62(a4) */
    return sub_0436A4(m, r);                             /* 0x0436A4 (fall-through into 0x0436A4) */
}
