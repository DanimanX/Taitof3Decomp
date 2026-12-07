/* ROM 0x0CDEAE: per-frame state gate of a scripted object. While the word at
 * obj+0x7E stays below the A5+0x1C04 limit the object takes the shared re-arm
 * path at 0xCDE96 (save obj+4, run the 0xCE028 state dispatcher, run the
 * 0xCD892 collision/effect step, restore obj+4 into obj+0x4A, re-arm state
 * 0x0CDEAE); once the limit is reached the state pointer at (A4) is cleared.
 *
 * The ROM routines below are separate entries; they are inlined here as static
 * helpers because they are not decompiled yet:
 *   0x0BD516 tile-occupancy bit test        0x0BD642 tile-id lookup
 *   0x0CD6EA packed sub-pixel offset setup  0x0CD73A four-way ground probe
 *   0x0CD892 collision record + effect list 0x0CE028 state dispatcher
 *   0x0CEA7A vertical sub-state             0x0CDE96 shared re-arm code
 * Calls carry no stack arguments: the return-address push/pop of every
 * jsr/bsr/rts pair is balanced, so only the register file and Work RAM show
 * the call. Paths that enter still-untranslated entries (0x0CE028 -> 0x0CEBD8
 * and -> 0x0CEA66 through 0x0CE834) return -1 ("path not decompiled").
 *
 * Branches into the dispatcher depend only on the object word at obj+4, and
 * the record/list writes only on A5-relative globals; the capture's a4 points
 * at ROM (0x14), so the obj-relative stores are dropped like the hardware
 * drops them. */
#include "ea_auto.h"

/* bftst (a0){d0:1} at 0x0BD538: the bit offset is the column in D0 (dynamic), counted from the MSB of (a0). */
#define EA_MAP_BIT(m, a0, col) (rd8((m), (a0) + ((uint32_t)(uint16_t)(col) >> 3)) & (0x80u >> ((uint16_t)(col) & 7u)))

/* 0x0BD516: D0.w = X, D1.w = Y screen pixel -> D0 = 0 if the map cell is
 * clear, 0xFFFF if it is solid; A0 = the cell's address. Out-of-map returns
 * D0 = 0. The coordinates are shifted to tile units first. */
static int ea_0BD516(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;

    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x0998u))); /* 0x0BD516 */
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)(uint16_t)r->d[0] >> 2));            /* 0x0BD51A asr.w #2 */
    if ((uint16_t)r->d[0] >= rd16(m, a5 + 0x099Cu)) {                                    /* 0x0BD51C cmp.w / 0x0BD520 bcc */
        r->d[0] = 0u;                                                                    /* 0x0BD542 moveq #0,d0 */
        return 0;
    }
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x099Au))); /* 0x0BD522 */
    r->d[1] = set_word(r->d[1], (uint16_t)((int16_t)(uint16_t)r->d[1] >> 1));            /* 0x0BD526 asr.w #1 */
    if ((uint16_t)r->d[1] >= rd16(m, a5 + 0x099Eu)) {                                    /* 0x0BD528 / 0x0BD52C */
        r->d[0] = 0u;
        return 0;
    }
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];                             /* 0x0BD52E ext.l d0 */
    a0 = rd32(m, a5 + 0x0994u);                                                          /* 0x0BD530 movea.l $994(a5),a0 */
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0 + (uint32_t)(uint16_t)r->d[1] * 2u);    /* 0x0BD534 adda.w (a0,d1.w*2),a0 */
    r->a[0] = a0;
    /* 0x0BD538 bftst (a0){0:1}: bit fields count from the MSB of the byte. */
    {
        int solid = (EA_MAP_BIT(m, a0, r->d[0])) != 0;                                           /* Z = !bit */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (solid ? 0xFFu : 0x00u);                     /* 0x0BD53C sne.b d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u)
                | (uint16_t)(int16_t)(int8_t)(r->d[0] & 0xFFu);                          /* 0x0BD53E ext.w d0 */
    }
    return (uint16_t)r->d[0] != 0u;
}

/* 0x0BD642: D0.w = X, D1.w = Y -> D0 = tile id of the map column under the
 * point, A0 = that column's entry. Off-map returns D0 = 0x7FFF, A0 = 0x0BD5AE.
 * D2 is saved and restored through the stack. */
