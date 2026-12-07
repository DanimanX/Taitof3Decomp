/* ROM 0x0CDED2: tick of the object at A4 that waits for its countdown at
 * A4+0x7E to reach the limit at A5+0x1C04. While the countdown is still below
 * the limit the A5+0x1BE4 gate decides: set retires the object (clr.l (a4)),
 * clear runs the shared re-arm block at 0x0CDEBE, which saves A4+0x04, calls
 * 0x0CE004 (that one probes contacts through 0x0CD892 and re-arms state
 * 0x0CE018), restores the saved word to A4+0x4A and re-arms this entry.
 * Reaching the limit retires the object immediately.
 *
 *   0CDED2  move.w $7e(a4),d0
 *   0CDED6  cmp.w  $1c04(a5),d0
 *   0CDEDA  bcs.b  0CDEE0            ; unsigned d0 < [A5+0x1C04] -> keep going
 *   0CDEDC  clr.l  (a4) ; rts        ; else retire the object
 *   0CDEE0  tst.w  $1be4(a5)
 *   0CDEE4  beq.b  0CDEBE            ; gate clear -> re-arm block
 *   0CDEE6  clr.l  (a4) ; rts        ; gate set: retire
 *
 *   0CDEBE  move.w $4(a4),-(sp)      ; shared re-arm block
 *   0CDEC2  bsr.w  0CE004
 *   0CDEC6  move.w (sp)+,$4a(a4)
 *   0CDECA  move.l #$0CDED2,(a4)     ; destination is (a4), not (a0)
 *   0CDED0  rts
 *
 *   0CE004  move.w $4(a4),-(sp) ; bsr.w 0CD892
 *   0CE00C  move.w (sp)+,$4a(a4) ; move.l #$0CE018,(a4) ; rts
 *
 * D0 is left with the last probe result produced by the 0x0CD892 tail; the
 * other registers hold whatever the chain's last callee left in them. */
#include "ea_auto.h"

/* 0x0BD642: collision entry for the tile at D0/D1. A0 = entry, D0.w = the
 * entry's first word; out of range gives A0 = 0x0BD5AE, D0.w = 0x7FFF. */
static void k_bd642(const f3mem_t *m, f3regs_t *r, uint32_t a5)
{
    uint32_t a0;
    int16_t d0, d1, d2;

    d0 = (int16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x0998u));  /* 0x0BD644 sub.w */
    d0 = (int16_t)(d0 >> 2);                                    /* 0x0BD648 asr.w #2 */
    if ((uint16_t)d0 >= rd16(m, a5 + 0x099Cu))                  /* 0x0BD64C cmp/bcc */
        goto out_of_range;
    d1 = (int16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x099Au));  /* 0x0BD650 sub.w */
    d2 = (int16_t)(d1 >> 1);                                    /* 0x0BD656 asr.w #1 */
    d1 = d2;
    if ((uint16_t)d1 >= rd16(m, a5 + 0x099Eu))                  /* 0x0BD658 cmp/bcc */
        goto out_of_range;
    /* 0x0BD65E movea.l $988(a5),a0 ; move.w (a0,d0.w*2),d0 */
    a0 = rd32(m, a5 + 0x0988u);
    d0 = (int16_t)rd16(m, a0 + (int32_t)d0 * 2);
    /* 0x0BD666 neg.w d0 ; adda.w -$2(a0,d0.w*2),a0 */
    d0 = (int16_t)(0u - (uint16_t)d0);
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0 + (int32_t)d0 * 2 - 2);
    /* 0x0BD66C subq.w #$4,a0 ; 0x0BD66E addq.w #$4,a0 ; scan the Y buckets */
    a0 -= 4u;
    do {
        a0 += 4u;
    } while ((int16_t)r->d[1] > (int16_t)rd16(m, a0));          /* 0x0BD670 bgt */
    /* 0x0BD674 move.w (a0)+,d0 ; adda.w (a0),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a0);
    a0 += 2u;
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0);
    r->a[0] = a0;
    /* 0x0BD678 move.w (a7)+,d2 restores D2.w to its entry value */
    return;

out_of_range:
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x7FFFu;                /* 0x0BD67C */
    r->a[0] = 0x0BD5AEu;                                        /* 0x0BD680 */
}

