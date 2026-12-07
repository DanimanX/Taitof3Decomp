/* ROM 0x0C2B0A: per-frame update of the player object at A4 -- gate on the
 * A5+0x1BEE freeze word, reload the motion targets +0x82C/+0x82E, run the
 * sub-steps 0x0BFA38..0x0C205A, then dispatch through 0x0C216E/0x0C2216 or
 * 0x0C20D6/0x0C2204 into the object's script body, else fall through to the
 * shared 0x0C2416/0x0C2706/0x0C24D4 tail.
 *
 *   0C2B0A  tst.w $1bee(a5) ; bne $c2b1e ; tst.l $9c(a4) ; ble $c2b24 ;
 *           tst.w $828(a4) ; bne $c2ad8 ; bra $c2b24
 *   0C2B1E  move.w #$b4,$82a(a4)
 *   0C2B24  move.w $ba(a4),$82c(a4) ; move.w $be(a4),$82e(a4)
 *   0C2B30  jsr 0BFA38 / 0C1A1E / 0C18F2 / 0C00A2
 *   0C2B48  jsr 0C1A8C / 0C05A2 / 0C03CC / 0BFA96 / 0C0196
 *   0C2B66  tst.w $848(a4) ; if 0: jsr 0C07D6 / 0C177A / 0C0E92
 *   0C2B7E  jsr 0C205A ; if (([$ae,a4],$c) & 0x800): $56(a4)=$52(a4),
 *           $82a(a4)=0xB4
 *   0C2BA0  tst.w $1bee(a5) ; bne $c2be8
 *   0C2BA6  jsr 0C216E ; beq $c2bc8 ; jsr 0C2216 ; clr.l $52(a4) ;
 *           bsr 0C38F0 ; movea.l ([$72,a4],$4),a0 ; jmp (a0)
 *   0C2BC8  jsr 0C20D6 ; beq $c2be8 ; jsr 0C2204 ; clr.l $52(a4) ;
 *           bsr 0C38F0 ; movea.l ([$72,a4],$4),a0 ; jmp (a0)
 *   0C2BE8  jsr 0C2416 ; jsr 0C2706 ; jmp 0C24D4
 *   0C2AD8  move.w #$258,$70(a4) ; reload $82c/$82e ; subq.w #4,$82e(a4) ;
 *           jsr 0BFA38 / 0C1A1E / 0C18F2 / 0C1E20 ; bra $c2b48
 *
 * Both jmp (a0) sites and the final jmp are tail jumps: no return address is
 * pushed there, so the callee's own rts pops our caller's PC.
 *
 * Three callees are carried as static helpers because their accepted
 * translations disagree with the ROM on paths their own captures never hit;
 * each one says so at its definition (0x0C18F2, and 0x0C0196/0x0C019E with
 * 0x0C00A2, which reaches 0x0C019E directly). */
#include "ea_auto.h"

/* bftst (a0){d0:1} at 0x0BD538: the bit offset is the column in D0 (dynamic), counted from the MSB of (a0). */
#define EA_MAP_BIT(m, a0, col) (rd8((m), (a0) + ((uint32_t)(uint16_t)(col) >> 3)) & (0x80u >> ((uint16_t)(col) & 7u)))

/* cmp2.w (ea),Dn: true when v lies OUTSIDE the signed inclusive bounds. */
static int outside(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea), hi = (int16_t)rd16(m, ea + 2u);
    return (int16_t)v < lo || (int16_t)v > hi;
}

static uint16_t asr16(uint16_t v, unsigned n)
{
    int16_t s = (int16_t)v;
    return s >= 0 ? (uint16_t)(s >> n) : (uint16_t)~((uint16_t)(~s) >> n);
}

/* 0x0BD516: probe one tile; D0 = 0xFFFF with N set when bit 7 of the tile byte
 * is set, D0 = 0 (Z) when the coordinates fall outside the tile map. */
static void h_BD516(const f3mem_t *m, uint32_t a5, uint32_t *d0p, uint32_t *d1p,
                    uint32_t *a0p)
{
    uint32_t d0 = *d0p, d1 = *d1p, a0 = *a0p;
    uint16_t v;

    v = (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x0998u));   /* 0x0BD516 */
    v = asr16(v, 2);
    d0 = set_word(d0, v);
    if ((uint16_t)d0 >= rd16(m, a5 + 0x099Cu)) {           /* 0x0BD520 bcc */
        d0 = 0u;
        *d0p = d0; *d1p = d1; *a0p = a0;
        return;
    }
    v = (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x099Au));
    v = asr16(v, 1);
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

/* 0x0BD546: find the object under (D0.w,D1.w).  The class mirrors the condition
 * codes the ROM leaves at its rts: 3 = a solid tile (N), 0 = nothing (Z),
 * 1 = the body box, 2 = the extra box.  As in the ROM, a movem.w brings the two
 * probe words back, so only their low halves change. */
static int h_BD546(const f3mem_t *m, uint32_t a5, uint32_t *d0p, uint32_t *d1p,
                   uint32_t *a0p)
{
    uint32_t d0 = *d0p, d1 = *d1p, a0 = *a0p;
    uint16_t sd0 = (uint16_t)d0, sd1 = (uint16_t)d1;
    uint32_t d2, a1;
    int solid;

    h_BD516(m, a5, &d0, &d1, &a0);                         /* 0x0BD54A bsr */
    solid = (uint16_t)d0 != 0u;                            /* 0x0BD550 bne */
    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)(sd0);                         /* 0x0BD54C movem.w */
    d1 = (uint32_t)(int32_t)(int16_t)(uint16_t)(sd1);
    if (solid) {
        *d0p = d0; *d1p = d1; *a0p = a0;
        return 3;
    }
    if ((int16_t)rd16(m, 0x41B818u) < 0) {                 /* 0x0BD558 bmi */
        d0 = 0u;                                           /* 0x0BD59A moveq #0 */
        *d0p = d0; *d1p = d1; *a0p = a0;
        return 0;
    }
    d2 = rd16(m, 0x41B818u);                               /* 0x0BD55E */
    a1 = 0x41B81Cu;                                        /* 0x0BD564 lea */
    for (;;) {
        a0 = rd32(m, a1);                                  /* 0x0BD56A movea.l */
        a1 += 4u;
        if (!outside(m, a0 + 0x34u, (uint16_t)d0)) {       /* 0x0BD56C cmp2 ; bcs */
            if (!outside(m, a0 + 0x3Cu, (uint16_t)d1)) {   /* 0x0BD574 cmp2 ; bcc */
                d0 = 1u;
                break;
            }
        }
        if (rd32(m, a0 + 0x24u) != 0u) {                   /* 0x0BD57C tst.l */
            if (!outside(m, a0 + 0x24u, (uint16_t)d0)) {
                if (!outside(m, a0 + 0x2Cu, (uint16_t)d1)) {
                    d0 = 2u;
                    break;
                }
            }
        }
        if (d2 == 0u) {                                    /* 0x0BD592 dbra */
            d0 = 0u;
            break;
        }
        d2--;
    }
    *d0p = d0; *d1p = d1; *a0p = a0;
    return (int)(uint16_t)d0;
}

