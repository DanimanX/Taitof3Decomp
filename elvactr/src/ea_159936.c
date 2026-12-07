/* ROM 0x159936: claim one of the three 0x5B2-byte "special" slots at
 * A5+0x37B4 (same scheme as 0x159164), seed it with 0x159984 -- which also
 * drops two floor props through 0x159E44 -- and arm A4+0x4E = 3. With all
 * three slots taken it falls back to the plain script 0x15988E.
 *
 * The props are spawned through 0x00393C, whose two initialisers here
 * (0x15F76C for id 0x164, 0x15F808 for id 0x17F) are not in the shared
 * translation of that routine, so this file carries its own register-faithful
 * copy of 0x00393C and of the map helpers it needs. */
#include "ea_auto.h"

/* bftst (a0){d0:1} at 0x0BD538: the bit offset is the column in D0 (dynamic), counted from the MSB of (a0). */
#define EA_MAP_BIT(m, a0, col) (rd8((m), (a0) + ((uint32_t)(uint16_t)(col) >> 3)) & (0x80u >> ((uint16_t)(col) & 7u)))

/* asr.w #n on a 16-bit operand: arithmetic, rounds towards -inf. */
static uint16_t asr16(uint16_t v, unsigned n)
{
    int16_t s = (int16_t)v;

    return s >= 0 ? (uint16_t)(s >> n) : (uint16_t)~((uint16_t)(~s) >> n);
}

/* Word operand sign-extended to a 32-bit address delta. */
static int32_t sx16(uint16_t v)
{
    return (int32_t)(int16_t)v;
}

/* cmp2.w (ea),Dn: true when v lies outside the signed bounds {lo,hi} at ea. */
static int outside(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea), hi = (int16_t)rd16(m, ea + 2u);

    return (int16_t)v < lo || (int16_t)v > hi;
}

/* 0x0039C0: pop an object block off the A5-0x60EE pool and clear it with
 * 0x0039E0. D0 = the block (A4 points at it), 0 when the pool is exhausted. */
static void s_39c0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[0] = rd32(m, a5 - 0x60EEu);               /* 0x0039C0 */
    if (r->a[0] < 0x00403090u) {                   /* 0x0039C4 cmpa.l #$403090,a0 */
        r->a[4] = rd32(m, r->a[0]);                /* 0x0039CC movea.l (a0),a4 */
        r->d[0] = r->a[4];                         /* 0x0039CE move.l a4,d0 */
        wr32(m, r->a[0], 0u);                      /* 0x0039D0 clr.l (a0)+ */
        r->a[0] += 4u;
        wr32(m, a5 - 0x60EEu, r->a[0]);            /* 0x0039D2 */
        push_long(m, r, 0x0039DAu);                /* 0x0039D6 bsr.w $39e0 */
        (void)Ea_0039E0(m, r);
    } else {
        r->d[0] = 0u;                              /* 0x0039DC moveq #$0,d0 */
    }
    r->a[7] += 4u;                                 /* 0x0039DE rts */
}

/* 0x0A68FE: pop an anim block off the A5-0xAE8 free list, hang it on A4+4 and
 * clear it. D0 = the block, 0 when the list is exhausted. */
static void s_a68fe(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4];

    r->a[0] = rd32(m, a5 - 0x0AE8u);               /* 0x0A68FE */
    if (r->a[0] < 0x00407518u) {                   /* 0x0A6902 cmpa.l #$407518,a0 */
        r->a[1] = rd32(m, r->a[0]);                /* 0x0A690A movea.l (a0),a1 */
        r->d[0] = r->a[1];                         /* 0x0A690C move.l a1,d0 */
        wr32(m, r->a[0], 0u);                      /* 0x0A690E clr.l (a0)+ */
        r->a[0] += 4u;
        wr32(m, a5 - 0x0AE8u, r->a[0]);            /* 0x0A6910 */
        wr32(m, a4 + 0x0004u, r->a[1]);            /* 0x0A6914 */
        wr16(m, r->a[1] + 0x0000u, 0u);            /* 0x0A6918 clr.w (a1) */
        wr16(m, r->a[1] + 0x0008u, 0u);            /* 0x0A691A */
        wr16(m, r->a[1] + 0x0004u, 0u);            /* 0x0A691E */
        wr16(m, r->a[1] + 0x000Cu, 0u);            /* 0x0A6922 */
        wr16(m, r->a[1] + 0x0010u, 0u);            /* 0x0A6926 */
        wr8(m, r->a[1] + 0x0012u, 0xFFu);          /* 0x0A692A move.b #$ff,$12(a1) */
        wr8(m, r->a[1] + 0x0013u, 0x00u);          /* 0x0A6930 clr.b $13(a1) */
    } else {
        r->d[0] = 0u;                              /* 0x0A6936 moveq #$0,d0 */
    }
    r->a[7] += 4u;                                 /* 0x0A6938 rts */
}