/* 0x0CD6EA: refresh the four corner positions of the object at A4 from its
 * 0x44(A4) descriptor: descriptor+8 (offset by the word at A4+0x0C in both
 * halves) goes to A4+0x24, descriptor+0x0C (offset by A4+0x10) to A4+0x2C,
 * descriptor+0x10 (offset by A4+0x0C) to A4+0x34 and descriptor+0x14 (offset
 * by A4+0x10) to A4+0x3C. A zero entry at +8 stays zero. */
static void k_cd6ea(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t a0 = rd32(m, a4 + 0x44u);              /* 0x0CD6EA movea.l $44(a4),a0 */
    uint32_t d0 = set_word(r->d[0], rd16(m, a4 + 0x0Cu));   /* 0x0CD6EE */
    uint32_t d2 = set_word(r->d[2], rd16(m, a4 + 0x10u));   /* 0x0CD6F2 */
    uint32_t d1;

    /* add.w d,D1 ; swap D1 ; add.w d,D1 ; swap D1 -- both halves grow by the
     * same word and keep their places. */
#define K_ADD_BOTH(v, d) do { \
        (v) = set_word((v), (uint16_t)((uint16_t)(v) + (uint16_t)(d))); \
        (v) = ((v) << 16) | ((v) >> 16); \
        (v) = set_word((v), (uint16_t)((uint16_t)(v) + (uint16_t)(d))); \
        (v) = ((v) << 16) | ((v) >> 16); \
    } while (0)

    d1 = rd32(m, a0 + 0x08u);                       /* 0x0CD6F6 */
    if (d1 != 0u)                                   /* 0x0CD6FA beq.b */
        K_ADD_BOTH(d1, d0);                         /* 0x0CD6FC..0x0CD702 */
    wr32(m, a4 + 0x24u, d1);                        /* 0x0CD704 move.l d1,$24(a4) */
    d1 = rd32(m, a0 + 0x0Cu);                       /* 0x0CD708 (no beq) */
    K_ADD_BOTH(d1, d2);                             /* 0x0CD70C..0x0CD712 */
    wr32(m, a4 + 0x2Cu, d1);                        /* 0x0CD714 */
    d1 = rd32(m, a0 + 0x10u);                       /* 0x0CD718 */
    K_ADD_BOTH(d1, d0);                             /* 0x0CD71C..0x0CD722 */
    wr32(m, a4 + 0x34u, d1);                        /* 0x0CD724 */
    d1 = rd32(m, a0 + 0x14u);                       /* 0x0CD728 */
    K_ADD_BOTH(d1, d2);                             /* 0x0CD72C..0x0CD732 */
    wr32(m, a4 + 0x3Cu, d1);                        /* 0x0CD734 */
#undef K_ADD_BOTH

    r->d[0] = d0;
    r->d[1] = d1;                                   /* the last corner is left in D1 */
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x0CD738 rts */
}

/* One corner probe of 0x0CD73A: D0 = word (A4+xo) + dx, D1 = word (A4+yo) +
 * dy. A hit sets A4+fo to 0xFFFF; a miss clears it and a second probe of the
 * same tile that hits replaces A4+xo / A4+fo from the entry at A0.
 * ra1/ra2 are the two jsr return addresses of this corner. */