/* ROM 0x0C20D6: "can attack" probe, the 0x0C216E twin with the extra A4+0x46
 * gate and the A4+0xF4 second probe.  Success leaves D2 = -1 (Z clear) and D3
 * negated; every exit through 0x0C216A sets D2 = 0 (Z set). */
static int s_0C20D6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t a0 = r->a[0];
    int probe;

    if (rd32(m, a4 + 0x009Cu) == 0u)                   /* 0x0C20D6 beq.w */
        goto fail;
    if ((int16_t)rd16(m, a4 + 0x0086u) < 0)            /* 0x0C20DE bmi.w */
        goto fail;
    if ((int32_t)rd32(m, a4 + 0x0042u) <= 0)           /* 0x0C20E6 ble.b */
        goto fail;
    if (rd16(m, a4 + 0x0046u) != 0u)                   /* 0x0C20EC bne.b */
        goto fail;

    /* 0x0C20F2 move.w $e2(a4),d2 ; add.w $a0(a4),d2 */
    d2 = set_word(d2, (uint16_t)(rd16(m, a4 + 0x00E2u) +
                                 rd16(m, a4 + 0x00A0u)));
    d3 = set_word(d3, rd16(m, a4 + 0x0066u));          /* 0x0C20FA */
    /* 0x0C20FE move.l ([$ae,a4],$c),d0 ; 0x0C2106 andi.l #$2000 */
    d0 = rd32(m, rd32(m, a4 + 0x00AEu) + 0x000Cu) & 0x00002000u;
    if (d0 != 0u) {                                    /* 0x0C210C beq.b */
        if (rd16(m, a4 + 0x006Au) != 0u)               /* 0x0C2112 bne.b */
            d2 = set_word(d2, (uint16_t)((uint16_t)d2 + 6u));  /* 0x0C2118 */
        else
            d2 = set_word(d2, (uint16_t)((uint16_t)d2 - 6u));  /* 0x0C2114 */
    }
    d1 = set_word(d1, (uint16_t)d3);                   /* 0x0C211A move.w d3,d1 */
    d0 = set_word(d0, (uint16_t)d2);                   /* 0x0C211C move.w d2,d0 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 1u));  /* 0x0C211E addq.w #1 */

    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x000C2126u);                      /* 0x0C2120 jsr $bd8ce */
    Ea_0BD8CE(m, r);
    d0 = r->d[0];
    d1 = r->d[1];
    a0 = r->a[0];

    /* 0x0C2126 move.w $ea(a4),d1 ; add.w $a4(a4),d1 ; subq.w #1,d1 */
    d1 = set_word(d1, (uint16_t)(rd16(m, a4 + 0x00EAu) +
                                 rd16(m, a4 + 0x00A4u) - 1u));
    if ((int16_t)(uint16_t)d1 > (int16_t)(uint16_t)d0) /* 0x0C2130 cmp ; bgt */
        goto fail;
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 - (uint16_t)d0));  /* 0x0C2134 */
    d1 = set_word(d1, (uint16_t)d0);                   /* 0x0C2136 */
    d0 = set_word(d0, (uint16_t)d2);                   /* 0x0C2138 */

    /* 0x0C213A jsr $bd546 ; 0x0C2140 bpl 0x0C216A: only the solid-tile exit
     * leaves N set (D0 = 0xFFFF), every other class clears it. */
    probe = h_BD546(m, a5, &d0, &d1, &a0);
    if (probe != 3)
        goto fail;

    /* 0x0C2142 move.w $f4(a4),d1 ; add.w $a4(a4),d1 ; 0x0C214A move.w d2,d0 */
    d1 = set_word(d1, (uint16_t)(rd16(m, a4 + 0x00F4u) +
                                 rd16(m, a4 + 0x00A4u)));
    d0 = set_word(d0, (uint16_t)d2);

    /* 0x0C214C jsr $bd546 ; 0x0C2152 ble 0x0C216A: fail on Z (nothing) or N */
    probe = h_BD546(m, a5, &d0, &d1, &a0);
    if (probe == 0 || probe == 3)
        goto fail;
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 2u));  /* 0x0C2154 subq.w #2 */
    if ((uint16_t)d0 != 0u)                            /* 0x0C2156 bne.b */
        goto fail;
    if (rd16(m, a0 + 0x0004u) == 0u)                   /* 0x0C2158 beq.b */
        goto fail;
    if ((int16_t)rd16(m, a0 + 0x001Eu) >= 0)           /* 0x0C2162 bge.b */
        goto fail;

    d3 = set_word(d3, (uint16_t)(0u - (uint16_t)d3));  /* 0x0C2164 neg.w d3 */
    d2 = 0xFFFFFFFFu;                                  /* 0x0C2166 moveq #$ff,d2 */
    goto out;

fail:
    d2 = 0u;                                           /* 0x0C216A moveq #$0,d2 */
out:
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0;
    r->a[7] += 4u;                                     /* 0x0C216C rts */
    return 0;
}

/* ROM 0x0C18F2: floor-contact handler -- unless A4+0x42 already points at a
 * hit, probe the map/object list at the A4+0x8E/+0x90 box corner (or at the
 * three clamped A4+0xDA../+0xE0 points) and publish the record in A4+0x42 with
 * its +0x18/+0x1A pair in +0x48/+0x4A.  A box code of 1 then arms 0x0CEDF6
 * through 0x0C2904/0x0C2922.
 *
 * Every probe's bgt/ble accepts only a real record (class 1 = body box or
 * 2 = extra box); the third one, 0x0C19AA `ble`, also rejects the solid-grid
 * exit, because 0x0BD516 leaves N set when it returns 0xFFFF.  (The accepted
 * Ea_0C18F2 models that `ble` as "class == 0" and so publishes a target from
 * the solid-grid exit, which this routine's capture contradicts.) */
