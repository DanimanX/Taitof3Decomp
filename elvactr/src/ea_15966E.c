/* ROM 0x15966E: step an object onto the ground under it — probe the surface
 * with 0x0BD5D8 from (D3, D4), and when the drop is under 0x38 units store the
 * landing row in +0xD8 and test the terrain strip at 0x626200 (offset by the
 * layer base in A5-0x7EC0) for the "thin floor" words 0x0B0B/0xBBBB/0xCBFB:
 * those cut the tile through 0x150F1C/0x150DF0 and set A5+0x4DC8 = -1, every
 * other tile only ticks the state.  All paths then fall through 0x15975C:
 * remember the camera Y in +0xD6, clear +0x64/+0x68, set +0x90 = 0x3100 and
 * refresh the ground record through 0x14F550.
 *
 *   15966E  D0.w += 3 ; A4+0xDA = D0.w ; D2.w = D0.w ; D1.w = D4.w ;
 *           D0.w = D3.w ; jsr 0x0BD5D8
 *   159680  D0.w -= A5+0x1BC6 ; cmp2.w {0,0xE8} ; bcc 0x1596A6
 *   15968E  state 0x158F7E ; bra 0x15975C
 *   1596A6  D5.w = D2.w - D0.w ; cmpi.w #0x38 ; blt 0x1596CA
 *   1596B2  state 0x158F7E ; bra 0x15975C
 *   1596CA  A4+0xD8 = D0.w-1 ; ... terrain strip test ... ;
 *   15975C  tail: +0xD6 / +0x64 / +0x68 / +0x90 ; push.w (A4+0x4A),(A4+0x46) ;
 *           jsr 0x14F550 ; rts */
#include "ea_auto.h"

/* CMP2.W: the carry (bcs taken) is set when v is outside the signed inclusive
 * bounds pair {lo,hi} at addr. */
static int s_cmp2_out(const f3mem_t *m, uint32_t addr, uint16_t v)
{
    return (int16_t)v < (int16_t)rd16(m, addr) ||
           (int16_t)v > (int16_t)rd16(m, addr + 2u);
}

static uint32_t sext16(uint16_t w)
{
    return (uint32_t)(int32_t)(int16_t)w;
}

/* 0x0BD516: tile probe — 1 when the solid-map bit for the cell at (D0.w,D1.w)
 * is set, 0 outside the grid.  The bftst at 0x0BD538 is `(a0){D0:1}`: the bit
 * number is the X index itself (D0 after `ext.l`), counted from the MSB of the
 * bucket byte, so the map is one bit per column.  A0 ends on the bucket and D0
 * carries the sign-extended index (its high word is what the caller's
 * `movem.w` restore cannot put back). */
static int s_BD516(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t t, u;
    uint32_t a0;
    int16_t bit;
    int solid;

    t = (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x0998u)); /* 0x0BD516 */
    t = (uint16_t)((int16_t)t >> 2);                  /* 0x0BD51A asr.w #2 */
    if (t >= rd16(m, a5 + 0x099Cu)) {                 /* 0x0BD51C bcc */
        r->d[0] = 0u;                                 /* 0x0BD542 moveq #0,d0 */
        return 0;
    }
    u = (uint16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x099Au)); /* 0x0BD522 */
    u = (uint16_t)((int16_t)u >> 1);                  /* 0x0BD526 asr.w #1 */
    if (u >= rd16(m, a5 + 0x099Eu)) {                 /* 0x0BD528 bcc */
        r->d[0] = 0u;
        return 0;
    }
    a0 = rd32(m, a5 + 0x0994u);                       /* 0x0BD530 */
    a0 = a0 + sext16(rd16(m, a0 + (uint32_t)((int32_t)(int16_t)u * 2))); /* 0x0BD534 */
    r->a[0] = a0;
    r->d[0] = (uint32_t)(int32_t)(int16_t)t;          /* 0x0BD52E ext.l d0 */
    bit = (int16_t)t;
    solid = (int)((rd8(m, a0 + (uint32_t)(bit >> 3)) >> (7 - (bit & 7))) & 1); /* 0x0BD538 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) |              /* 0x0BD53C sne.b ; ext.w */
              (solid ? 0xFFFFu : 0x0000u);
    return solid;
}