static void k_corner(const f3mem_t *m, f3regs_t *r, uint32_t a4,
                     uint32_t xo, uint32_t yo, uint32_t fo,
                     int16_t dx, int16_t dy, uint32_t lo0, uint32_t lo1,
                     uint32_t ra1, uint32_t ra2)
{
    const uint32_t a5 = r->a[5];

    r->a[7] -= 4u;                                  /* 0x0CD760 jsr $bd516 */
    wr32(m, r->a[7], ra1);
    r->d[1] = set_word(r->d[1], rd16(m, a4 + yo));
    r->d[0] = set_word(r->d[0], rd16(m, a4 + xo));
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)dx));
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)dy));
    (void)Ea_0BD516(m, r);
    if ((uint16_t)r->d[0] != 0u) {                  /* 0x0CD766 beq not taken */
        wr16(m, a4 + fo, 0xFFFFu);                  /* 0x0CD768 */
        return;
    }
    wr16(m, a4 + fo, 0u);                           /* 0x0CD770 clr.w */
    r->a[7] -= 4u;                                  /* 0x0CD77E jsr $bd516 */
    wr32(m, r->a[7], ra2);
    r->d[1] = set_word(r->d[1], rd16(m, a4 + yo));  /* 0x0CD774 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + xo));  /* 0x0CD778 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)dx));
    (void)Ea_0BD516(m, r);
    if ((uint16_t)r->d[0] == 0u)                    /* 0x0CD784 beq */
        return;
    r->d[1] = set_word(r->d[1], rd16(m, a4 + yo));  /* 0x0CD786 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + xo));  /* 0x0CD78A */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)dx));
    k_bd642(m, r, a5);                              /* 0x0CD790 jsr $bd642 */
    wr16(m, a4 + xo, rd16(m, r->a[0] + lo0));       /* 0x0CD796 move.w (a0),$24(a4) */
    wr16(m, a4 + fo, rd16(m, r->a[0] + lo1));       /* 0x0CD79A move.w $4(a0),$28(a4) */
}

/* 0x0CD73A: refresh the four corner checks at A4+0x24..0x3E. Only runs when
 * A4+0x4A or A4+0x04 is set. */
static void k_cd73a(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];

    if (rd16(m, a4 + 0x4Au) == 0u) {                /* 0x0CD73A tst.w $4a(a4) */
        if (rd16(m, a4 + 0x04u) == 0u)
            goto L_CD890;                           /* 0x0CD746 beq */
    }
    r->a[7] -= 4u;                                  /* 0x0CD74A bsr.w $cd6ea */
    wr32(m, r->a[7], 0x0CD74Cu);
    k_cd6ea(m, r);
    if (rd32(m, a4 + 0x24u) != 0u)                  /* 0x0CD74C tst.l $24(a4) */
        k_corner(m, r, a4, 0x24u, 0x2Cu, 0x28u, -1, -1, 0u, 4u,
                 0x0CD766u, 0x0CD784u);

    /* 0x0CD7A0 */
    k_corner(m, r, a4, 0x34u, 0x3Cu, 0x38u, -1, -1, 0u, 4u,
             0x0CD7B2u, 0x0CD7D0u);

    /* 0x0CD7EC tst.l $24(a4) */
    if (rd32(m, a4 + 0x24u) != 0u)
        k_corner(m, r, a4, 0x26u, 0x2Cu, 0x2Au, 1, -1, 2u, 6u,
                 0x0CD806u, 0x0CD824u);

    /* 0x0CD842 */
    k_corner(m, r, a4, 0x36u, 0x3Cu, 0x3Au, 1, -1, 2u, 6u,
             0x0CD854u, 0x0CD872u);

L_CD890:
    r->a[7] += 4u;                                  /* 0x0CD890 rts */
}

/* 0x0CD892: contact probe of the object at A4. 0x0CD73A refreshes its four
 * corners; the camera-relative position (A4+0x0C/0x10 minus A5+0x1BC4/0x1BC6)
 * is then tested against the 0x140 x 0xE8 window and, when inside, an 18-byte
 * record built from the block descriptor at A4+0x44 is pushed on the
 * A5+0x1D14 stack (and, when the descriptor's long at -4 is positive, a second
 * one carrying that long on the A5+0x1D04 stack, with the ROM word table
 * 0xCD954 entry selected by the stage selector at A5-0x6104). */