static int ea_0BD642(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;

    push_word(m, r, (uint16_t)r->d[2]);                                                  /* 0x0BD642 move.w d2,-(a7) */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x0998u))); /* 0x0BD644 */
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)(uint16_t)r->d[0] >> 2));            /* 0x0BD648 */
    if ((uint16_t)r->d[0] >= rd16(m, a5 + 0x099Cu)) goto offmap;                         /* 0x0BD64A / 0x0BD64E */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x099Au)));  /* 0x0BD650 move.w d1,d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((int16_t)(uint16_t)r->d[2] >> 1));            /* 0x0BD656 asr.w #1 */
    if ((uint16_t)r->d[2] >= rd16(m, a5 + 0x099Eu)) goto offmap;                         /* 0x0BD658 / 0x0BD65C */
    a0 = rd32(m, a5 + 0x0988u);                                                          /* 0x0BD65E movea.l $988(a5),a0 */
    r->d[0] = set_word(r->d[0], rd16(m, a0 + (uint32_t)(uint16_t)r->d[0] * 2u));         /* 0x0BD662 move.w (a0,d0.w*2),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0]));                     /* 0x0BD666 neg.w d0 */
    a0 += (uint32_t)(int32_t)(int16_t)
          rd16(m, a0 + (uint32_t)(uint16_t)r->d[0] * 2u - 2u);                           /* 0x0BD668 adda.w -2(a0,d0.w*2),a0 */
    a0 -= 4u;                                                                            /* 0x0BD66C subq.w #4,a0 */
    a0 += 4u;                                                                            /* 0x0BD66E addq.w #4,a0 */
    while ((int16_t)(uint16_t)r->d[1] > (int16_t)rd16(m, a0))                            /* 0x0BD670 cmp.w (a0),d1 */
        a0 += 4u;                                                                        /* 0x0BD672 bgt 0x0BD66E */
    r->d[0] = set_word(r->d[0], rd16(m, a0));                                            /* 0x0BD674 move.w (a0)+,d0 */
    a0 += 2u;
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0);                                        /* 0x0BD676 adda.w (a0),a0 */
    r->a[0] = a0;
    r->d[2] = set_word(r->d[2], rd16(m, r->a[7]));                                        /* 0x0BD678 move.w (a7)+,d2 */
    r->a[7] += 2u;
    return 0;
offmap:
    r->d[0] = set_word(r->d[0], 0x7FFFu);                                                 /* 0x0BD67C move.w #$7fff,d0 */
    r->a[0] = 0x0BD5AEu;                                                                  /* 0x0BD680 movea.l #$bd5ae,a0 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[7]));
    r->a[7] += 2u;
    return 0;
}

/* 0x0CD6EA: rebuild the four packed 16.16 corner offsets at obj+0x24..+0x3C
 * from the tile map entry at obj+0x44, shifted by the object's X/Y. */