/* 0x0A6954: release the anim block at A4+4 back onto the A5-0xAE8 free list. */
static void s_a6954(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0 = rd32(m, a4 + 0x04u);

    r->d[0] = d0;                                  /* 0x0A6954 move.l $4(a4),d0 */
    if (d0 != 0u) {
        r->a[1] = d0;                              /* 0x0A695A movea.l d0,a1 */
        r->a[0] = rd32(m, a5 - 0x0AE8u);           /* 0x0A695C */
        r->a[0] -= 4u;                             /* 0x0A6960 move.l a1,-(a0) */
        wr32(m, r->a[0], r->a[1]);
        wr32(m, a5 - 0x0AE8u, r->a[0]);            /* 0x0A6962 */
        wr8(m, r->a[1] + 0x0013u, 0x00u);          /* 0x0A6966 */
        wr32(m, a4 + 0x0004u, 0u);                 /* 0x0A696C */
    }
    r->a[7] += 4u;                                 /* 0x0A6974 rts */
}

/* 0x003A4A: the shared object epilogue -- installs the four handler slots,
 * arms +0x20 at +0x34 and the 0x3A7A script loop. */
static void s_3a4a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x000Cu, 0x00003A9Au);            /* 0x003A4A */
    wr32(m, a4 + 0x0010u, 0x00003AA0u);            /* 0x003A52 */
    wr32(m, a4 + 0x0014u, 0x00003AA6u);            /* 0x003A5A */
    wr32(m, a4 + 0x0018u, 0x00003AACu);            /* 0x003A62 */
    r->a[0] = a4 + 0x0034u;                        /* 0x003A6A lea.l $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);                /* 0x003A6E */
    r->a[6] = 0x00003A7Au;                         /* 0x003A72 lea.l $3a7a(pc),a6 */
    wr32(m, a4 + 0x0000u, r->a[6]);                /* 0x003A76 move.l a6,(a4) */
    r->a[7] += 4u;                                 /* 0x003A78 rts */
}

/* 0x0BD516: gate for 0x0BD546. True when (D0.w,D1.w) is on the map cell whose
 * bit 0 of the byte addressed through A5+0x994 is set. */
static int s_bd516(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0, d1, a0;
    int bit;

    d0 = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x0998u))); /* 0x0BD516 */
    d0 = set_word(d0, asr16((uint16_t)d0, 2u));          /* 0x0BD51A */
    if ((uint16_t)d0 >= rd16(m, a5 + 0x099Cu)) {         /* 0x0BD51C bcc */
        r->d[0] = set_word(r->d[0], 0u);                 /* 0x0BD542 */
        return 0;
    }
    d1 = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x099Au))); /* 0x0BD522 */
    d1 = set_word(d1, asr16((uint16_t)d1, 1u));          /* 0x0BD526 */
    if ((uint16_t)d1 >= rd16(m, a5 + 0x099Eu)) {         /* 0x0BD528 bcc */
        r->d[0] = set_word(r->d[0], 0u);                 /* 0x0BD542 */
        return 0;
    }
    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;       /* 0x0BD52E ext.l d0 */
    a0 = rd32(m, a5 + 0x0994u);                          /* 0x0BD530 */
    a0 += (uint32_t)sx16(rd16(m, a0 + sx16((uint16_t)d1) * 2)); /* 0x0BD534 adda.w */
    bit = (EA_MAP_BIT(m, a0, d0)) != 0u;                 /* 0x0BD538 bftst (a0){d0:1} */
    r->d[0] = set_word(r->d[0], bit ? 0xFFFFu : 0x0000u); /* 0x0BD53C sne + ext.w */
    r->d[1] = d1;
    r->a[0] = a0;
    return bit;
}

/* 0x0BD546: 0/1/2 probe of the object list at 0x41B81C -- 1 when the probe
 * lies in the record's +0x34/+0x3C box, 2 in its +0x24/+0x2C box, 0 when the
 * scan runs out. A0 ends at the record that matched (or the last one read).
 * Returns the D0 verdict; the ROM's caller branches on the *flags* this leaves
 * (0x14F584 ble: only the two moveq hit paths set N=0,Z=0). */