static void k_cd892(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    uint32_t a0, a1;
    uint32_t d2, d3;

    r->a[7] -= 4u;                                  /* 0x0CD892 bsr.w $cd73a */
    wr32(m, r->a[7], 0x0CD896u);
    k_cd73a(m, r);

    /* 0x0CD896 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0Cu));
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x10u));
    r->d[0] = set_word(r->d[0],
                       (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x1BC4u)));
    r->d[1] = set_word(r->d[1],
                       (uint16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x1BC6u)));
    if ((int16_t)r->d[0] >= 0x140)                  /* 0x0CD8A6 cmpi/bge */
        goto L_CD952;
    if ((int16_t)r->d[1] >= 0x00E8)                 /* 0x0CD8AE cmpi/bge */
        goto L_CD952;

    /* 0x0CD8B6 movea.l ([$44,a4],$4),a1 = mem32[mem32[a4+0x44] + 4] */
    a1 = rd32(m, rd32(m, a4 + 0x0044u) + 4u);
    r->a[1] = a1;

    /* 0x0CD8BE..0x0CD8C8: (word (a1+2) + 1) << 4 + d0, give up when <= 0 */
    d2 = (uint16_t)rd16(m, a1 + 2u);
    d2 = (uint16_t)(d2 + 1u);
    d2 = (uint16_t)(d2 << 4);
    d2 = (uint16_t)(d2 + (uint16_t)r->d[0]);
    r->d[2] = set_word(r->d[2], (uint16_t)d2);
    if ((int16_t)d2 <= 0)                           /* 0x0CD8C8 ble */
        goto L_CD952;
    /* 0x0CD8CC..0x0CD8D4: (word (a1) + 1) << 4 + d1, give up when <= 0 */
    d2 = (uint16_t)rd16(m, a1);
    d2 = (uint16_t)(d2 + 1u);
    d2 = (uint16_t)(d2 << 4);
    d2 = (uint16_t)(d2 + (uint16_t)r->d[1]);
    r->d[2] = set_word(r->d[2], (uint16_t)d2);
    if ((int16_t)d2 <= 0)                           /* 0x0CD8D4 ble */
        goto L_CD952;

    /* 0x0CD8D6 tst.w $1cfa(a5) : queue the block descriptor request */
    if (rd16(m, a5 + 0x1CFAu) != 0u) {
        a0 = rd32(m, a5 + 0x1D14u);                 /* 0x0CD8DC */
        a0 -= 2u; wr16(m, a0, 0u);                  /* 0x0CD8E0 */
        a0 -= 2u; wr16(m, a0, 0u);                  /* 0x0CD8E4 */
        a0 -= 2u; wr16(m, a0, rd16(m, a4 + 0x4Cu)); /* 0x0CD8E8 */
        a0 -= 2u; wr16(m, a0, (uint16_t)r->d[1]);   /* 0x0CD8EC */
        a0 -= 2u; wr16(m, a0, (uint16_t)r->d[0]);   /* 0x0CD8EE */
        a0 -= 2u; wr16(m, a0, 0u);                  /* 0x0CD8F0 */
        a0 -= 2u; wr16(m, a0, 0u);                  /* 0x0CD8F4 */
        a0 -= 4u; wr32(m, a0, a1);                  /* 0x0CD8F8 move.l a1,-(a0) */
        wr16(m, a5 + 0x1CFAu,                       /* 0x0CD8FA subq.w #$1 */
             (uint16_t)(rd16(m, a5 + 0x1CFAu) - 1u));
        wr32(m, a5 + 0x1D14u, a0);                  /* 0x0CD8FE */
        r->a[0] = a0;
    }

    /* 0x0CD902 move.l ([$44,a4],$fffc),d2 = mem32[mem32[a4+0x44] - 4] */
    d2 = rd32(m, rd32(m, a4 + 0x0044u) - 4u);
    r->d[2] = d2;
    if ((int32_t)d2 <= 0)                           /* 0x0CD90A ble */
        goto L_CD952;

    /* 0x0CD90C add.w ([$44,a4],$fff8),d0 = word at descriptor-8 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0]
             + rd16(m, rd32(m, a4 + 0x0044u) - 8u)));
    /* 0x0CD914 add.w ([$44,a4],$fffa),d1 = word at descriptor-6 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1]
             + rd16(m, rd32(m, a4 + 0x0044u) - 6u)));

    /* 0x0CD91C move.w -$6104(a5),d3 ; 0x0CD920 move.w (0xCD954,PC,D3.W*2),d3
     * (brief extension word 0x3232: D3.W, scale 2, disp +0x32 from 0xCD922) */
    d3 = set_word(r->d[3], rd16(m, a5 - 0x6104u));
    d3 = set_word(d3, rd16(m, 0x0CD954u + (uint32_t)((int32_t)(int16_t)d3 * 2)));
    r->d[3] = d3;
    if (rd16(m, a5 + 0x1CF2u) == 0u)                /* 0x0CD928 tst/beq */
        goto L_CD952;
    a0 = rd32(m, a5 + 0x1D04u);                     /* 0x0CD92E */
    a0 -= 2u; wr16(m, a0, 0u);                      /* 0x0CD932 */
    a0 -= 2u; wr16(m, a0, 0u);                      /* 0x0CD936 */
    a0 -= 2u; wr16(m, a0, (uint16_t)d3);            /* 0x0CD93A */
    a0 -= 2u; wr16(m, a0, (uint16_t)r->d[1]);       /* 0x0CD93C */
    a0 -= 2u; wr16(m, a0, (uint16_t)r->d[0]);       /* 0x0CD93E */
    a0 -= 2u; wr16(m, a0, 0u);                      /* 0x0CD940 */
    a0 -= 2u; wr16(m, a0, 0u);                      /* 0x0CD944 */
    a0 -= 4u; wr32(m, a0, d2);                      /* 0x0CD948 move.l d2,-(a0) */
    wr16(m, a5 + 0x1CF2u,                           /* 0x0CD94A subq.w #$1 */
         (uint16_t)(rd16(m, a5 + 0x1CF2u) - 1u));
    wr32(m, a5 + 0x1D04u, a0);                      /* 0x0CD94E */
    r->a[0] = a0;

L_CD952:
    r->a[7] += 4u;                                  /* 0x0CD952 rts */
}