static int s_0C18F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d5 = r->d[5];
    uint32_t a0 = r->a[0];
    int probe;

    if ((int32_t)rd32(m, a4 + 0x009Cu) <= 0)        /* 0x0C18F2 ble.w */
        goto ret;
    if ((int32_t)rd32(m, a4 + 0x0042u) > 0)         /* 0x0C18FA bgt.w */
        goto have_record;

    if (rd16(m, rd32(m, a4 + 0x0072u) + 0x000Cu) != 0u) { /* 0x0C1902 */
        /* 0x0C190E..0x0C191A: position + the A4+0x8E/+0x90 box corner */
        d1 = set_word(d1, rd16(m, a4 + 0x00A4u));
        d0 = set_word(d0, rd16(m, a4 + 0x00A0u));
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x008Eu)));
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 + rd16(m, a4 + 0x0090u)));
        push_long(m, r, 0x000C1924u);               /* 0x0C191E jsr 0x0BD546 */
        probe = h_BD546(m, a5, &d0, &d1, &a0);
        if (probe == 0 || probe == 3)               /* 0x0C1924 bgt */
            goto ret;
        goto hit;                                   /* 0x0C1928 bra */
    }

    /* 0x0C192C..0x0C1960: first clamped probe (A4+0xDA/+0xDC) */
    d0 = set_word(d0, rd16(m, a4 + 0x00DAu));
    d1 = set_word(d1, rd16(m, a4 + 0x00DCu));
    d5 = set_word(d5, rd16(m, a4 + 0x00E6u));
    if ((int16_t)(uint16_t)d5 > (int16_t)rd16(m, a4 + 0x00EEu))
        d5 = set_word(d5, rd16(m, a4 + 0x00EEu));
    if ((int16_t)(uint16_t)d0 < (int16_t)(uint16_t)d5)
        d0 = set_word(d0, (uint16_t)d5);
    d5 = set_word(d5, rd16(m, a4 + 0x00E8u));
    if ((int16_t)(uint16_t)d5 < (int16_t)rd16(m, a4 + 0x00F0u))
        d5 = set_word(d5, rd16(m, a4 + 0x00F0u));
    if ((int16_t)(uint16_t)d0 > (int16_t)(uint16_t)d5)
        d0 = set_word(d0, (uint16_t)d5);
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x00A0u)));
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + rd16(m, a4 + 0x00A4u)));
    push_long(m, r, 0x000C196Au);                   /* 0x0C1964 jsr 0x0BD546 */
    probe = h_BD546(m, a5, &d0, &d1, &a0);
    if (probe == 0 || probe == 3)                   /* 0x0C196A bgt */
        goto ret;

    /* 0x0C196C..0x0C19A0: second clamped probe (A4+0xDE/+0xE0) */
    d0 = set_word(d0, rd16(m, a4 + 0x00DEu));
    d1 = set_word(d1, rd16(m, a4 + 0x00E0u));
    d5 = set_word(d5, rd16(m, a4 + 0x00E6u));
    if ((int16_t)(uint16_t)d5 > (int16_t)rd16(m, a4 + 0x00EEu))
        d5 = set_word(d5, rd16(m, a4 + 0x00EEu));
    if ((int16_t)(uint16_t)d0 < (int16_t)(uint16_t)d5)
        d0 = set_word(d0, (uint16_t)d5);
    d5 = set_word(d5, rd16(m, a4 + 0x00E8u));
    if ((int16_t)(uint16_t)d5 < (int16_t)rd16(m, a4 + 0x00F0u))
        d5 = set_word(d5, rd16(m, a4 + 0x00F0u));
    if ((int16_t)(uint16_t)d0 > (int16_t)(uint16_t)d5)
        d0 = set_word(d0, (uint16_t)d5);
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x00A0u)));
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + rd16(m, a4 + 0x00A4u)));
    push_long(m, r, 0x000C19AAu);                   /* 0x0C19A4 jsr 0x0BD546 */
    probe = h_BD546(m, a5, &d0, &d1, &a0);
    if (probe == 0 || probe == 3)                   /* 0x0C19AA ble */
        goto ret;

hit:                                                /* 0x0C19AC */
    wr16(m, a4 + 0x0046u, 0u);                      /* 0x0C19AC clr.w */
    wr32(m, a4 + 0x0042u, a0);                      /* 0x0C19B0 move.l a0 */
    wr16(m, a4 + 0x0048u, rd16(m, a0 + 0x0018u));   /* 0x0C19B4 */
    wr16(m, a4 + 0x004Au, rd16(m, a0 + 0x001Au));   /* 0x0C19BA */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 1u)); /* 0x0C19C0 subq.w #1 */
    if ((uint16_t)d0 != 0u)                         /* 0x0C19C2 bne */
        goto ret;
    wr16(m, a4 + 0x0046u, 0xFFFFu);                 /* 0x0C19C4 */
    if (rd16(m, rd32(m, a4 + 0x0072u) + 0x000Cu) == 0u) /* 0x0C19CA beq */
        goto ret;

    push_long(m, r, 0x000C19DCu);                   /* 0x0C19D6 jsr 0x0C2904 */
    Ea_0C2904(m, r);
    d0 = r->d[0];
    if (d0 != 0u) {                                 /* 0x0C19DC bne 0x0C19FA */
        push_word(m, r, 0xFFFFu);
        push_word(m, r, rd16(m, a4 + 0x0004u));
        push_long(m, r, 0x000C1A08u);               /* 0x0C1A02 jsr 0x0CEDF6 */
        Ea_0CEDF6(m, r);
        r->a[7] += 4u;                              /* 0x0C1A08 addq.w #4,a7 */
        goto ret;
    }
    push_long(m, r, 0x000C19E4u);                   /* 0x0C19DE jsr 0x0C2922 */
    Ea_0C2922(m, r);
    d0 = r->d[0];
    if (d0 != 0u) {                                 /* 0x0C19E4 bne 0x0C1A0C */
        push_word(m, r, 0x0001u);
        push_word(m, r, rd16(m, a4 + 0x0004u));
        push_long(m, r, 0x000C1A1Au);               /* 0x0C1A14 jsr 0x0CEDF6 */
        Ea_0CEDF6(m, r);
        r->a[7] += 4u;
    }
    goto ret;

have_record:                                        /* 0x0C19E8 */
    a0 = rd32(m, a4 + 0x0042u);
    wr16(m, a4 + 0x0048u, rd16(m, a0 + 0x0018u));   /* 0x0C19EC */
    wr16(m, a4 + 0x004Au, rd16(m, a0 + 0x001Au));   /* 0x0C19F2 */

ret:                                                /* 0x0C19E6 / 0x0C19F8 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[5] = d5;
    r->a[0] = a0;
    r->a[7] = sp + 4u;                              /* the rts pops the PC */
    return 0;
}

/* ROM 0x0C00A2 / 0x0C019E / 0x0C0196: the per-frame step of the object at A4,
 * carried here because the accepted Ea_0C0196/Ea_0C019E read 0x0C01DC
 * `movea.l ([$9c,a4]),a0` as a SINGLE load; it is a memory-indirect double
 * load (A0 = long at (long at A4+0x9C)), and with the single load the mirror
 * limit D4 = ((*(A0+2)+1)<<4)-1 comes out wrong whenever A4+0x6A is set.
 * 0x0C00A2 has to be carried as well because it reaches 0x0C019E directly.
 * Everything below is the accepted translation with only that one fix. */
/* .b/.w helpers: only the addressed half of the long changes, with 16-bit wrap. */
static uint32_t wset(uint32_t d, uint16_t w)
{
    return (d & 0xFFFF0000u) | (uint32_t)w;
}