static int s_bd546(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t d2, a1, a0;

    if (s_bd516(m, r) != 0) {                       /* 0x0BD54A bsr + 0x0BD550 bne */
        r->d[0] = d0;                              /* movem.w (a7)+,d0-d1 */
        r->d[1] = d1;
        r->a[7] += 4u;                             /* 0x0BD59C rts */
        return 0;                                  /* 0x0BD53E ext.w left N=1 */
    }
    r->d[0] = d0;
    r->d[1] = d1;
    if ((int16_t)rd16(m, 0x0041B818u) < 0) {       /* 0x0BD552 tst.w / bmi */
        r->d[0] = 0u;                              /* 0x0BD59A moveq #$0,d0 */
        r->a[7] += 4u;
        return 0;
    }

    d2 = set_word(r->d[2], rd16(m, 0x0041B818u));  /* 0x0BD55E */
    a1 = 0x0041B81Cu;                              /* 0x0BD564 */
    for (;;) {
        a0 = rd32(m, a1);                          /* 0x0BD56A movea.l (a1)+,a0 */
        a1 += 4u;
        if (!outside(m, a0 + 0x0034u, (uint16_t)d0)) {         /* 0x0BD56C bcs */
            if (!outside(m, a0 + 0x003Cu, (uint16_t)d1)) {     /* 0x0BD574 bcc */
                r->d[0] = 1u;                      /* 0x0BD5A2 moveq #$1,d0 */
                r->a[0] = a0;
                r->a[7] += 4u;                     /* 0x0BD5A4 rts */
                return 1;                          /* N=0,Z=0 -> the caller stores A0 */
            }
        }
        if (rd32(m, a0 + 0x0024u) != 0u &&                     /* 0x0BD57C tst.l */
            !outside(m, a0 + 0x0024u, (uint16_t)d0) &&         /* 0x0BD582 bcs */
            !outside(m, a0 + 0x002Cu, (uint16_t)d1)) {         /* 0x0BD58A bcc */
            r->d[0] = 2u;                          /* 0x0BD59E moveq #$2,d0 */
            r->a[0] = a0;
            r->a[7] += 4u;                         /* 0x0BD5A4 rts */
            return 2;                              /* N=0,Z=0 -> the caller stores A0 */
        }
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 - 1u));      /* 0x0BD592 dbra */
        if ((uint16_t)d2 == 0xFFFFu)
            break;
    }
    r->d[0] = 0u;                                  /* 0x0BD59A moveq #$0,d0 */
    r->a[0] = a0;
    r->a[7] += 4u;                                 /* 0x0BD59C rts */
    return 0;
}

/* 0x0BD5B6: walk the strip row list at A5+0x98C for the row containing
 * (D0.w, D1.w) and return its floor key in D0.w with A0 = the row record;
 * off the map D0.w = 0x8000 and A0 = 0x0BD5AE. */
static void s_bd5b6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t d2, a0;

    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x099Au))); /* 0x0BD5B8 */
    d0 = set_word(d0, asr16((uint16_t)d0, 1u));                          /* 0x0BD5BC */
    if ((uint16_t)d0 >= rd16(m, a5 + 0x099Eu)) {                         /* 0x0BD5BE bcc */
        r->d[0] = set_word(r->d[0], 0x8000u);                            /* 0x0BD612 */
        r->a[0] = 0x000BD5AEu;                                           /* 0x0BD616 */
        r->a[7] += 4u;
        return;
    }
    d2 = set_word(r->d[2], (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x0998u))); /* 0x0BD5C4 */
    d2 = set_word(d2, asr16((uint16_t)d2, 2u));                          /* 0x0BD5CA */
    if ((uint16_t)d2 >= rd16(m, a5 + 0x099Cu)) {                         /* 0x0BD5CC bcc */
        r->d[0] = set_word(r->d[0], 0x8000u);                            /* 0x0BD612 */
        r->a[0] = 0x000BD5AEu;                                           /* 0x0BD616 */
        r->a[7] += 4u;
        return;
    }

    a0 = rd32(m, a5 + 0x098Cu);                                          /* 0x0BD5D2 */
    d0 = set_word(d0, rd16(m, a0 + sx16((uint16_t)d0) * 2));             /* 0x0BD5F8 */
    d0 = set_word(d0, (uint16_t)(0u - (uint16_t)d0));                    /* 0x0BD5FC neg.w */
    a0 += (uint32_t)sx16(rd16(m, a0 + sx16((uint16_t)d0) * 2 - 2));      /* 0x0BD5FE adda.w */
    a0 += 4u;                                                            /* 0x0BD604 */
    while ((int16_t)(uint16_t)d1 < (int16_t)rd16(m, a0))                 /* 0x0BD606 blt */
        a0 += 4u;
    d0 = set_word(d0, rd16(m, a0));                                      /* 0x0BD60A (a0)+ */
    a0 += 2u;
    a0 += (uint32_t)sx16(rd16(m, a0));                                   /* 0x0BD60C adda.w (a0) */

    r->d[0] = d0;
    r->a[0] = a0;
    r->a[7] += 4u;                                                       /* 0x0BD610 rts */
}

/* 0x0BD620: same walk as 0x0BD5B6 over the row list at A5+0x990, looping
 * while D1.w is above the row key; off the map D0.w = 0x7FFF. */