/* 0x0CE004: re-arm block shared by the 0x0CE018 / 0x0CDED2 pair. Saves the
 * state word at A4+0x04, runs the contact probe 0x0CD892, puts the saved word
 * into A4+0x4A and installs state 0x0CE018. */
static void k_ce004(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];

    push_word(m, r, rd16(m, a4 + 0x0004u));         /* 0x0CE004 move.w $4(a4),-(a7) */
    r->a[7] -= 4u;                                  /* 0x0CE008 bsr.w $cd892 */
    wr32(m, r->a[7], 0x0CE00Cu);
    k_cd892(m, r);
    wr16(m, a4 + 0x004Au, rd16(m, r->a[7]));        /* 0x0CE00C move.w (a7)+,$4a(a4) */
    r->a[7] += 2u;
    wr32(m, a4, 0x0CE018u);                         /* 0x0CE010 move.l #$ce018,(a4) */
    r->a[7] += 4u;                                  /* 0x0CE016 rts pops the caller's PC */
}

int Ea_0CDED2(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    const uint32_t sp = r->a[7];
    uint16_t d0w;

    d0w = rd16(m, a4 + 0x007Eu);                    /* 0x0CDED2 move.w $7e(a4),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;        /* .w op: low word only */

    if (d0w >= rd16(m, a5 + 0x1C04u)) {             /* 0x0CDED6 cmp.w / 0x0CDEDA bcs */
        wr32(m, a4, 0u);                            /* 0x0CDEDC clr.l (a4) */
        r->a[7] = sp + 4u;                          /* 0x0CDEDE rts */
        return 0;
    }

    if (rd16(m, a5 + 0x1BE4u) != 0u) {              /* 0x0CDEE0 tst.w / 0x0CDEE4 beq */
        wr32(m, a4, 0u);                            /* 0x0CDEE6 clr.l (a4) */
        r->a[7] = sp + 4u;                          /* 0x0CDEE8 rts */
        return 0;
    }

    /* 0x0CDEBE shared re-arm block: the saved word travels through the stack,
     * 0x0CE004 pops its own copy, then the outer copy goes to A4+0x4A. */
    push_word(m, r, rd16(m, a4 + 0x0004u));         /* 0x0CDEBE move.w $4(a4),-(a7) */
    r->a[7] -= 4u;                                  /* 0x0CDEC2 bsr.w $ce004 */
    wr32(m, r->a[7], 0x0CDEC6u);
    k_ce004(m, r);
    wr16(m, a4 + 0x004Au, rd16(m, r->a[7]));        /* 0x0CDEC6 move.w (a7)+,$4a(a4) */
    r->a[7] += 2u;
    wr32(m, a4, 0x0CDED2u);                         /* 0x0CDECA move.l #$cded2,(a4) */
    r->a[7] = sp + 4u;                              /* 0x0CDED0 rts */
    return 0;
}