static void ea_0CD6EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = rd32(m, a4 + 0x0044u);                 /* 0x0CD6EA movea.l $44(a4),a0 */
    uint32_t d1;

    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x000Cu));  /* 0x0CD6EE move.w $c(a4),d0 */
    r->d[2] = set_word(r->d[2], rd16(m, a4 + 0x0010u));  /* 0x0CD6F2 move.w $10(a4),d2 */

    d1 = rd32(m, a0 + 0x0008u);                          /* 0x0CD6F6 move.l $8(a0),d1 */
    if (d1 != 0u) {                                      /* 0x0CD6FA beq 0x0CD704 */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 + (uint16_t)r->d[0]); /* 0x0CD6FC add.w d0,d1 */
        d1 = (d1 << 16) | (d1 >> 16);                    /* 0x0CD6FE swap d1 */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 + (uint16_t)r->d[0]); /* 0x0CD700 add.w d0,d1 */
        d1 = (d1 << 16) | (d1 >> 16);                    /* 0x0CD702 swap d1 */
    }
    r->d[1] = d1;
    wr32(m, a4 + 0x0024u, d1);                           /* 0x0CD704 move.l d1,$24(a4) */

    d1 = rd32(m, a0 + 0x000Cu);                          /* 0x0CD708 */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 + (uint16_t)r->d[2]);     /* 0x0CD70C add.w d2,d1 */
    d1 = (d1 << 16) | (d1 >> 16);                        /* 0x0CD70E */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 + (uint16_t)r->d[2]);     /* 0x0CD710 */
    d1 = (d1 << 16) | (d1 >> 16);                        /* 0x0CD712 */
    r->d[1] = d1;
    wr32(m, a4 + 0x002Cu, d1);                           /* 0x0CD714 move.l d1,$2c(a4) */

    d1 = rd32(m, a0 + 0x0010u);                          /* 0x0CD718 */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 + (uint16_t)r->d[0]);     /* 0x0CD71C add.w d0,d1 */
    d1 = (d1 << 16) | (d1 >> 16);                        /* 0x0CD71E */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 + (uint16_t)r->d[0]);     /* 0x0CD720 */
    d1 = (d1 << 16) | (d1 >> 16);                        /* 0x0CD722 */
    r->d[1] = d1;
    wr32(m, a4 + 0x0034u, d1);                           /* 0x0CD724 move.l d1,$34(a4) */

    d1 = rd32(m, a0 + 0x0014u);                          /* 0x0CD728 */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 + (uint16_t)r->d[2]);     /* 0x0CD72C add.w d2,d1 */
    d1 = (d1 << 16) | (d1 >> 16);                        /* 0x0CD72E */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 + (uint16_t)r->d[2]);     /* 0x0CD730 */
    d1 = (d1 << 16) | (d1 >> 16);                        /* 0x0CD732 */
    r->d[1] = d1;
    wr32(m, a4 + 0x003Cu, d1);                           /* 0x0CD734 move.l d1,$3c(a4) */
    /* 0x0CD738 rts */
}

/* 0x0CD73A: four ground probes (left/right of the two body columns). Each
 * probe sets the side flag at obj+0x28/0x2A/0x38/0x3A to -1 when the cell is
 * solid, and falls back to a tile-id lookup that rewrites the probed corner. */
static int ea_0CD73A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    if (rd16(m, a4 + 0x004Au) == 0u                            /* 0x0CD73A tst.w $4a(a4) */
        && rd16(m, a4 + 0x0004u) == 0u)                        /* 0x0CD742 tst.w $4(a4) ; beq 0x0CD890 */
        return 0;

    ea_0CD6EA(m, r);                                           /* 0x0CD74A bsr.b $cd6ea */

    if (rd32(m, a4 + 0x0024u) != 0u) {                         /* 0x0CD74C tst.l $24(a4) ; beq 0x0CD7A0 */
        r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x002Cu));   /* 0x0CD754 */
        r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x0024u) - 1u)); /* 0x0CD758 subq.w #1,d0 */
        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 1u));     /* 0x0CD75E subq.w #1,d1 */
        ea_0BD516(m, r);                                       /* 0x0CD760 */
        if (r->d[0] != 0u) {                                   /* 0x0CD766 beq 0x0CD770 */
            wr16(m, a4 + 0x0028u, 0xFFFFu);                    /* 0x0CD768 */
            goto l7a0;
        }
        wr16(m, a4 + 0x0028u, 0u);                             /* 0x0CD770 clr.w $28(a4) */
        r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x002Cu));   /* 0x0CD774 */
        r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x0024u) - 1u)); /* 0x0CD778 */
        ea_0BD516(m, r);                                       /* 0x0CD77E */
        if (r->d[0] == 0u) goto l7a0;                          /* 0x0CD784 beq 0x0CD7A0 */
        r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x002Cu));   /* 0x0CD786 */
        r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x0024u) - 1u)); /* 0x0CD78A */
        if (ea_0BD642(m, r) < 0) return -1;                    /* 0x0CD790 */
        wr16(m, a4 + 0x0024u, rd16(m, r->a[0]));               /* 0x0CD796 */
        wr16(m, a4 + 0x0028u, rd16(m, r->a[0] + 4u));          /* 0x0CD79A */
    }