static void s_bd620(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t d2, a0;

    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x099Au))); /* 0x0BD622 */
    d0 = set_word(d0, asr16((uint16_t)d0, 1u));                          /* 0x0BD626 */
    if ((uint16_t)d0 >= rd16(m, a5 + 0x099Eu)) {                         /* 0x0BD628 bcc */
        r->d[0] = set_word(r->d[0], 0x7FFFu);                            /* 0x0BD67C */
        r->a[0] = 0x000BD5AEu;                                           /* 0x0BD680 */
        r->a[7] += 4u;
        return;
    }
    d2 = set_word(r->d[2], (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x0998u))); /* 0x0BD62E */
    d2 = set_word(d2, asr16((uint16_t)d2, 2u));                          /* 0x0BD634 */
    if ((uint16_t)d2 >= rd16(m, a5 + 0x099Cu)) {                         /* 0x0BD636 bcc */
        r->d[0] = set_word(r->d[0], 0x7FFFu);                            /* 0x0BD67C */
        r->a[0] = 0x000BD5AEu;                                           /* 0x0BD680 */
        r->a[7] += 4u;
        return;
    }

    a0 = rd32(m, a5 + 0x0990u);                                          /* 0x0BD63C */
    d0 = set_word(d0, rd16(m, a0 + sx16((uint16_t)d0) * 2));             /* 0x0BD662 */
    d0 = set_word(d0, (uint16_t)(0u - (uint16_t)d0));                    /* 0x0BD666 neg.w */
    a0 += (uint32_t)sx16(rd16(m, a0 + sx16((uint16_t)d0) * 2 - 2));      /* 0x0BD668 adda.w */
    a0 += 4u;                                                            /* 0x0BD66E */
    while ((int16_t)(uint16_t)d1 > (int16_t)rd16(m, a0))                 /* 0x0BD670 bgt */
        a0 += 4u;
    d0 = set_word(d0, rd16(m, a0));                                      /* 0x0BD674 (a0)+ */
    a0 += 2u;
    a0 += (uint32_t)sx16(rd16(m, a0));                                   /* 0x0BD676 adda.w (a0) */

    r->d[0] = d0;
    r->a[0] = a0;
    r->a[7] += 4u;                                                       /* 0x0BD67A rts */
}

/* 0x14F550: record the floor cell under the object at A4+0x46/0x4A into
 * A4+0xBC..0xC4 and store the covering prop record in A4+0xC6 (0 when none).
 * The two pushed words are never read; the caller drops them. */
static void s_14f550(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1, a0;
    int hit;

    d0 = set_word(r->d[0], rd16(m, a4 + 0x0046u));  /* 0x14F554 */
    d1 = set_word(r->d[1], rd16(m, a4 + 0x004Au));  /* 0x14F550 */
    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x14F55Eu);                     /* 0x14F558 jsr $bd9f2.l */
    (void)Ea_0BD9F2(m, r);

    d0 = r->d[0];
    a0 = r->a[0];
    wr16(m, a4 + 0x00BCu, (uint16_t)d0);            /* 0x14F55E */
    wr16(m, a4 + 0x00BEu, rd16(m, a0 + 0x0000u));   /* 0x14F562 */
    wr16(m, a4 + 0x00C0u, rd16(m, a0 + 0x0002u));   /* 0x14F566 */
    wr16(m, a4 + 0x00C2u, rd16(m, a0 + 0x0004u));   /* 0x14F56C */
    wr16(m, a4 + 0x00C4u, rd16(m, a0 + 0x0006u));   /* 0x14F572 */

    d1 = set_word(r->d[1], (uint16_t)d0);           /* 0x14F578 move.w d0,d1 */
    d0 = set_word(r->d[0], rd16(m, a4 + 0x0046u));  /* 0x14F57A */
    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x14F584u);                     /* 0x14F57E jsr $bd546.l */
    hit = s_bd546(m, r);
    if (hit != 0)                                   /* 0x14F584 ble (N=0,Z=0 only on a hit) */
        wr32(m, a4 + 0x00C6u, r->a[0]);             /* 0x14F588 move.l a0,$c6(a4) */
    else
        wr32(m, a4 + 0x00C6u, 0u);                  /* 0x14F58E */

    r->a[7] += 4u;                                  /* 0x14F596 rts */
}

