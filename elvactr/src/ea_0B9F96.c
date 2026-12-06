/* ROM 0x0B9F96: one tick of an object task. It only does `jmp 0x3A9A.w`: the
 * shared kernel dispatcher reloads A0 from the task record's own state chain
 * (+0x10 -> +0x14 -> +0x18, one indirect jump per step) and lands on the body
 * 0x3AAC. That body refreshes the object's visible box, widens the screen
 * bounds at A5-0x60DE by half the box, drops the object when the box is
 * outside them (CMP2), otherwise queues one sprite record out of the 8-slot
 * pool at A5+0x1CF0 / A5+0x1D00, calls 0x4856 to push the box into the object
 * and finally re-arms the task at 0x3A7A. */
#include "ea_auto.h"

/* ROM 0x4856: copy the box and position fields of the task at A4 into the
 * object (4,A4) and flag it (+0x13 = 1). D0/D1 end as the screened
 * coordinates, A0 as the object; a null object returns at once (0x48F4). */
static void ea_4856(const f3mem_t *m, f3regs_t *r, uint32_t a4,
                    uint32_t *pd0, uint32_t *pd1, uint32_t *pa0)
{
    uint32_t d0 = *pd0, d1 = *pd1, a0 = *pa0;
    uint16_t w;

    d0 = rd32(m, a4 + 0x04u);                                   /* 0x4856 */
    if (d0 != 0u) {                                             /* 0x485A */
        a0 = d0;                                                /* 0x485E */
        if (rd16(m, a4 + 0xACu) == 0u) {                        /* 0x4860 */
            wr16(m, a4 + 0xA8u, rd16(m, a4 + 0x86u));           /* 0x4866 */
            d0 = set_word(d0, rd16(m, a4 + 0x70u));             /* 0x486C */
            d1 = set_word(d1, rd16(m, a4 + 0x7Au));             /* 0x4870 */
        } else {
            wr16(m, a4 + 0xA8u, rd16(m, a4 + 0x88u));           /* 0x4876 */
            d0 = set_word(d0, rd16(m, a4 + 0x72u));             /* 0x487C */
            d1 = set_word(d1, rd16(m, a4 + 0x7Cu));             /* 0x4880 */
        }
        wr16(m, a0 + 0x00u, (uint16_t)d0);                      /* 0x4884 */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x76u))); /* 0x4886 */
        wr16(m, a0 + 0x02u, (uint16_t)d0);                      /* 0x488A */
        d0 = set_word(d0, rd16(m, a4 + 0x74u));                 /* 0x488E */
        wr16(m, a0 + 0x04u, (uint16_t)d0);                      /* 0x4892 */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x78u))); /* 0x4896 */
        wr16(m, a0 + 0x06u, (uint16_t)d0);                      /* 0x489A */
        wr16(m, a0 + 0x08u, (uint16_t)d1);                      /* 0x489E */
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 + rd16(m, a4 + 0x80u))); /* 0x48A2 */
        wr16(m, a0 + 0x0Au, (uint16_t)d1);                      /* 0x48A6 */
        d0 = set_word(d0, rd16(m, a4 + 0x7Eu));                 /* 0x48AA */
        wr16(m, a0 + 0x0Cu, (uint16_t)d0);                      /* 0x48AE */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x82u))); /* 0x48B2 */
        wr16(m, a0 + 0x0Eu, (uint16_t)d0);                      /* 0x48B6 */
        wr16(m, a4 + 0xAAu, rd16(m, a4 + 0x8Au));               /* 0x48BA */

        /* 0x48C0: shift the whole box by the task's position + speed */
        d0 = set_word(d0, rd16(m, a4 + 0x46u));                 /* 0x48C0 */
        d1 = set_word(d1, rd16(m, a4 + 0x4Au));                 /* 0x48C4 */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x52u))); /* 0x48C8 */
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 + rd16(m, a4 + 0x54u))); /* 0x48CC */
        w = (uint16_t)d0;
        wr16(m, a0 + 0x00u, (uint16_t)(rd16(m, a0 + 0x00u) + w)); /* 0x48D0 */
        wr16(m, a0 + 0x02u, (uint16_t)(rd16(m, a0 + 0x02u) + w)); /* 0x48D2 */
        w = (uint16_t)d1;
        wr16(m, a0 + 0x04u, (uint16_t)(rd16(m, a0 + 0x04u) + w)); /* 0x48D6 */
        wr16(m, a0 + 0x06u, (uint16_t)(rd16(m, a0 + 0x06u) + w)); /* 0x48DA */
        w = (uint16_t)d0;
        wr16(m, a0 + 0x08u, (uint16_t)(rd16(m, a0 + 0x08u) + w)); /* 0x48DE */
        wr16(m, a0 + 0x0Au, (uint16_t)(rd16(m, a0 + 0x0Au) + w)); /* 0x48E2 */
        w = (uint16_t)d1;
        wr16(m, a0 + 0x0Cu, (uint16_t)(rd16(m, a0 + 0x0Cu) + w)); /* 0x48E6 */
        wr16(m, a0 + 0x0Eu, (uint16_t)(rd16(m, a0 + 0x0Eu) + w)); /* 0x48EA */
        wr8(m, a0 + 0x13u, 1u);                                 /* 0x48EE */
    }
    r->a[7] += 4u;                                              /* 0x48F4 rts */
    *pd0 = d0;
    *pd1 = d1;
    *pa0 = a0;
}