static uint16_t wget(uint32_t d)
{
    return (uint16_t)(d & 0xFFFFu);
}

static uint16_t wneg(uint16_t v)
{
    return (uint16_t)(0u - (uint32_t)v);
}

static uint16_t wasr1(uint16_t v)        /* asr.w #1 : floor(v/2), sign kept */
{
    return (uint16_t)((int32_t)(int16_t)v >> 1);
}

static uint32_t wswap(uint32_t v)        /* swap Dn */
{
    return (v << 16) | (v >> 16);
}

/* ext.w after move.b: sign-extend the byte into the low word. */
static uint16_t sext8(uint8_t b)
{
    return (b & 0x80u) ? (uint16_t)(0xFF00u | (uint16_t)b) : (uint16_t)b;
}

/* Two sign-extended bytes as the long the ROM builds: hi in the high word. */
static uint32_t pack_sb(uint8_t hi, uint8_t lo)
{
    return ((uint32_t)sext8(hi) << 16) | (uint32_t)sext8(lo);
}

/* One easing block, e.g. 0x0C023A..0x0C0256:
 *   move.w src(a4),d0 ; [add.w $a0(a4),d0] ; sub.w dst(a4),d0 ; beq done
 *   bmi -> asr.w #1,d0 ; add.w d0,dst(a4)
 *   else -> neg.w d0 ; asr.w #1,d0 ; neg.w d0 ; add.w d0,dst(a4)
 * i.e. dst += diff/2 rounded away from zero; D0.w ends as that step. */
static uint32_t ease(const f3mem_t *m, uint32_t a4, uint32_t d0,
                     int32_t src_off, int32_t dst_off, uint16_t bias)
{
    uint16_t src = rd16(m, a4 + (uint32_t)src_off);
    uint16_t dst = rd16(m, a4 + (uint32_t)dst_off);
    uint16_t diff = (uint16_t)((uint16_t)(src + bias) - dst);
    uint16_t step;

    if (diff == 0u)                                   /* beq: D0.w is already 0 */
        return wset(d0, 0u);

    if (diff & 0x8000u)                               /* bmi taken */
        step = wasr1(diff);
    else
        step = wneg(wasr1(wneg(diff)));

    wr16(m, a4 + (uint32_t)dst_off, (uint16_t)(dst + step));
    return wset(d0, step);
}

static int s_0C019E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d4 = r->d[4];
    uint32_t a0 = r->a[0];

    /* 0x0C019E tst.w $80(a4) ; 0x0C01A2 beq.w $c023a */
    if (rd16(m, a4 + 0x080u) != 0u) {
        /* 0x0C01A6 lea.l ([$9c,a4],$18),a0 - full format, index suppressed:
         * a0 = long (A4+0x9C) + word outer displacement 0x18. */
        a0 = rd32(m, a4 + 0x09Cu) + 0x18u;

        d0 = pack_sb(rd8(m, a0 + 0u), rd8(m, a0 + 1u)); /* 0x0C01AE..0x0C01B6 */
        d1 = pack_sb(rd8(m, a0 + 2u), rd8(m, a0 + 3u)); /* 0x0C01B8..0x0C01C0 */
        d2 = pack_sb(rd8(m, a0 + 4u), rd8(m, a0 + 5u)); /* 0x0C01C2..0x0C01CA */
        d3 = pack_sb(rd8(m, a0 + 6u), rd8(m, a0 + 7u)); /* 0x0C01CC..0x0C01D4 */
        a0 += 8u;                                      /* four (a0)+ pairs */

        /* 0x0C01D6 tst.w $6a(a4) ; 0x0C01DA beq.b $c0200 */
        if (rd16(m, a4 + 0x06Au) != 0u) {
            a0 = rd32(m, rd32(m, a4 + 0x09Cu)); /* 0x0C01DC movea.l ([$9c,a4]),a0 */

            /* 0x0C01E2..0x0C01EA: D4.w = (((word (a0+2)) + 1) << 4) - 1 */
            d4 = wset(d4, (uint16_t)(rd16(m, a0 + 2u) + 1u));
            d4 = wset(d4, (uint16_t)(wget(d4) << 4));
            d4 = wset(d4, (uint16_t)(wget(d4) - 1u));

            /* 0x0C01EC..0x0C01FE: mirror D0 and D2 inside a D4-sized cell. */
            d0 = wset(d0, (uint16_t)(wneg(wget(d0)) + wget(d4)));
            d2 = wset(d2, (uint16_t)(wneg(wget(d2)) + wget(d4)));
            d0 = wswap(d0);
            d2 = wswap(d2);
            d0 = wset(d0, (uint16_t)(wneg(wget(d0)) + wget(d4)));
            d2 = wset(d2, (uint16_t)(wneg(wget(d2)) + wget(d4)));
        }

        wr32(m, a4 + 0x0E6u, d0);                      /* 0x0C0200 */
        wr32(m, a4 + 0x0EAu, d1);                      /* 0x0C0204 */
        wr32(m, a4 + 0x0EEu, d2);                      /* 0x0C0208 */
        wr32(m, a4 + 0x0F2u, d3);                      /* 0x0C020C */

        {
            uint16_t e2 = rd16(m, a4 + 0x0E2u);        /* 0x0C0210 move.w $e2(a4),d0 */
            uint16_t e4 = rd16(m, a4 + 0x0E4u);        /* 0x0C021E move.w $e4(a4),d1 */

            d0 = wset(d0, (uint16_t)(e2 - 3u));        /* 0x0C0214 subq.w #3 */
            d0 = wswap(d0);                            /* 0x0C0216 */
            d0 = wset(d0, e2);                         /* 0x0C0218 move.w $e2(a4),d0 */
            d0 = wset(d0, (uint16_t)(wget(d0) + 3u));  /* 0x0C021C addq.w #3 */
            d1 = wset(d1, (uint16_t)(e4 - 6u));        /* 0x0C0222 subq.w #6 */
            d1 = wswap(d1);                            /* 0x0C0224 */
            d1 = wset(d1, e4);                         /* 0x0C0226 */
        }
        wr32(m, a4 + 0x0F6u, d0);                      /* 0x0C022A */
        wr32(m, a4 + 0x0FAu, d1);                      /* 0x0C022E */
        wr32(m, a4 + 0x0FEu, d0);                      /* 0x0C0232 */
        wr32(m, a4 + 0x102u, d1);                      /* 0x0C0236 */
    }

    /* 0x0C023A..0x0C033A: eight half-distance steps, A4+0xE6..0xF4 against the
     * mirrored box A4+0xF6..0x104. */
    d0 = ease(m, a4, d0, 0x0E6, 0x0F6, 0u);            /* 0x0C023A */
    d0 = ease(m, a4, d0, 0x0E8, 0x0F8, 0u);            /* 0x0C025A */
    d0 = ease(m, a4, d0, 0x0EA, 0x0FA, 0u);            /* 0x0C027A */
    d0 = ease(m, a4, d0, 0x0EC, 0x0FC, 0u);            /* 0x0C029A */
    d0 = ease(m, a4, d0, 0x0EE, 0x0FE, 0u);            /* 0x0C02BA */
    d0 = ease(m, a4, d0, 0x0F0, 0x100, 0u);            /* 0x0C02DA */
    d0 = ease(m, a4, d0, 0x0F2, 0x102, 0u);            /* 0x0C02FA */
    d0 = ease(m, a4, d0, 0x0F4, 0x104, 0u);            /* 0x0C031A */

    /* 0x0C033A..0x0C03C6: same step for the biased copy at A4+0x83E..0x844,
     * sources A4+0xE6/0xE8/0xEE/0xF0 plus the signed word $a0(a4). */
    d0 = ease(m, a4, d0, 0x0E6, 0x83E, rd16(m, a4 + 0x0A0u)); /* 0x0C033A */
    d0 = ease(m, a4, d0, 0x0E8, 0x840, rd16(m, a4 + 0x0A0u)); /* 0x0C035E */
    d0 = ease(m, a4, d0, 0x0EE, 0x842, rd16(m, a4 + 0x0A0u)); /* 0x0C0382 */
    d0 = ease(m, a4, d0, 0x0F0, 0x844, rd16(m, a4 + 0x0A0u)); /* 0x0C03A6 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->a[0] = a0;
    r->a[7] = sp + 4u;                                /* 0x0C03CA rts */
    return 0;
}