/* 0x15F76C: initialiser for id 0x164. */
static void s_15f76c(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];

    wr16(m, a4 + 0x005Eu, 0u);                      /* 0x15F76C */
    wr16(m, a4 + 0x004Eu, 2u);                      /* 0x15F772 */
    wr32(m, a4 + 0x0064u, 0u);                      /* 0x15F778 */
    wr32(m, a4 + 0x0068u, 0u);                      /* 0x15F780 */
    wr32(m, a4 + 0x0090u, 0x00005C00u);             /* 0x15F788 */
    wr16(m, a4 + 0x0052u, 0u);                      /* 0x15F790 */
    wr16(m, a4 + 0x0054u, 3u);                      /* 0x15F796 */
    wr32(m, a4 + 0x00D4u, 0u);                      /* 0x15F79C */
    wr16(m, a4 + 0x0096u, 0x002Eu);                 /* 0x15F7A4 */
    if (rd16(m, a5 - 0x6104u) == 2u)                /* 0x15F7AA */
        wr16(m, a4 + 0x0096u, 0x0076u);             /* 0x15F7B4 */
    if (rd16(m, a5 - 0x6104u) == 3u)                /* 0x15F7BA */
        wr16(m, a4 + 0x0096u, 0x0068u);             /* 0x15F7C4 */
    wr16(m, a4 + 0x00D4u, rd16(m, a4 + 0x0054u));   /* 0x15F7CA */

    push_word(m, r, rd16(m, a4 + 0x004Au));         /* 0x15F7D0 */
    push_word(m, r, rd16(m, a4 + 0x0046u));         /* 0x15F7D4 */
    push_long(m, r, 0x15F742u);                     /* 0x15F7D8 jsr $14f550.l */
    s_14f550(m, r);
    r->a[7] += 4u;                                  /* 0x15F742 addq.w #$4,a7 */

    wr32(m, a4 + 0x001Cu, 0x0015F922u);             /* 0x15F744 */
    r->a[0] = a4 + 0x0034u;                         /* 0x15F74C lea.l $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);                 /* 0x15F750 */
    wr16(m, a4 + 0x0044u, 0u);                      /* 0x15F754 */
    push_long(m, r, 0x15F75Eu);                     /* 0x15F758 jsr $a6954.l */
    s_a6954(m, r);
    wr32(m, a4 + 0x0004u, 0u);                      /* 0x15F75E */
    s_3a4a(m, r);                                   /* 0x15F766 jmp $3a4a.l */
}

/* 0x15F808: initialiser for id 0x17F. */
static void s_15f808(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];

    wr16(m, a4 + 0x005Eu, 0u);                      /* 0x15F808 */
    wr16(m, a4 + 0x004Eu, 2u);                      /* 0x15F80E */
    wr32(m, a4 + 0x0064u, 0u);                      /* 0x15F814 */
    wr32(m, a4 + 0x0068u, 0u);                      /* 0x15F81C */
    wr32(m, a4 + 0x0090u, 0x00005C00u);             /* 0x15F824 */
    wr16(m, a4 + 0x0052u, 0u);                      /* 0x15F82C */
    wr16(m, a4 + 0x0054u, 3u);                      /* 0x15F832 */
    wr16(m, a4 + 0x0096u, 0x002Eu);                 /* 0x15F838 */
    if (rd16(m, a5 - 0x6104u) == 2u)                /* 0x15F83E */
        wr16(m, a4 + 0x0096u, 0x0076u);             /* 0x15F848 */
    if (rd16(m, a5 - 0x6104u) == 3u)                /* 0x15F84E */
        wr16(m, a4 + 0x0096u, 0x0068u);             /* 0x15F858 */

    push_word(m, r, rd16(m, a4 + 0x004Au));         /* 0x15F85E */
    push_word(m, r, rd16(m, a4 + 0x0046u));         /* 0x15F862 */
    push_long(m, r, 0x15F86Cu);                     /* 0x15F866 jsr $14f550.l */
    s_14f550(m, r);
    r->a[7] += 4u;                                  /* 0x15F86C addq.w #$4,a7 */

    wr32(m, a4 + 0x001Cu, 0x0015F986u);             /* 0x15F86E */
    r->a[0] = a4 + 0x0034u;                         /* 0x15F876 */
    wr32(m, a4 + 0x0020u, r->a[0]);                 /* 0x15F87A */
    wr16(m, a4 + 0x0044u, 0u);                      /* 0x15F87E */
    push_long(m, r, 0x15F888u);                     /* 0x15F882 jsr $a6954.l */
    s_a6954(m, r);
    wr32(m, a4 + 0x0004u, 0u);                      /* 0x15F888 */
    s_3a4a(m, r);                                   /* 0x15F890 jmp $3a4a.l */
}

/* 0x00393C: spawn one object from the record staged at A5-0x60C0 (class word),
 * -0x60C6 (x), -0x60C4 (y), -0x60C2 (id). D0 = the new object. Returns -1 when
 * the id selects an initialiser this file does not carry. */