l7a0:
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x003Cu));       /* 0x0CD7A0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x0034u) - 1u));     /* 0x0CD7A4 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 1u));         /* 0x0CD7AA */
    ea_0BD516(m, r);                                           /* 0x0CD7AC */
    if (r->d[0] != 0u) {                                       /* 0x0CD7B2 beq 0x0CD7BC */
        wr16(m, a4 + 0x0038u, 0xFFFFu);                        /* 0x0CD7B4 */
        goto l7ec;
    }
    wr16(m, a4 + 0x0038u, 0u);                                 /* 0x0CD7BC clr.w $38(a4) */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x003Cu));       /* 0x0CD7C0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x0034u) - 1u));     /* 0x0CD7C4 */
    ea_0BD516(m, r);                                           /* 0x0CD7CA */
    if (r->d[0] == 0u) goto l7ec;                              /* 0x0CD7D0 beq 0x0CD7EC */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x003Cu));       /* 0x0CD7D2 */
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x0034u) - 1u));     /* 0x0CD7D6 */
    if (ea_0BD642(m, r) < 0) return -1;                        /* 0x0CD7DC */
    wr16(m, a4 + 0x0034u, rd16(m, r->a[0]));                   /* 0x0CD7E2 */
    wr16(m, a4 + 0x0038u, rd16(m, r->a[0] + 4u));              /* 0x0CD7E6 */
l7ec:
    if (rd32(m, a4 + 0x0024u) != 0u) {                         /* 0x0CD7EC tst.l $24(a4) ; beq 0x0CD842 */
        r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x002Cu));   /* 0x0CD7F4 */
        r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x0026u) + 1u)); /* 0x0CD7F8 addq.w #1,d0 */
        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 1u));     /* 0x0CD7FE */
        ea_0BD516(m, r);                                       /* 0x0CD800 */
        if (r->d[0] != 0u) {                                   /* 0x0CD806 beq 0x0CD810 */
            wr16(m, a4 + 0x002Au, 0xFFFFu);                    /* 0x0CD808 */
            goto l842;
        }
        wr16(m, a4 + 0x002Au, 0u);                             /* 0x0CD810 clr.w $2a(a4) */
        r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x002Cu));   /* 0x0CD814 */
        r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x0026u) + 1u)); /* 0x0CD818 */
        ea_0BD516(m, r);                                       /* 0x0CD81E */
        if (r->d[0] == 0u) goto l842;                          /* 0x0CD824 beq 0x0CD842 */
        r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x002Cu));   /* 0x0CD826 */
        r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x0026u) + 1u)); /* 0x0CD82A */
        if (ea_0BD642(m, r) < 0) return -1;                    /* 0x0CD830 */
        wr16(m, a4 + 0x0026u, rd16(m, r->a[0] + 2u));          /* 0x0CD836 */
        wr16(m, a4 + 0x002Au, rd16(m, r->a[0] + 6u));          /* 0x0CD83C */
    }
l842:
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x003Cu));       /* 0x0CD842 */
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x0036u) + 1u));     /* 0x0CD846 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 1u));         /* 0x0CD84C */
    ea_0BD516(m, r);                                           /* 0x0CD84E */
    if (r->d[0] != 0u) {                                       /* 0x0CD854 beq 0x0CD85E */
        wr16(m, a4 + 0x003Au, 0xFFFFu);                        /* 0x0CD856 */
        return 0;                                              /* 0x0CD85C bra 0x0CD890 (rts) */
    }
    wr16(m, a4 + 0x003Au, 0u);                                 /* 0x0CD85E clr.w $3a(a4) */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x003Cu));       /* 0x0CD862 */
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x0036u) + 1u));     /* 0x0CD866 */
    ea_0BD516(m, r);                                           /* 0x0CD86C */
    if (r->d[0] == 0u) return 0;                               /* 0x0CD872 beq 0x0CD890 (rts) */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x003Cu));       /* 0x0CD874 */
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x0036u) + 1u));     /* 0x0CD878 */
    if (ea_0BD642(m, r) < 0) return -1;                        /* 0x0CD87E */
    wr16(m, a4 + 0x0036u, rd16(m, r->a[0] + 2u));              /* 0x0CD884 */
    wr16(m, a4 + 0x003Au, rd16(m, r->a[0] + 6u));              /* 0x0CD88A */
    return 0;                                                  /* 0x0CD890 rts */
}

/* The 0x0CD892 block reaches the object map through ([$44,a4],od): the long at
 * obj+0x44 is a pointer, od is added to it, then the operand is read there. */
static uint32_t ea_map_ptr(const f3mem_t *m, uint32_t a4, int16_t od)
{
    return rd32(m, a4 + 0x0044u) + (uint32_t)(int32_t)od;
}

/* 0x0CD892: screen-space collision report. Converts the object position to
 * screen pixels, appends an 18-byte record to the A5+0x1D14 list (and a second
 * one to the A5+0x1D04 effect list) while the counters are up. */