/* ROM 0x0C0196: 0x0C019E unless the A4+0x7E hold word is set. */
static int s_0C0196(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a4 = r->a[4];

    if (rd16(m, a4 + 0x07Eu) != 0u) {              /* 0x0C0196 tst.w ; bne.w */
        r->a[7] = sp + 4u;                         /* 0x0C03CA rts */
        return 0;
    }
    return s_0C019E(m, r);                         /* 0x0C019E */
}

static uint32_t swap32c(uint32_t v)
{
    return (v << 16) | (v >> 16);
}

/* 0x0BFA46: read the packed signed-byte cell offset of side `side` from the
 * table at `tbl` (+0xA + side*2, high byte = x, low byte = y) and mirror x
 * inside the sprite cell when the attribute word is non-zero. */
static void h_BFA46(const f3mem_t *m, uint32_t tbl, uint16_t side, uint16_t attr,
                    uint32_t *xp, uint32_t *yp)
{
    uint32_t d0 = 0u, d1 = 0u, d2 = side;

    if ((int16_t)side >= 0) {
        if ((uint16_t)side <= 3u && attr != 0u)   /* 0x0BFA58 cmpi #3 ; bhi */
            d2 = (uint16_t)(side ^ 1u);           /* 0x0BFA64 eori.w #1,d2 */
        /* 0x0BFA68 move.w $a(a0,d2.w*2),d1 (extension 0x220A: scale 2) */
        d1 = rd16(m, tbl + 0x000Au + (uint32_t)(int16_t)d2 * 2u);
        /* 0x0BFA6C bfexts d1{16:8},d0 ; 0x0BFA70 ext.w d1 */
        d0 = (uint32_t)(int32_t)(int16_t)(int8_t)((d1 >> 8) & 0xFFu);
        d1 = (uint32_t)(int32_t)(int16_t)(int8_t)(d1 & 0xFFu);
    }
    if (attr != 0u) {                             /* 0x0BFA72 tst.w $1a(a7) */
        uint32_t t;

        d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)(0u - (uint16_t)d0);  /* neg.w */
        t = rd16(m, rd32(m, tbl) + 2u);           /* 0x0BFA7A move.w ([a0],$2),d2 */
        t = (uint16_t)((t + 1u) << 4);
        t = (uint16_t)(t - 1u);
        d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)((uint16_t)d0 + (uint16_t)t);
    }
    *xp = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;
    *yp = (uint32_t)(int32_t)(int16_t)(uint16_t)d1;
}

/* 0x0BFA96: refresh the five cell corner pairs A4+0xD2..0xE4 from A4+0x9C.
 * Leaves D3 = *(A4+0x9C) and D4 = (D4 & 0xFFFF0000)|word(A4+0x6A) behind, and
 * the caller's 0x0C04A2 uses that D4 as its second side. */
static void h_BFA96(const f3mem_t *m, uint32_t a4, uint32_t *d3p, uint32_t *d4p)
{
    uint32_t side, x, y;

    if (rd16(m, a4 + 0x080u) == 0u)               /* 0x0BFA96 tst.w $80(a4) */
        return;
    *d3p = rd32(m, a4 + 0x09Cu);                  /* 0x0BFA9E move.l $9c(a4),d3 */
    *d4p = set_word(*d4p, rd16(m, a4 + 0x06Au));  /* 0x0BFAA2 move.w $6a(a4),d4 */
    for (side = 0u; side < 5u; ++side) {          /* 0x0BFAA6..0x0BFB18 */
        h_BFA46(m, *d3p, (uint16_t)side, (uint16_t)*d4p, &x, &y);
        wr16(m, a4 + 0x0D2u + side * 4u, (uint16_t)x);
        wr16(m, a4 + 0x0D4u + side * 4u, (uint16_t)y);
    }
}