static int s_393c(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t d1, a4;
    uint16_t type;

    r->a[7] -= 24u;                                 /* 0x00393C movem.l */
    wr32(m, r->a[7] + 0u, r->a[4]);
    wr32(m, r->a[7] + 4u, r->a[2]);
    wr32(m, r->a[7] + 8u, r->a[1]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->d[2]);
    wr32(m, r->a[7] + 20u, r->d[1]);

    push_long(m, r, 0x003944u);                     /* 0x003940 bsr.w $39c0 */
    s_39c0(m, r);
    push_long(m, r, r->d[0]);                       /* 0x003944 movem.l d0,-(a7) */

    if (r->d[0] != 0u) {                            /* 0x003948 tst.l d0 */
        push_long(m, r, 0x003952u);                 /* 0x00394C jsr $a68fe.l */
        s_a68fe(m, r);
        if (r->d[0] != 0u) {                        /* 0x003952 tst.l d0 */
            a4 = r->a[4];
            wr16(m, a5 - 0x60F0u, (uint16_t)(rd16(m, a5 - 0x60F0u) + 1u)); /* 0x003956 */
            wr32(m, a4 + 0x0038u, 0u);              /* 0x00395A */
            d1 = rd32(m, a5 - 0x60E2u);             /* 0x003962 move.l -$60e2(a5),d1 */
            if (d1 == 0u)                           /* 0x003966 bne.b $396c */
                wr32(m, a5 - 0x60E6u, a4);          /* 0x003968 */
            wr32(m, a5 - 0x60E2u, a4);              /* 0x00396C */
            wr32(m, a4 + 0x0034u, d1);              /* 0x003970 */
            if (d1 != 0u) {                         /* 0x003974 beq.b $397c */
                r->a[0] = d1;                       /* 0x003976 movea.l d1,a0 */
                wr32(m, d1 + 0x0038u, a4);          /* 0x003978 */
            }
            wr16(m, a4 + 0x005Cu, rd16(m, a5 - 0x60C0u)); /* 0x00397C */
            wr16(m, a4 + 0x00D2u, rd16(m, a5 + 0x1BACu)); /* 0x003982 */
            wr16(m, a4 + 0x0046u, rd16(m, a5 - 0x60C6u)); /* 0x003988 */
            wr16(m, a4 + 0x004Au, rd16(m, a5 - 0x60C4u)); /* 0x00398E */

            type = rd16(m, a5 - 0x60C2u);           /* 0x003994 */
            d1 = set_word(r->d[1], type);           /* 0x003998 move.w d1,$5a(a4) */
            r->d[1] = d1;
            wr16(m, a4 + 0x005Au, (uint16_t)d1);
            d1 = set_word(d1, (uint16_t)(((uint16_t)d1 - 1u) & 0x00FFu)); /* 0x00399C/9E */
            r->d[1] = d1;
            r->a[0] = 0x000A6352u;                  /* 0x0039A2 lea.l $a6352.l,a0 */
            r->a[1] = rd32(m, 0x000A6352u + (uint32_t)sx16((uint16_t)d1) * 4u); /* 0x0039A8 */

            push_long(m, r, r->d[0]);               /* 0x0039AC movem.l d0,-(a7) */
            push_long(m, r, 0x0039B2u);             /* 0x0039B0 jsr (a1) */
            switch (r->a[1]) {
            case 0x0015F76Cu: s_15f76c(m, r); break;
            case 0x0015F808u: s_15f808(m, r); break;
            default:
                return -1;                          /* initialiser not carried here */
            }
            r->d[0] = rd32(m, r->a[7]);             /* 0x0039B2 movem.l (a7)+,d0 */
            r->a[7] += 4u;
        }
    }

    r->d[0] = rd32(m, r->a[7]);                     /* 0x0039B6 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    r->a[4] = rd32(m, r->a[7] + 0u);                /* 0x0039BA movem.l (a7)+ */
    r->a[2] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->d[2] = rd32(m, r->a[7] + 16u);
    r->d[1] = rd32(m, r->a[7] + 20u);
    r->a[7] += 28u;                                 /* 0x0039BE rts */
    return 0;
}

/* 0x159E44: spawn the two floor props (ids 0x164 and 0x17F) beside the
 * object, snapping each x to the floor edge found by 0x0BD5B6 (left prop) or
 * 0x0BD620 (right prop). Every spawned object copies A4+0xCC; D0/A0 end at
 * the last spawn. */