/* 0x0BD546: -1 when the tile under (D0.w,D1.w) is solid, else 0 (free), 1
 * (first box of a list entry) or 2 (its second box); A0 ends on the hit record
 * or on the tile bucket.  D0/D1 are saved and restored as words only. */
static int s_BD546(const f3mem_t *m, f3regs_t *r)
{
    uint16_t x = (uint16_t)r->d[0], y = (uint16_t)r->d[1];
    uint32_t a1;
    uint16_t cnt;
    int solid;

    r->d[0] = set_word(r->d[0], x);                    /* 0x0BD546 movem.w d0-d1 */
    r->d[1] = set_word(r->d[1], y);
    solid = s_BD516(m, r);                             /* 0x0BD54A bsr */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)(x);                    /* 0x0BD54C movem.w (a7)+ */
    r->d[1] = (uint32_t)(int32_t)(int16_t)(uint16_t)(y);
    if (solid)                                         /* 0x0BD550 bne -> rts */
        return -1;
    if ((int16_t)rd16(m, 0x0041B818u) < 0) {           /* 0x0BD552 bmi 0xbd59a */
        r->d[0] = 0u;                                  /* 0x0BD59A moveq #0,d0 */
        return 0;
    }
    cnt = rd16(m, 0x0041B818u);                        /* 0x0BD55E */
    a1 = 0x0041B81Cu;                                  /* 0x0BD564 */
    for (;;) {
        uint32_t a0 = rd32(m, a1);                     /* 0x0BD56A movea.l (a1)+,a0 */
        a1 += 4u;
        r->a[0] = a0;
        if (!s_cmp2_out(m, a0 + 0x34u, x) &&           /* 0x0BD56C bcs */
            !s_cmp2_out(m, a0 + 0x3Cu, y)) {           /* 0x0BD574 bcc */
            r->d[0] = 1u;                              /* 0x0BD5AA moveq #1,d0 */
            return 1;
        }
        if (rd32(m, a0 + 0x24u) != 0u &&               /* 0x0BD57C tst.l ; beq */
            !s_cmp2_out(m, a0 + 0x24u, x) &&           /* 0x0BD582 */
            !s_cmp2_out(m, a0 + 0x2Cu, y)) {           /* 0x0BD58A */
            r->d[0] = 2u;                              /* 0x0BD5A2 moveq #2,d0 */
            return 2;
        }
        if (cnt == 0u) {                               /* 0x0BD592 dbra d2 */
            r->d[0] = 0u;                              /* 0x0BD59A moveq #0,d0 */
            return 0;
        }
        cnt--;
    }
}

/* 0x0BD5D8: walk the surface list for the cell at (D0.w, D1.w); D0.w gets the
 * surface word and A0 the record, or D0.w = 0x8000 / A0 = 0x0BD5AE out of the
 * grid.  D2 is saved and restored, D1 is only read. */