/* 0x0C04A2: refresh the collision box A4+0x8E..0x94; D4 = the side value. */
static void h_C04A2(const f3mem_t *m, uint32_t a4, uint32_t *d0p, uint32_t *d1p,
                    uint32_t *d2p, uint32_t *d3p, uint32_t *d4p)
{
    uint32_t d0 = *d0p, d1 = *d1p, d2 = *d2p, d3 = *d3p, d4 = *d4p, a0, x, y;

    /* 0x0C04A2 tst.w ([$72,a4],$c) */
    if (rd16(m, rd32(m, a4 + 0x072u) + 0x0Cu) != 0u) {
        a0 = rd32(m, a4 + 0x09Cu) + 0x1Cu;                 /* 0x0C04AC */
        d0 = set_word(d0, (uint16_t)(int16_t)(int8_t)rd8(m, a0));      /* 0x0C04B4 */
        d1 = set_word(d1, (uint16_t)(int16_t)(int8_t)rd8(m, a0 + 1u)); /* 0x0C04B6 */
        d2 = set_word(d2, (uint16_t)(int16_t)(int8_t)(rd16(m, a0 + 2u) & 0xFFu)); /* 0x0C04BE */
        d0 = set_word(d0, (uint16_t)d0 + (uint16_t)d1);     /* 0x0C04C0 */
        d0 = set_word(d0, asr16((uint16_t)d0, 1));          /* 0x0C04C2 */
        if (rd16(m, a4 + 0x06Au) != 0u) {                   /* 0x0C04C4 */
            a0 = rd32(m, rd32(m, a4 + 0x09Cu));             /* 0x0C04CA double load */
            d1 = set_word(d1, (uint16_t)(rd16(m, a0 + 2u) + 1u));
            d1 = set_word(d1, (uint16_t)((uint16_t)d1 << 4));
            d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 1u));
            d0 = set_word(d0, (uint16_t)(0u - (uint16_t)d0));
            d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d1));
        }
        wr16(m, a4 + 0x08Eu, (uint16_t)d0);
        wr16(m, a4 + 0x090u, (uint16_t)d2);
        wr16(m, a4 + 0x092u, (uint16_t)d0);
        wr16(m, a4 + 0x094u, (uint16_t)d2);
        *d0p = d0; *d1p = d1; *d2p = d2; *d3p = d3; *d4p = d4;
        return;
    }
    d3 = set_word(d3, rd16(m, rd32(m, a4 + 0x09Cu) + 8u)); /* 0x0C04F0 */
    if ((uint16_t)d3 <= 3u) {                              /* 0x0C04F8 bhi */
        if (rd16(m, a4 + 0x06Au) != 0u)
            d3 = set_word(d3, (uint16_t)(d3 ^ 1u));        /* 0x0C0504 eori.w */
    }
    h_BFA46(m, rd32(m, a4 + 0x09Cu), (uint16_t)d3, rd16(m, a4 + 0x06Au), &x, &y);
    d0 = set_word(d0, (uint16_t)x);                        /* 0x0C0518 */
    d1 = set_word(d1, (uint16_t)y);                        /* 0x0C051A */
    d2 = set_word(d2, rd16(m, a4 + 0x0E6u));   /* 0x0C051E move.w $e6(a4),d2 */
    if ((int16_t)d2 > (int16_t)rd16(m, a4 + 0x0EEu))
        d2 = set_word(d2, rd16(m, a4 + 0x0EEu));
    if ((int16_t)d0 < (int16_t)d2)
        d0 = set_word(d0, (uint16_t)d2);       /* 0x0C0530 move.w d2,d0 */
    d2 = set_word(d2, rd16(m, a4 + 0x0E8u));   /* 0x0C0532 */
    if ((int16_t)d2 < (int16_t)rd16(m, a4 + 0x0F0u))
        d2 = set_word(d2, rd16(m, a4 + 0x0F0u));
    if ((int16_t)d0 > (int16_t)d2)
        d0 = set_word(d0, (uint16_t)d2);       /* 0x0C0544 */
    wr16(m, a4 + 0x08Eu, (uint16_t)d0);
    wr16(m, a4 + 0x090u, (uint16_t)d1);
    if ((uint16_t)d4 <= 3u) {                              /* 0x0C054E bhi $c0598 */
        d4 = set_word(d4, (uint16_t)(d4 ^ 1u));            /* 0x0C0556 eori.w */
        h_BFA46(m, rd32(m, a4 + 0x09Cu), (uint16_t)d4, rd16(m, a4 + 0x06Au), &x, &y);
        d0 = set_word(d0, (uint16_t)x);                    /* 0x0C056A */
        d1 = set_word(d1, (uint16_t)y);                    /* 0x0C056C */
        d2 = set_word(d2, rd16(m, a4 + 0x0E6u));           /* 0x0C0570 move.w $e6(a4),d2 */
        if ((int16_t)d2 > (int16_t)rd16(m, a4 + 0x0EEu))
            d2 = set_word(d2, rd16(m, a4 + 0x0EEu));
        if ((int16_t)d0 < (int16_t)d2)
            d0 = set_word(d0, (uint16_t)d2);               /* 0x0C0582 move.w d2,d0 */
        d2 = set_word(d2, rd16(m, a4 + 0x0E8u));           /* 0x0C0584 */
        if ((int16_t)d2 < (int16_t)rd16(m, a4 + 0x0F0u))
            d2 = set_word(d2, rd16(m, a4 + 0x0F0u));
        if ((int16_t)d0 > (int16_t)d2)
            d0 = set_word(d0, (uint16_t)d2);               /* 0x0C0596 */
    }
    wr16(m, a4 + 0x092u, (uint16_t)d0);                    /* 0x0C0598 */
    wr16(m, a4 + 0x094u, (uint16_t)d1);                    /* 0x0C059C */
    *d0p = d0; *d1p = d1; *d2p = d2; *d3p = d3; *d4p = d4;
}