static int ea_0CD892(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a0;

    if (ea_0CD73A(m, r) < 0) return -1;                                          /* 0x0CD892 bsr.w $cd73a */

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x000Cu));                          /* 0x0CD896 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x0010u));                          /* 0x0CD89A */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x1BC4u))); /* 0x0CD89E sub.w */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x1BC6u))); /* 0x0CD8A2 sub.w */
    if ((int16_t)(uint16_t)r->d[0] >= 0x0140) return 0;                         /* 0x0CD8A6 cmpi.w #$140 ; 0x0CD8AA bge 0x0CD952 */
    if ((int16_t)(uint16_t)r->d[1] >= 0x00E8) return 0;                         /* 0x0CD8AE cmpi.w #$e8 ; 0x0CD8B2 bge 0x0CD952 */

    r->a[1] = rd32(m, ea_map_ptr(m, a4, 4));                                     /* 0x0CD8B6 movea.l ([$44,a4],$4),a1 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[1] + 2u));                          /* 0x0CD8BE */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 1u));             /* 0x0CD8C2 addq.w #1,d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] << 4));             /* 0x0CD8C4 lsl.w #4,d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[0])); /* 0x0CD8C6 add.w d0,d2 */
    if ((int16_t)(uint16_t)r->d[2] <= 0) return 0;                              /* 0x0CD8C8 ble.w 0x0CD952 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[1]));                               /* 0x0CD8CC move.w (a1),d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 1u));             /* 0x0CD8CE */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] << 4));             /* 0x0CD8D0 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[1])); /* 0x0CD8D2 add.w d1,d2 */
    if ((int16_t)(uint16_t)r->d[2] <= 0) return 0;                              /* 0x0CD8D4 ble.b 0x0CD952 */

    if (rd16(m, a5 + 0x1CFAu) != 0u) {                                          /* 0x0CD8D6 tst.w $1cfa(a5) ; 0x0CD8DA beq 0x0CD902 */
        a0 = rd32(m, a5 + 0x1D14u);                                             /* 0x0CD8DC movea.l $1d14(a5),a0 */
        a0 -= 2u; wr16(m, a0, 0u);                                              /* 0x0CD8E0 */
        a0 -= 2u; wr16(m, a0, 0u);                                              /* 0x0CD8E4 */
        a0 -= 2u; wr16(m, a0, rd16(m, a4 + 0x004Cu));                           /* 0x0CD8E8 */
        a0 -= 2u; wr16(m, a0, (uint16_t)r->d[1]);                               /* 0x0CD8EC */
        a0 -= 2u; wr16(m, a0, (uint16_t)r->d[0]);                               /* 0x0CD8EE */
        a0 -= 2u; wr16(m, a0, 0u);                                              /* 0x0CD8F0 */
        a0 -= 2u; wr16(m, a0, 0u);                                              /* 0x0CD8F4 */
        a0 -= 4u; wr32(m, a0, r->a[1]);                                         /* 0x0CD8F8 move.l a1,-(a0) */
        wr16(m, a5 + 0x1CFAu, (uint16_t)(rd16(m, a5 + 0x1CFAu) - 1u));          /* 0x0CD8FA subq.w #1 */
        wr32(m, a5 + 0x1D14u, a0);                                              /* 0x0CD8FE move.l a0,$1d14(a5) */
        r->a[0] = a0;
    }

    r->d[2] = rd32(m, ea_map_ptr(m, a4, -4));                                    /* 0x0CD902 move.l ([$44,a4],$fffc),d2 */
    if ((int32_t)r->d[2] <= 0) return 0;                                         /* 0x0CD90A ble.b 0x0CD952 */

    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, ea_map_ptr(m, a4, -8))));  /* 0x0CD90C */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + rd16(m, ea_map_ptr(m, a4, -6))));  /* 0x0CD914 */
    r->d[3] = set_word(r->d[3], rd16(m, a5 - 0x6104u));                          /* 0x0CD91C move.w -$6104(a5),d3 */
    r->d[3] = set_word(r->d[3], rd16(m, 0x0CD954u + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[3])); /* 0x0CD920 move.w $cd954(pc,d3.w),d3 */
    if (rd16(m, a5 + 0x1CF2u) == 0u) return 0;                                  /* 0x0CD928 tst.w ; 0x0CD92C beq 0x0CD952 */
    a0 = rd32(m, a5 + 0x1D04u);                                                 /* 0x0CD92E */
    a0 -= 2u; wr16(m, a0, 0u);                                                  /* 0x0CD932 */
    a0 -= 2u; wr16(m, a0, 0u);                                                   /* 0x0CD936 */
    a0 -= 2u; wr16(m, a0, (uint16_t)r->d[3]);                                   /* 0x0CD93A */
    a0 -= 2u; wr16(m, a0, (uint16_t)r->d[1]);                                   /* 0x0CD93C */
    a0 -= 2u; wr16(m, a0, (uint16_t)r->d[0]);                                   /* 0x0CD93E */
    a0 -= 2u; wr16(m, a0, 0u);                                                  /* 0x0CD940 */
    a0 -= 2u; wr16(m, a0, 0u);                                                  /* 0x0CD944 */
    a0 -= 4u; wr32(m, a0, r->d[2]);                                             /* 0x0CD948 move.l d2,-(a0) */
    wr16(m, a5 + 0x1CF2u, (uint16_t)(rd16(m, a5 + 0x1CF2u) - 1u));              /* 0x0CD94A subq.w #1 */
    wr32(m, a5 + 0x1D04u, a0);                                                  /* 0x0CD94E */
    r->a[0] = a0;
    return 0;                                                                   /* 0x0CD952 rts */
}