static void s_BD5D8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t save_d2 = r->d[2];
    uint32_t d2 = save_d2;
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t a0;

    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x0998u))); /* 0x0BD5DA */
    d0 = set_word(d0, (uint16_t)((int16_t)(uint16_t)d0 >> 2));           /* 0x0BD5DE */
    if ((uint16_t)d0 >= rd16(m, a5 + 0x099Cu))                           /* 0x0BD5E0 bcc */
        goto out;
    d2 = set_word(d2, (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x099Au)));  /* 0x0BD5E6 */
    d2 = set_word(d2, (uint16_t)((int16_t)(uint16_t)d2 >> 1));           /* 0x0BD5EC */
    if ((uint16_t)d2 >= rd16(m, a5 + 0x099Eu))                           /* 0x0BD5EE bcc */
        goto out;
    a0 = rd32(m, a5 + 0x0984u);                                          /* 0x0BD5F4 */
    d0 = set_word(d0, rd16(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 2)));
    d0 = set_word(d0, (uint16_t)(0u - (uint16_t)d0));                    /* 0x0BD5FC neg.w */
    /* 0x0BD5FE adda.w -2(a0,d0.w*2),a0 */
    a0 = a0 + sext16(rd16(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 2) - 2u));
    a0 = set_word(a0, (uint16_t)((uint16_t)a0 - 4u));                    /* 0x0BD602 */
    do {                                                                 /* 0x0BD604 */
        a0 = set_word(a0, (uint16_t)((uint16_t)a0 + 4u));
    } while ((int16_t)(uint16_t)d1 < (int16_t)rd16(m, a0));               /* 0x0BD606 blt */
    d0 = set_word(d0, rd16(m, a0));                                      /* 0x0BD60A */
    a0 = set_word(a0, (uint16_t)((uint16_t)a0 + 2u));                    /* move.w (a0)+ */
    a0 = a0 + sext16(rd16(m, a0));                                       /* 0x0BD60C */
    r->d[0] = d0;
    r->d[2] = save_d2;                                                   /* 0x0BD60E */
    r->a[0] = a0;
    return;

out:
    r->d[0] = set_word(d0, 0x8000u);                                     /* 0x0BD612 */
    r->d[2] = save_d2;                                                   /* 0x0BD61C */
    r->a[0] = 0x000BD5AEu;                                               /* 0x0BD616 */
}

/* 0x14F550: look the ground record of (A4+0x46, A4+0x4A) up with 0x0BD9F2, copy
 * its first four words to +0xBE..+0xC4 and store the object probe 0x0BD546's
 * record pointer in +0xC6 (0 when the probe is <= 0). */
static void s_14F550(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x4Au));  /* 0x14F550 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x46u));  /* 0x14F554 */
    push_long(m, r, 0x14F55Eu);
    Ea_0BD9F2(m, r);                                   /* 0x14F558 jsr $bd9f2 */
    wr16(m, a4 + 0xBCu, (uint16_t)r->d[0]);            /* 0x14F55E */
    wr16(m, a4 + 0xBEu, rd16(m, r->a[0]));             /* 0x14F562 */
    wr16(m, a4 + 0xC0u, rd16(m, r->a[0] + 2u));        /* 0x14F566 */
    wr16(m, a4 + 0xC2u, rd16(m, r->a[0] + 4u));        /* 0x14F56C */
    wr16(m, a4 + 0xC4u, rd16(m, r->a[0] + 6u));        /* 0x14F572 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);    /* 0x14F578 move.w d0,d1 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x46u));  /* 0x14F57A */
    if (s_BD546(m, r) > 0) {                            /* 0x14F57E jsr $bd546 */
        wr32(m, a4 + 0xC6u, r->a[0]);                  /* 0x14F588 */
    } else {
        wr32(m, a4 + 0xC6u, 0u);                       /* 0x14F58E */
    }
}