static int s_0C00A2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], sp0 = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d4 = r->d[4], d5 = r->d[5];
    uint32_t a0 = r->a[0];
    uint32_t cell;
    uint16_t ccr;

    wr16(m, a4 + 0x07Eu, 0u);                            /* 0x0C00A2 clr.w $7e(a4) */
    wr16(m, a4 + 0x080u, 0u);                            /* 0x0C00A6 clr.w $80(a4) */
    wr16(m, a4 + 0x0A8u, rd16(m, a4 + 0x06Au));          /* 0x0C00AA */
    cell = rd32(m, a4 + 0x09Cu);
    wr32(m, a4 + 0x0AAu, cell);                          /* 0x0C00B0 */
    ccr = (uint16_t)((r->sr & 0x10u) | ((cell & 0x80000000u) ? 0x08u : 0u) |
                     (cell == 0u ? 0x04u : 0u));

    push_word(m, r, ccr);                                /* 0x0C00B6 move.w ccr,-(a7) */

    wr16(m, a4 + 0x834u, (uint16_t)(rd16(m, a4 + 0x834u) + 1u)); /* 0x0C00B8 */
    {
        uint16_t t = (uint16_t)(rd16(m, a4 + 0x084u) - 1u); /* 0x0C00BC subq.w */

        wr16(m, a4 + 0x084u, t);
        if ((int16_t)t <= 0) {                           /* 0x0C00C0 bgt.w $c0154 */
            wr16(m, a4 + 0x080u, 0xFFFFu);               /* 0x0C00C4 */
            wr16(m, a4 + 0x082u, (uint16_t)(rd16(m, a4 + 0x082u) + 1u)); /* 0x0C00CA */
            d0 = set_word(d0, rd16(m, a4 + 0x082u));     /* 0x0C00CE */
            d0 = (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 16); /* 0x0C00D2 muls.w #$10 */
            a0 = rd32(m, rd32(m, a4 + 0x072u));          /* 0x0C00D6 memory indirect */
            /* 0x0C00DC tst.w (a0,d0.w) ; 0x0C00E0 bpl.b $c011a */
            if ((int16_t)rd16(m, a0 + (uint32_t)(int16_t)(uint16_t)d0) < 0) {
                if (rd16(m, a4 + 0x07Cu) != 0u)          /* 0x0C00E2 */
                    wr16(m, a4 + 0x06Au,                   /* 0x0C00E8 eori.w #1 */
                         (uint16_t)(rd16(m, a4 + 0x06Au) ^ 1u));
                wr16(m, a4 + 0x07Cu, 0u);                /* 0x0C00EE */
                d0 = 0u;                                 /* 0x0C00F2 moveq #$0 */
                a0 = rd32(m, a4 + 0x076u);               /* 0x0C00F4 */
                wr32(m, a4 + 0x072u, a0);                /* 0x0C00F8 */
                wr32(m, a4 + 0x076u, rd32(m, a0 + 8u));  /* 0x0C00FC */
                wr16(m, a4 + 0x082u, 0u);                /* 0x0C0102 */
                a0 = rd32(m, rd32(m, a4 + 0x072u));      /* 0x0C0106 */
                wr16(m, a4 + 0x07Eu, 0xFFFFu);           /* 0x0C010C */
                wr16(m, a4 + 0x834u, 0u);                /* 0x0C0112 */
                wr16(m, a4 + 0x07Au, 0u);                /* 0x0C0116 */
            }
            a0 += (uint32_t)(int16_t)(uint16_t)d0;       /* 0x0C011A adda.w d0,a0 */
            wr32(m, a4 + 0x0AEu, a0);                    /* 0x0C011C */
            d1 = set_word(d1, rd16(m, a4 + 0x0B2u));     /* 0x0C0120 */
            d1 = set_word(d1, (uint16_t)((uint16_t)d1 << 2)); /* 0x0C0124 lsl.w #2 */
            a0 = rd32(m, a0 + (uint32_t)(int16_t)(uint16_t)d1); /* 0x0C0126 */
            wr32(m, a4 + 0x09Cu, a0);                    /* 0x0C012A */
            /* 0x0C012E bftst $20(a0){10:1} ; sne.b d0 ; andi.w #$1,d0 -
             * bit offset 10 from the MSB of the byte at A0+0x20: byte 1,
             * third bit -> mask 0x20 */
            d0 = set_word(d0, ((rd8(m, a0 + 0x21u) & 0x20u) != 0u) ? 1u : 0u);
            wr16(m, a4 + 0x07Cu,                          /* 0x0C013A or.w d0,$7c(a4) */
                 (uint16_t)(rd16(m, a4 + 0x07Cu) | (uint16_t)d0));
            wr16(m, a4 + 0x084u, rd16(m, a0 + 4u));      /* 0x0C013E */
            {
                uint32_t a0saved = a0;

                push_long(m, r, a0);                     /* 0x0C0144 move.l a0,-(a7) */
                h_BFA96(m, a4, &d3, &d4);                /* 0x0C0146 bsr $bfa96 */
                /* 0x0C014A bsr $c019e - the callee works on the live register
                 * file, so hand it the current D0-D4/A0 and read them back. */
                r->d[0] = d0; r->d[1] = d1; r->d[2] = d2;
                r->d[3] = d3; r->d[4] = d4; r->a[0] = a0;
                push_long(m, r, 0x0C014Eu);
                s_0C019E(m, r);
                d0 = r->d[0]; d1 = r->d[1]; d2 = r->d[2];
                d3 = r->d[3]; d4 = r->d[4]; a0 = r->a[0];
                h_C04A2(m, a4, &d0, &d1, &d2, &d3, &d4); /* 0x0C014E bsr $c04a2 */
                a0 = a0saved;                            /* 0x0C0152 movea.l (a7)+,a0 */
                r->a[7] += 4u;
            }
        }
    }

    r->a[7] += 2u;                                       /* 0x0C0154 move.w (a7)+,ccr */
    if ((ccr & 0x04u) != 0u) {                           /* 0x0C0156 bne.b $c0194 */
        uint32_t x, y;

        wr32(m, a4 + 0x0AAu, a0);                        /* 0x0C0158 */
        d0 = 4u;                                         /* 0x0C015C moveq #$4,d0 */
        /* 0x0C015E..0x0C016A jsr $bfa46 (tbl, side 4, attr $6a) */
        h_BFA46(m, rd32(m, a4 + 0x09Cu), 4u, rd16(m, a4 + 0x06Au), &x, &y);
        d0 = set_word(d0, (uint16_t)x);                  /* 0x0C0170 move.w (a7)+,d0 */
        d1 = set_word(d1, (uint16_t)y);                  /* 0x0C0172 move.w (a7)+,d1 */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x0A0u))); /* 0x0C0176 */
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 + rd16(m, a4 + 0x0A4u))); /* 0x0C017A */
        wr16(m, a4 + 0x0BAu, (uint16_t)d0);              /* 0x0C017E */
        wr16(m, a4 + 0x0BEu, (uint16_t)d1);              /* 0x0C0182 */
        d1 = set_word(d1, (uint16_t)d0);                 /* 0x0C0186 move.w d0,d1 */
        d0 = swap32c(d0);                                 /* 0x0C0188 swap d0 */
        d0 = set_word(d0, (uint16_t)d1);                 /* 0x0C018A move.w d1,d0 */
        wr32(m, a4 + 0x83Eu, d0);                        /* 0x0C018C */
        wr32(m, a4 + 0x83Eu, d0);                        /* 0x0C0190 */
    }

    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2;
    r->d[3] = d3; r->d[4] = d4; r->d[5] = d5;
    r->a[0] = a0;
    r->a[7] = sp0 + 4u;                                  /* 0x0C0194 rts */
    return 0;
}

/* 0x0C2BC4 / 0x0C2BE6 `movea.l ([$72,a4],$4),a0 ; jmp (a0)`: a TAIL jump into
 * the per-frame task body the script record at *(A4+0x72) selects.  The record
 * data in this ROM holds the sibling task entries 0x0C2B0A and 0x0C2BFA, so
 * the jump either re-enters this very routine or continues in 0x0C2BFA, which
 * this file does not carry.  The capture never takes this path (every pair
 * ends in the 0x0C2BE8 tail), so no other target is guessed here: anything
 * that is not 0x0C2B0A is reported as undecompiled. */
int Ea_0C2B0A(const f3mem_t *m, f3regs_t *r);   /* the re-entry target below */

static int jump_script(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = rd32(m, rd32(m, r->a[4] + 0x0072u) + 4u);

    r->a[0] = a0;
    if (a0 == 0x000C2B0Au)          /* the record re-arms this same body */
        return Ea_0C2B0A(m, r);
    return -1;                      /* 0x0C2BFA and friends: not translated */
}

int Ea_0C2B0A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0;

    /* 0x0C2B0A tst.w $1bee(a5) ; 0x0C2B0E bne.b $c2b1e */
    if (rd16(m, r->a[5] + 0x1BEEu) != 0u)
        goto L_C2B1E;

    /* 0x0C2B10 tst.l $9c(a4) ; 0x0C2B14 ble.b $c2b24 */
    if ((int32_t)rd32(m, r->a[4] + 0x009Cu) <= 0)
        goto L_C2B24;

    /* 0x0C2B16 tst.w $828(a4) ; 0x0C2B1A bne.b $c2ad8 */
    if (rd16(m, r->a[4] + 0x0828u) != 0u)
        goto L_C2AD8;

    goto L_C2B24;                                      /* 0x0C2B1C bra.b */

