/* ROM 0x130F24: animation tick of the stage-select elevator indicator. The
 * frame timer at A5+0x34E8 counts down; at zero the frame index A5+0x34EC
 * picks - from the stride-4 word tables at 0x13100A (sprite id) and 0x13100C
 * (duration) - the next id into A5+0x34EA, a negative id ending the script.
 * The id then selects an (x,y) pair from 0x13101C (id 1 uses A5+0x34E8*16+0x80
 * as x) and three 18-byte sprite records are pushed onto the A5+0x1D00 queue,
 * the last one 0x70 above the first. */
#include "ea_auto.h"

/* push one 18-byte record (tile, 0,0, x, y, 0x104, 0,0) on the A5+0x1D00
 * queue while A5+0x1CF0 has room, as 0x130F8C/0x130FB6/0x130FE4 do. */
static void queue_rec(const f3mem_t *m, f3regs_t *r, uint32_t tile,
                      uint16_t x, uint16_t y)
{
    const uint32_t a5 = r->a[5];
    uint32_t a0;

    if (rd16(m, a5 + 0x1CF0u) == 0u)                 /* 0x130F86 tst.w ; beq */
        return;
    a0 = rd32(m, a5 + 0x1D00u);                      /* movea.l $1d00(a5),a0 */
    a0 -= 2u; wr16(m, a0, 0u);                       /* clr.w -(a0) */
    a0 -= 2u; wr16(m, a0, 0u);                       /* clr.w -(a0) */
    a0 -= 2u; wr16(m, a0, 0x0104u);                  /* move.w #$104,-(a0) */
    a0 -= 2u; wr16(m, a0, y);                        /* move.w d0/d1,-(a0) */
    a0 -= 2u; wr16(m, a0, x);                        /* move.w #$30/#$0/#$60 */
    a0 -= 2u; wr16(m, a0, 0u);                       /* clr.w -(a0) */
    a0 -= 2u; wr16(m, a0, 0u);                       /* clr.w -(a0) */
    a0 -= 4u; wr32(m, a0, tile);                     /* move.l #tile,-(a0) */
    wr16(m, a5 + 0x1CF0u,                            /* subq.w #$1,$1cf0(a5) */
         (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u));
    wr32(m, a5 + 0x1D00u, a0);                       /* move.l a0,$1d00(a5) */
    r->a[0] = a0;
}

int Ea_130F24(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a1 = r->a[1], d0 = r->d[0], d1 = r->d[1];
    uint16_t before, timer, idx, id;

    /* 0x130F24 subq.w #$1,$34e8(a5) ; 0x130F28 bgt.w $130f62 */
    before = rd16(m, a5 + 0x34E8u);
    timer = (uint16_t)(before - 1u);
    wr16(m, a5 + 0x34E8u, timer);
    {
        const int v = (before == 0x8000u);            /* subq overflow */
        const int n = (timer & 0x8000u) != 0u;
        const int z = timer == 0u;

        if (z == 0 && n == v)
            goto L_130F62;
    }

    idx = rd16(m, a5 + 0x34ECu);                      /* 0x130F2C move.w $34ec(a5),d0 */
    d0 = set_word(d0, idx);
    /* 0x130F30 move.w $d8(pc,d0.w*4),$34ea(a5): id table at 0x13100A */
    id = rd16(m, 0x0013100Au + (uint32_t)(int32_t)(int16_t)idx * 4u);
    wr16(m, a5 + 0x34EAu, id);
    if ((int16_t)id < 0)                              /* 0x130F3A bmi.w $131008 */
        goto L_131008;
    /* 0x130F3E move.w $cc(pc,d0.w*4),$34e8(a5): duration table at 0x13100C */
    wr16(m, a5 + 0x34E8u,
         rd16(m, 0x0013100Cu + (uint32_t)(int32_t)(int16_t)idx * 4u));
    wr16(m, a5 + 0x34ECu,                             /* 0x130F48 addq.w #$1 */
         (uint16_t)(rd16(m, a5 + 0x34ECu) + 1u));
    if (rd16(m, a5 + 0x34ECu) == 3u) {                /* 0x130F4C cmpi.w #3 */
        push_word(m, r, 0x0010u);                     /* 0x130F56 move.w #$10,-(a7) */
        push_long(m, r, 0x130F60u);                   /* 0x130F5A jsr $2f3a.l */
        (void)Ea_002F3A(m, r);
        r->a[7] += 2u;                                /* 0x130F60 addq.l #$2,a7 */
    }

L_130F62:
    id = rd16(m, a5 + 0x34EAu);                       /* 0x130F62 move.w $34ea(a5),d0 */
    a1 = 0x0013101Cu + (uint32_t)(int32_t)(int16_t)id * 4u; /* 0x130F66 lea */
    d0 = set_word(d0, rd16(m, a1));                   /* 0x130F6E move.w (a1)+,d0 */
    a1 += 2u;
    d1 = set_word(d1, rd16(m, a1));                   /* 0x130F70 move.w (a1)+,d1 */
    a1 += 2u;
    if (id == 1u) {                                   /* 0x130F72 cmpi.w #1 ; bne */
        d0 = set_word(d0, rd16(m, a5 + 0x34E8u));     /* 0x130F7C */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 << 4)); /* 0x130F80 lsl.w #4 */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 0x0080u)); /* 0x130F82 */
    }

    queue_rec(m, r, 0x0002342Au, 0x0030u, (uint16_t)d0); /* 0x130F86..0x130FAC */
    queue_rec(m, r, 0x00022F76u, 0x0000u, (uint16_t)d1); /* 0x130FB0..0x130FD6 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 0x0070u)); /* 0x130FDA subi.w #$70 */
    queue_rec(m, r, 0x00023626u, 0x0060u, (uint16_t)d0); /* 0x130FDE..0x131004 */

L_131008:
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[1] = a1;
    r->a[7] += 4u;                                    /* 0x131008 rts */
    return 0;
}