/* 0x0CE028: dispatch on the state word at obj+4: 0 falls to 0x0CEBD8 (not
 * translated), negative reaches the vertical sub-state 0x0CEA7A, positive
 * runs 0x0CEA66 (0x0CE834 + 0x0CEA7A, not translated). */
static int ea_0CE028(const f3mem_t *m, f3regs_t *r);

/* 0x0CEA7A: vertical sub-state. Moves the object along Y by the pending
 * velocity, probes the tile under it, and re-arms a direction flag when the
 * object leaves the A5+0x1BCA band. */
static int ea_0CEA7A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    if (rd16(m, a4 + 0x0004u) == 0u) goto adc;                    /* 0x0CEA7A tst.w $4(a4) ; 0x0CEA7E beq 0x0CEADC */

    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x0022u) + rd16(m, a4 + 0x001Eu))); /* 0x0CEA82 */
    wr16(m, a4 + 0x0022u, 0u);                                    /* 0x0CEA8A clr.w $22(a4) */
    wr16(m, a4 + 0x001Au, (uint16_t)r->d[0]);                     /* 0x0CEA8E move.w d0,$1a(a4) */
    if ((r->d[0] & 0x8000u) == 0u) {                              /* 0x0CEA92 bmi 0x0CEAAE */
        r->d[1] = 0x0000003Au;                                    /* 0x0CEA94 moveq #$3a,d1 */
        r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x000Cu));       /* 0x0CEA96 */
        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + rd16(m, a4 + 0x0010u))); /* 0x0CEA9A */
        ea_0BD516(m, r);                                          /* 0x0CEA9E */
        if (r->d[0] == 0u) goto ac8;                              /* 0x0CEAA4 beq 0x0CEAC8 */
        wr16(m, a4 + 0x000Au, 0xFFFFu);                           /* 0x0CEAA6 */
        goto adc;                                                 /* 0x0CEAAC bra 0x0CEADC */
    }
    r->d[1] = 0x00000007u;                                        /* 0x0CEAAE moveq #$7,d1 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x000Cu));           /* 0x0CEAB0 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + rd16(m, a4 + 0x0010u))); /* 0x0CEAB4 */
    ea_0BD516(m, r);                                              /* 0x0CEAB8 */
    if (r->d[0] == 0u) goto ac8;                                  /* 0x0CEABE beq 0x0CEAC8 */
    wr16(m, a4 + 0x000Au, 1u);                                    /* 0x0CEAC0 */
    goto adc;                                                     /* 0x0CEAC6 bra 0x0CEADC */
ac8:
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0010u));           /* 0x0CEAC8 */
    if ((uint16_t)r->d[0] == rd16(m, a4 + 0x0016u)) goto adc;     /* 0x0CEACC cmp.w $16(a4),d0 ; 0x0CEAD0 beq */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x001Au));           /* 0x0CEAD2 */
    wr16(m, a4 + 0x0010u, (uint16_t)(rd16(m, a4 + 0x0010u) + (uint16_t)r->d[0])); /* 0x0CEAD6 add.w d0,$10(a4) */
    return 0;                                                     /* 0x0CEADA rts */