L_C2B1E:
    wr16(m, r->a[4] + 0x082Au, 0x00B4u);               /* 0x0C2B1E move.w #$b4 */

L_C2B24:
    /* 0x0C2B24 move.w $ba(a4),$82c(a4) ; 0x0C2B2A move.w $be(a4),$82e(a4) */
    wr16(m, r->a[4] + 0x082Cu, rd16(m, r->a[4] + 0x00BAu));
    wr16(m, r->a[4] + 0x082Eu, rd16(m, r->a[4] + 0x00BEu));

    /* 0x0C2B30..0x0C2B42: 0BFA38, 0C1A1E, 0C18F2, 0C00A2 */
    push_long(m, r, 0x000C2B36u);
    Ea_0BFA38(m, r);
    push_long(m, r, 0x000C2B3Cu);
    Ea_0C1A1E(m, r);
    push_long(m, r, 0x000C2B42u);
    s_0C18F2(m, r);
    push_long(m, r, 0x000C2B48u);
    s_0C00A2(m, r);

L_C2B48:
    /* 0x0C2B48..0x0C2B60: 0C1A8C, 0C05A2, 0C03CC, 0BFA96, 0C0196 */
    push_long(m, r, 0x000C2B4Eu);
    Ea_0C1A8C(m, r);
    push_long(m, r, 0x000C2B54u);
    Ea_0C05A2(m, r);
    push_long(m, r, 0x000C2B5Au);
    Ea_0C03CC(m, r);
    push_long(m, r, 0x000C2B60u);
    Ea_0BFA96(m, r);
    push_long(m, r, 0x000C2B66u);
    s_0C0196(m, r);

    /* 0x0C2B66 tst.w $848(a4) ; 0x0C2B6A bne.b $c2b7e */
    if (rd16(m, r->a[4] + 0x0848u) == 0u) {
        /* 0x0C2B6C..0x0C2B78: 0C07D6, 0C177A, 0C0E92 */
        push_long(m, r, 0x000C2B72u);
        Ea_0C07D6(m, r);
        push_long(m, r, 0x000C2B78u);
        Ea_0C177A(m, r);
        push_long(m, r, 0x000C2B7Eu);
        Ea_0C0E92(m, r);
    }
    push_long(m, r, 0x000C2B84u);                      /* 0x0C2B7E jsr 0C205A */
    Ea_0C205A(m, r);

    /* 0x0C2B84 move.l ([$ae,a4],$c),d0 ; 0x0C2B8C andi.l #$800,d0 ; beq */
    d0 = rd32(m, rd32(m, r->a[4] + 0x00AEu) + 0x000Cu) & 0x00000800u;
    r->d[0] = d0;
    if (d0 == 0u)
        goto L_C2BA0;

    /* 0x0C2B94 move.l $52(a4),$56(a4) ; 0x0C2B9A move.w #$b4,$82a(a4) */
    wr32(m, r->a[4] + 0x0056u, rd32(m, r->a[4] + 0x0052u));
    wr16(m, r->a[4] + 0x082Au, 0x00B4u);

L_C2BA0:
    /* 0x0C2BA0 tst.w $1bee(a5) ; 0x0C2BA4 bne.b $c2be8 */
    if (rd16(m, r->a[5] + 0x1BEEu) != 0u)
        goto L_C2BE8;

    /* 0x0C2BA6 jsr $c216e ; 0x0C2BAC beq.b: the callee's flags come from its
     * final moveq #$0/#$ff,d2, so Z means D2 == 0 ("cannot walk"). */
    push_long(m, r, 0x000C2BACu);
    Ea_0C216E(m, r);
    if (r->d[2] == 0u)
        goto L_C2BC8;

    /* 0x0C2BAE jsr $c2216 ; 0x0C2BB4 clr.l $52(a4) ; 0x0C2BB8 bsr $c38f0 */
    push_long(m, r, 0x000C2BB4u);
    Ea_0C2216(m, r);
    wr32(m, r->a[4] + 0x0052u, 0u);
    push_long(m, r, 0x000C2BBCu);
    Ea_0C38F0(m, r);
    return jump_script(m, r);                          /* 0x0C2BBC/0x0C2BC4 */

L_C2BC8:
    /* 0x0C2BC8 jsr $c20d6 ; 0x0C2BCE beq.b $c2be8 */
    push_long(m, r, 0x000C2BCEu);
    s_0C20D6(m, r);
    if (r->d[2] == 0u)
        goto L_C2BE8;

    /* 0x0C2BD0 jsr $c2204 ; 0x0C2BD6 clr.l $52(a4) ; 0x0C2BDA bsr $c38f0 */
    push_long(m, r, 0x000C2BD6u);
    Ea_0C2204(m, r);
    wr32(m, r->a[4] + 0x0052u, 0u);
    push_long(m, r, 0x000C2BDEu);
    Ea_0C38F0(m, r);
    return jump_script(m, r);                          /* 0x0C2BDE/0x0C2BE6 */

L_C2BE8:
    /* 0x0C2BE8 jsr $c2416 ; 0x0C2BEE jsr $c2706 */
    push_long(m, r, 0x000C2BEEu);
    Ea_0C2416(m, r);
    push_long(m, r, 0x000C2BF4u);
    Ea_0C2706(m, r);
    /* 0x0C2BF4 jmp $c24d4.l: a tail call -- no return address is pushed here,
     * so the callee's rts pops our caller's return address instead. */
    if (Ea_0C24D4(m, r) != 0) return -1;
    return 0;

L_C2AD8:
    /* 0x0C2AD8 move.w #$258,$70(a4) */
    wr16(m, r->a[4] + 0x0070u, 0x0258u);
    /* 0x0C2ADE/0x0C2AE4 reload 0x82C/0x82E ; 0x0C2AEA subq.w #$4,$82e(a4) */
    wr16(m, r->a[4] + 0x082Cu, rd16(m, r->a[4] + 0x00BAu));
    wr16(m, r->a[4] + 0x082Eu, rd16(m, r->a[4] + 0x00BEu));
    wr16(m, r->a[4] + 0x082Eu,
         (uint16_t)(rd16(m, r->a[4] + 0x082Eu) - 4u));
    /* 0x0C2AEE..0x0C2B00: 0BFA38, 0C1A1E, 0C18F2, 0C1E20 ; 0x0C2B06 bra $c2b48 */
    push_long(m, r, 0x000C2AF4u);
    Ea_0BFA38(m, r);
    push_long(m, r, 0x000C2AFAu);
    Ea_0C1A1E(m, r);
    push_long(m, r, 0x000C2B00u);
    if (Ea_0C18F2(m, r) != 0) return -1;
    push_long(m, r, 0x000C2B06u);
    Ea_0C1E20(m, r);
    goto L_C2B48;
}