static int s_159e44(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0, d1, d2, a0;

    d2 = set_word(r->d[2], rd16(m, a4 + 0x0046u));                 /* 0x159E44 */
    d0 = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x004Au) - 2u)); /* 0x159E48 */
    wr16(m, a5 - 0x60C6u, (uint16_t)d2);                           /* 0x159E50 */
    wr16(m, a5 - 0x60C4u, (uint16_t)d0);                           /* 0x159E54 */
    wr16(m, a5 - 0x60C2u, 0x0164u);                                /* 0x159E58 */
    r->d[0] = d0;
    r->d[2] = d2;
    push_long(m, r, 0x00159E64u);                                  /* 0x159E5E jsr $393c.l */
    if (s_393c(m, r) < 0)
        return -1;
    if (r->d[0] != 0u) {                                           /* 0x159E64 tst.l d0 */
        a0 = r->d[0];                                              /* 0x159E6A movea.l d0,a0 */
        wr16(m, a0 + 0x00CCu, rd16(m, a4 + 0x00CCu));              /* 0x159E6C */
        r->a[0] = a0;
    }

    d2 = set_word(r->d[2], (uint16_t)(rd16(m, a4 + 0x0046u) - 0x18u)); /* 0x159E72 */
    d0 = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x004Au) - 2u));    /* 0x159E7A */
    d0 &= 0x0000FFFFu;                                                 /* 0x159E82 move.w d0,d0 */
    d1 = set_word(r->d[1], rd16(m, a4 + 0x0046u));                     /* 0x159E84 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    push_long(m, r, 0x00159E8Eu);                                  /* 0x159E88 jsr $bd5b6.l */
    s_bd5b6(m, r);
    d0 = r->d[0];
    if (!((int16_t)(uint16_t)d0 < (int16_t)(uint16_t)d2)) {        /* 0x159E8E cmp/blt */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 4u));          /* 0x159E94 */
        d2 = set_word(d2, (uint16_t)d0);                           /* 0x159E96 move.w d0,d2 */
    }

    d0 = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x004Au) - 2u)); /* 0x159E98 */
    wr16(m, a5 - 0x60C6u, (uint16_t)d2);                           /* 0x159EA0 */
    wr16(m, a5 - 0x60C4u, (uint16_t)d0);                           /* 0x159EA4 */
    wr16(m, a5 - 0x60C2u, 0x017Fu);                                /* 0x159EA8 */
    r->d[0] = d0;
    r->d[2] = d2;
    push_long(m, r, 0x00159EB4u);                                  /* 0x159EAE jsr $393c.l */
    if (s_393c(m, r) < 0)
        return -1;
    if (r->d[0] != 0u) {                                           /* 0x159EB4 */
        a0 = r->d[0];
        wr16(m, a0 + 0x00CCu, rd16(m, a4 + 0x00CCu));              /* 0x159EBC */
        r->a[0] = a0;
    }

    d2 = set_word(r->d[2], (uint16_t)(rd16(m, a4 + 0x0046u) + 0x18u)); /* 0x159EC2 */
    d0 = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x004Au) - 2u));    /* 0x159ECA */
    d0 &= 0x0000FFFFu;                                                 /* 0x159ED2 */
    d1 = set_word(r->d[1], rd16(m, a4 + 0x0046u));                     /* 0x159ED4 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    push_long(m, r, 0x00159EDEu);                                  /* 0x159ED8 jsr $bd620.l */
    s_bd620(m, r);
    d0 = r->d[0];
    if (!((int16_t)(uint16_t)d0 > (int16_t)(uint16_t)d2)) {        /* 0x159EDE cmp/bgt */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 4u));          /* 0x159EE4 */
        d2 = set_word(d2, (uint16_t)d0);                           /* 0x159EE6 */
    }

    d0 = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x004Au) - 2u)); /* 0x159EE8 */
    wr16(m, a5 - 0x60C6u, (uint16_t)d2);                           /* 0x159EF0 */
    wr16(m, a5 - 0x60C4u, (uint16_t)d0);                           /* 0x159EF4 */
    wr16(m, a5 - 0x60C2u, 0x017Fu);                                /* 0x159EF8 */
    r->d[0] = d0;
    r->d[2] = d2;
    push_long(m, r, 0x00159F04u);                                  /* 0x159EFE jsr $393c.l */
    if (s_393c(m, r) < 0)
        return -1;
    if (r->d[0] != 0u) {                                           /* 0x159F04 */
        a0 = r->d[0];
        wr16(m, a0 + 0x00CCu, rd16(m, a4 + 0x00CCu));              /* 0x159F0C */
        r->a[0] = a0;
    }
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[7] += 4u;                                                 /* 0x159F12 rts */
    return 0;
}

/* 0x159984: clear the two 0x24-byte sub-records of the claimed slot, probe
 * the floor under (A4+0x46, A4+0x4A) with 0x0BD9F2 and either keep the upper
 * script 0x159BDA or snap A4+0x4A one step down and use 0x159B04; then prime
 * the slot's first record and drop the two floor props. */