/* cmp2.w <ea>,Dn ; bcs: the value is only inside the signed {lo.w,hi.w}
 * bounds table at addr. */
static int ea_in_box(const f3mem_t *m, uint32_t addr, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, addr), hi = (int16_t)rd16(m, addr + 2u);
    return (int16_t)v >= lo && (int16_t)v <= hi;
}

int Ea_0B9F96(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t a0, a1 = r->a[1], a2 = r->a[2];
    uint16_t w;

    /* 0x0B9F96: jmp 0x3A9A.w. 0x3A9A/0x3AA0/0x3AA6 reload A0 from the task's
     * state chain at +0x10 / +0x14 / +0x18 and jump through it; 0x0B9F9A is
     * the ROM's own alias for 0x3AA0 (jmp 0x3AA0.l). */
    a0 = 0x00003A9Au;
    for (unsigned i = 0; i < 8u; i++) {
        if (a0 == 0x00003A9Au) {
            a0 = rd32(m, a4 + 0x10u);
        } else if (a0 == 0x00003AA0u || a0 == 0x000B9F9Au) {
            a0 = rd32(m, a4 + 0x14u);
        } else if (a0 == 0x00003AA6u) {
            a0 = rd32(m, a4 + 0x18u);
        } else {
            break;
        }
    }

    if (a0 == 0x000B9FA6u) {
        /* 0x0B9FA6: move.l (4,A4),D0 ; beq ; movea.l D0,A0 ; move.b #1,(0x12,A0) */
        d0 = rd32(m, a4 + 0x04u);
        if (d0 != 0u) {
            a0 = d0;
            wr8(m, d0 + 0x12u, 1u);
        }
    } else if (a0 != 0x00003AACu) {
        return -1;                          /* state body not translated here */
    }

    /* 0x3AAC: clear +0xAE, and skip the whole body while +0xB2 is set */
    wr16(m, a4 + 0xAEu, 0u);
    if (rd16(m, a4 + 0xB2u) != 0u)
        goto tail;                                          /* 0x3AB4 -> 0x3B92 */

    /* 0x3ABE: the box for the left/right facing (+0xAC), height from +0x74 */
    w = (rd16(m, a4 + 0xACu) == 0u) ? rd16(m, a4 + 0x70u) : rd16(m, a4 + 0x72u);
    d0 = set_word(d0, w);
    wr16(m, a4 + 0x98u, w);                                 /* 0x3AC8 */
    w = (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x76u));
    d0 = set_word(d0, w);
    wr16(m, a4 + 0x9Au, w);                                 /* 0x3AD0 */
    w = rd16(m, a4 + 0x74u);
    d0 = set_word(d0, w);
    wr16(m, a4 + 0x9Eu, w);                                 /* 0x3AD8 */
    w = (uint16_t)(w - rd16(m, a4 + 0x78u));
    d0 = set_word(d0, w);
    wr16(m, a4 + 0x9Cu, w);                                 /* 0x3AE0 */

    /* 0x3AE4: position + speed, made relative to the camera at A5+0x1BC4 */
    d0 = set_word(d0, rd16(m, a4 + 0x46u));
    d1 = set_word(d1, rd16(m, a4 + 0x4Au));
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x52u)));
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + rd16(m, a4 + 0x54u)));
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BC4u)));
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x1BC6u)));

    /* 0x3AFC: the +0x08 record holds the box size in 16 px cells */
    a1 = rd32(m, a4 + 0x08u);
    d3 = set_word(d3, rd16(m, a1 + 0x00u));                 /* 0x3B00 */
    d2 = set_word(d2, rd16(m, a1 + 0x02u));                 /* 0x3B02 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 + 1u));       /* 0x3B06 */
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 + 1u));       /* 0x3B08 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 << 4));       /* 0x3B0A */
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 << 4));       /* 0x3B0C */

    /* 0x3B0E: build the CMP2 bounds table: x bounds at A5-0x60DE, then y */
    wr32(m, a5 - 0x60DEu, 0x00000140u);
    wr32(m, a5 - 0x60DAu, 0x000000E8u);
    wr16(m, a5 - 0x60DEu, (uint16_t)(rd16(m, a5 - 0x60DEu) - (uint16_t)d2));
    wr16(m, a5 - 0x60DAu, (uint16_t)(rd16(m, a5 - 0x60DAu) - (uint16_t)d3));
    wr16(m, a5 - 0x60DCu, (uint16_t)(rd16(m, a5 - 0x60DCu) + (uint16_t)d2));
    wr16(m, a5 - 0x60D8u, (uint16_t)(rd16(m, a5 - 0x60D8u) + (uint16_t)d3));

    /* 0x3B2E / 0x3B38: cmp2.w on x, then on y; bcs leaves the box off-screen */
    if (!ea_in_box(m, a5 - 0x60DEu, (uint16_t)d0) ||
        !ea_in_box(m, a5 - 0x60DAu, (uint16_t)d1))
        goto call4856;                                      /* 0x3B8C */

    /* 0x3B42: halve the box, then centre it on the object */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 + 1u));
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 + 1u));
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 >> 1));
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - (uint16_t)d2));
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - (uint16_t)d3));

    /* 0x3B4C: sprite slot 0..7 from +0x4E; take one record off its pool */
    d2 = set_word(d2, (uint16_t)(rd16(m, a4 + 0x4Eu) & 7u));
    a2 = a5 + 0x1CF0u + ((uint32_t)(uint16_t)d2 << 1);      /* 0x3B54/0x3B58 */
    if (rd16(m, a2) == 0u)                                  /* 0x3B5C */
        goto call4856;
    wr16(m, a2, (uint16_t)(rd16(m, a2) - 1u));              /* 0x3B60 */
    a2 = a5 + 0x1D00u + ((uint32_t)(uint16_t)d2 << 2);      /* 0x3B62/0x3B66 */
    d2 = a2;                                                /* 0x3B6A */
    a2 = rd32(m, a2);                                       /* 0x3B6C */
    wr16(m, a2 - 2u,  rd16(m, a4 + 0xCEu));                 /* 0x3B6E */
    wr16(m, a2 - 4u,  rd16(m, a4 + 0xACu));                 /* 0x3B72 */
    wr16(m, a2 - 6u,  rd16(m, a4 + 0x96u));                 /* 0x3B76 */
    wr16(m, a2 - 8u,  (uint16_t)d1);                        /* 0x3B7A */
    wr16(m, a2 - 10u, (uint16_t)d0);                        /* 0x3B7C */
    wr16(m, a2 - 12u, rd16(m, a4 + 0xD0u));                 /* 0x3B7E */
    wr16(m, a2 - 14u, rd16(m, a4 + 0x84u));                 /* 0x3B82 */
    wr32(m, a2 - 18u, a1);                                  /* 0x3B86 */
    a2 -= 18u;                              /* 0x3B6E..0x3B86 all -(A2) */
    wr32(m, d2, a2);                                        /* 0x3B88 move.l A2,(D2) */

call4856:
    /* 0x3B8C: jsr 0x4856 (its rts at 0x48F4 pops the return address 0x3B92) */
    push_long(m, r, 0x00003B92u);
    ea_4856(m, r, a4, &d0, &d1, &a0);

tail:
    /* 0x3A72: lea 0x3A7A(PC),A6 ; move.l A6,(A4) ; rts */
    r->a[6] = 0x00003A7Au;
    wr32(m, a4, r->a[6]);

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[7] = sp + 4u;                                      /* the rts pops the PC */
    return 0;
}