static int ea_15966e_body(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];

    r->d[0] = set_word(r->d[0],                            /* 0x15966E addq.w #3,d0 */
                       (uint16_t)((uint16_t)r->d[0] + 3u));
    wr16(m, a4 + 0xDAu, (uint16_t)r->d[0]);                /* 0x159670 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[0]);        /* 0x159674 move.w d0,d2 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[4]);        /* 0x159676 move.w d4,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[3]);        /* 0x159678 move.w d3,d0 */
    s_BD5D8(m, r);                                         /* 0x15967A jsr $bd5d8 */
    r->d[0] = set_word(r->d[0],                            /* 0x159680 sub.w */
                       (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x1BC6u)));
    if (s_cmp2_out(m, 0x159784u, (uint16_t)r->d[0]))       /* 0x159684 bcc */
        goto restart_state;

    /* 0x1596A6 D5.w = D2.w - D0.w ; cmpi.w #0x38 ; blt 0x1596CA */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[2] - (uint16_t)r->d[0]));
    if ((int16_t)(uint16_t)r->d[5] >= 0x0038)
        goto restart_state;

    /* 0x1596CA subq.w #1,d0 ; 0x1596CC A4+0xD8 = D0.w */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 1u));
    wr16(m, a4 + 0xD8u, (uint16_t)r->d[0]);
    /* 0x1596D0 a0 = 0x626200 + (long)(word A5-0x7EC0) */
    {
        uint32_t a0 = 0x00626200u;
        r->d[1] = set_word(r->d[1], rd16(m, a5 - 0x7EC0u)); /* 0x1596D6 */
        a0 += (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1]; /* 0x1596DA ext.l ; adda.l */
        r->d[3] = set_word(r->d[3], (uint16_t)r->d[0]);      /* 0x1596DE move.w d0,d3 */
        r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 0x10u)); /* 0x1596E0 */
        {
            uint32_t ea = a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[3] * 2);
            uint16_t w = rd16(m, ea);                        /* 0x1596E4 cmpi.w */
            if (w != 0x0B0Bu) {                              /* 0x1596EE/0x1596F8 */
                if (w != 0xBBBBu && w != 0xCBFBu)
                    goto tick_only;                          /* 0x159702 bra */
                /* 0x159706: cut the tile */
                push_word(m, r, (uint16_t)r->d[2]);
                push_word(m, r, (uint16_t)r->d[0]);
                push_long(m, r, 0x00626200u);
                push_long(m, r, 0x159716u);
                Ea_150F1C(m, r);                             /* 0x159710 jsr $150f1c */
                r->a[7] += 8u;                               /* 0x159716 lea 8(a7),a7 */
                push_word(m, r, 0x0B0Bu);
                push_word(m, r, (uint16_t)r->d[2]);
                push_word(m, r, (uint16_t)r->d[0]);
                push_long(m, r, 0x00626200u);
                push_long(m, r, 0x15972Eu);
                Ea_150DF0(m, r);                             /* 0x159728 jsr $150df0 */
                r->a[7] += 10u;                              /* 0x15972E lea $a(a7),a7 */
                wr16(m, a5 + 0x4DC8u, 0xFFFFu);              /* 0x159732 */
                wr16(m, a4 + 0x56u, 0x003Cu);                /* 0x159738 */
                goto tail;                                   /* 0x15973E bra */
            }
        }
    }
tick_only:
    wr16(m, a4 + 0x56u, 0x003Cu);                          /* 0x159742 */
restart_state:
    wr32(m, a4 + 0x1Cu, 0x00158F7Eu);                      /* 0x159748 */
    r->a[0] = a4 + 0x34u;                                  /* 0x159750 lea $34(a4),a0 */
    wr32(m, a4 + 0x20u, r->a[0]);                          /* 0x159754 */
    wr16(m, a4 + 0x44u, 0u);                               /* 0x159758 clr.w */
tail:
    wr16(m, a4 + 0xD6u, rd16(m, a5 + 0x1BC6u));            /* 0x15975C */
    wr32(m, a4 + 0x64u, 0u);                               /* 0x159762 clr.l */
    wr32(m, a4 + 0x68u, 0u);                               /* 0x159766 clr.l */
    wr32(m, a4 + 0x90u, 0x00003100u);                      /* 0x15976A */
    push_word(m, r, rd16(m, a4 + 0x4Au));                  /* 0x159772 */
    push_word(m, r, rd16(m, a4 + 0x46u));                  /* 0x159776 */
    s_14F550(m, r);                                        /* 0x15977A jsr $14f550 */
    r->a[7] += 4u;                                         /* 0x159780 addq.w #4,a7 */
    return 0;                                              /* 0x159782 rts */
}

/* 0x15966E leaves through an rts on a balanced stack: A7 at exit is the entry A7
 * plus the return address the rts pops, whatever its inner calls did to it. */
int Ea_15966E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    int rc = ea_15966e_body(m, r);

    if (rc == 0)
        r->a[7] = sp + 4u;
    return rc;
}