static int s_159984(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a2 = r->a[2];
    uint32_t d1 = set_word(r->d[1], 0u);
    uint32_t d0, a1, a3;

    a1 = a2 + 0x0002u;                              /* 0x159988 lea.l $2(a2),a1 */
    for (;;) {                                      /* 0x15998C..0x1599A2 */
        wr16(m, a1, 0u);
        wr16(m, a1 + 0x0002u, 0u);
        wr16(m, a1 + 0x0006u, 0u);
        a1 += 0x0024u;
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 1u));
        if ((uint16_t)d1 == 0xFFFFu)
            break;
    }

    a3 = 0x00159BDAu;                               /* 0x1599A6 lea.l $159bda(pc),a3 */
    d1 = set_word(d1, rd16(m, a4 + 0x004Au));       /* 0x1599AA */
    d0 = set_word(r->d[0], rd16(m, a4 + 0x0046u));  /* 0x1599AE */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[1] = a1;
    push_long(m, r, 0x001599B8u);                   /* 0x1599B2 jsr $bd9f2.l */
    (void)Ea_0BD9F2(m, r);

    d0 = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 4u)); /* 0x1599B8 */
    if ((int16_t)(uint16_t)d0 > (int16_t)rd16(m, a4 + 0x004Au)) { /* 0x1599BA bgt */
        r->d[0] = d0;
    } else {
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 4u));        /* 0x1599C2 */
        wr16(m, a4 + 0x004Au, (uint16_t)d0);                     /* 0x1599C4 */
        a3 = 0x00159B04u;                                        /* 0x1599C8 */
        r->d[0] = d0;
    }
    r->a[3] = a3;

    a1 = 0x001595E8u;                               /* 0x1599CC lea.l $1595e8(pc),a1 */
    wr16(m, a2 + 0x05B0u, rd16(m, a1));             /* 0x1599D0 */
    wr16(m, a2 + 0x05A6u, 0u);                      /* 0x1599D4 */
    wr16(m, a2 + 0x05A8u, 0u);                      /* 0x1599DA */
    wr16(m, a2 + 0x05AEu, 0u);                      /* 0x1599E0 */

    a1 = a2 + 0x0002u;                              /* 0x1599E6 */
    wr32(m, a2 + 0x05AAu, a1);                      /* 0x1599EA */
    wr16(m, a1 + 0x0002u, 0u);                      /* 0x1599EE */
    wr16(m, a1 + 0x0006u, 0u);                      /* 0x1599F4 */
    wr16(m, a1, 0xFFFFu);                           /* 0x1599FA */
    wr16(m, a1 + 0x0012u, 0u);                      /* 0x1599FE */
    wr16(m, a1 + 0x0016u, rd16(m, a3));             /* 0x159A04 */
    wr32(m, a1 + 0x000Eu, rd32(m, a3 + 0x0002u));   /* 0x159A08 */
    wr16(m, a1 + 0x000Au, rd16(m, a3 + 0x0006u));   /* 0x159A0E */
    wr16(m, a1 + 0x000Cu, rd16(m, a3 + 0x0008u));   /* 0x159A14 */
    a3 += 0x0010u;                                  /* 0x159A1A */
    wr32(m, a2 + 0x05A2u, a3);                      /* 0x159A1E */
    wr32(m, a2 + 0x05AAu, rd32(m, a2 + 0x05AAu) + 0x24u); /* 0x159A22 */
    wr16(m, a2 + 0x05AEu, (uint16_t)(rd16(m, a2 + 0x05AEu) + 1u)); /* 0x159A2A */

    r->a[1] = a1;
    r->a[3] = a3;
    push_long(m, r, 0x00159A32u);                   /* 0x159A2E bsr.w $159e44 */
    if (s_159e44(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                  /* 0x159A32 rts */
    return 0;
}

int Ea_159936(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a2, d1, a0;

    wr8(m, a4 + 0x00ADu, (uint8_t)(rd8(m, a4 + 0x00ADu) & 0xFEu)); /* 0x159936 bclr.b #0 */

    a2 = a5 + 0x37B4u;                              /* 0x15993C lea.l $37b4(a5),a2 */
    d1 = set_word(r->d[1], 2u);                     /* 0x159940 move.w #$2,d1 */
    for (;;) {
        if (rd16(m, a2) == 0u) {                    /* 0x159944 tst.w (a2) */
            wr16(m, a2, 0xFFFFu);                   /* 0x15994A */
            wr32(m, a4 + 0x00DEu, a2);              /* 0x15994E */
            r->a[2] = a2;
            r->d[1] = d1;
            push_long(m, r, 0x00159956u);           /* 0x159952 bsr.w $159984 */
            if (s_159984(m, r) < 0)
                return -1;
            wr16(m, a4 + 0x004Eu, 3u);              /* 0x159956 move.w #$3,$4e(a4) */
            r->a[7] += 4u;                          /* 0x159982 rts */
            return 0;
        }
        a2 += 0x05B2u;                              /* 0x15995E */
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 1u)); /* 0x159962 dbra d1 */
        if ((uint16_t)d1 == 0xFFFFu)
            break;
    }

    wr32(m, a4 + 0x00DEu, 0u);                      /* 0x159966 */
    wr32(m, a4 + 0x001Cu, 0x0015988Eu);             /* 0x15996E */
    a0 = a4 + 0x0034u;                              /* 0x159976 lea.l $34(a4),a0 */
    wr32(m, a4 + 0x0020u, a0);                      /* 0x15997A */
    wr16(m, a4 + 0x0044u, 0u);                      /* 0x15997E */

    r->d[1] = d1;
    r->a[0] = a0;
    r->a[2] = a2;
    r->a[7] += 4u;                                  /* 0x159982 rts */
    return 0;
}