adc:
    wr16(m, a4 + 0x001Eu, 0u);                                    /* 0x0CEADC clr.w $1e(a4) */
    wr16(m, a4 + 0x001Au, 0u);                                    /* 0x0CEAE0 clr.w $1a(a4) */
    wr16(m, a4 + 0x0004u, 0u);                                    /* 0x0CEAE4 clr.w $4(a4) */
    wr16(m, a4 + 0x0006u, 0x0080u);                               /* 0x0CEAE8 move.w #$80,$6(a4) */
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x0010u) - rd16(m, a5 + 0x1BCAu))); /* 0x0CEAEE */
    /* 0x0CEAF6 cmp2.w $ceb12(pc),d0 is the signed "inside [-1,0]" test below. */
    {
        int16_t lo = (int16_t)rd16(m, 0x0CEB14u);                 /* the pair sits at 0xCEB14/0xCEB16: {0, 168} */
        int16_t hi = (int16_t)rd16(m, 0x0CEB16u);
        int16_t v = (int16_t)(uint16_t)r->d[0];
        if (v >= lo && v <= hi) return 0;                         /* 0x0CEAFC bcc 0x0CEB10 (rts) */
    }
    wr16(m, a4 + 0x000Au, 1u);                                    /* 0x0CEAFE move.w #$1,$a(a4) */
    if ((int16_t)(uint16_t)r->d[0] < (int16_t)rd16(m, 0x0CEB14u))
        return 0;                                                 /* 0x0CEB08 blt 0x0CEB10 (rts) */
    wr16(m, a4 + 0x000Au, 0xFFFFu);                               /* 0x0CEB0A move.w #$ffff,$a(a4) */
    return 0;                                                     /* 0x0CEB10 rts */
}

static int ea_0CE028(const f3mem_t *m, f3regs_t *r)
{
    uint16_t w = rd16(m, r->a[4] + 0x0004u);                      /* 0x0CE028 tst.w $4(a4) */

    if (w == 0u) return -1;                                       /* 0x0CE02C beq.w $cebd8 (untranslated) */
    if ((w & 0x8000u) != 0u) return ea_0CEA7A(m, r);              /* 0x0CE030 bmi.w $cea7a */
    return -1;                                                    /* 0x0CE034 bra.w $cea66 (untranslated) */
}

/* 0x0CDE96: shared re-arm code. Save obj+4 across the dispatcher and the
 * collision step, put it back at obj+0x4A, and re-arm state 0x0CDEAE. */
static int ea_0CDE96(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t saved;

    push_word(m, r, rd16(m, a4 + 0x0004u));                       /* 0x0CDE96 move.w $4(a4),-(a7) */
    if (ea_0CE028(m, r) < 0) return -1;                           /* 0x0CDE9A bsr.w $ce028 */
    if (ea_0CD892(m, r) < 0) return -1;                           /* 0x0CDE9E bsr.w $cd892 */
    saved = rd16(m, r->a[7]);                                     /* 0x0CDEA2 move.w (a7)+,$4a(a4) */
    r->a[7] += 2u;
    wr16(m, a4 + 0x004Au, saved);
    wr32(m, a4, 0x0CDEAEu);                                       /* 0x0CDEA6 move.l #$cdeae,(a4) */
    return 0;                                                     /* 0x0CDEAC rts */
}

int Ea_0CDEAE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x007Eu));           /* 0x0CDEAE move.w $7e(a4),d0 */
    if ((uint16_t)r->d[0] < rd16(m, a5 + 0x1C04u)) {              /* 0x0CDEB2 cmp.w $1c04(a5),d0 ; 0x0CDEB6 bcs 0x0CDEBC */
        int rc = ea_0CDE96(m, r);                                 /* 0x0CDEBC bra.b $cde96 */
        if (rc < 0) return rc;
    } else {
        wr32(m, a4, 0u);                                          /* 0x0CDEB8 clr.l (a4) */
    }
    r->a[7] += 4u;                                                /* the rts at 0x0CDEBA / 0x0CDEAC */
    return 0;
}
