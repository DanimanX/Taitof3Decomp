/* ROM 0x131D84: tick of the elevator-stage sprite burst script. The frame
 * timer A5+0x34E8 gates the whole tick; when it reaches zero the step index
 * A5+0x34EC picks - from the stride-4 word pair tables at 0x131E52 (object
 * function index) and 0x131E54 (duration) - the next index into A5+0x34EA and
 * the next timer, a negative index ending the script. Every pending slot
 * A5+0x1CF0 then pushes one 18-byte sprite record on the descending
 * A5+0x1D00 queue, its function pointer taken from the 4-long tables at
 * 0x131E64/0x131E74/0x131E84. Only D0 and A0 change. */
#include "ea_auto.h"

/* push one 18-byte record (fn, 0,0, x, y, 0x10E, 0,0) on the A5+0x1D00 queue
 * while A5+0x1CF0 has room, as 0x131DCC/0x131DFA/0x131E28 do. */
static void queue_rec(const f3mem_t *m, f3regs_t *r, uint32_t fn,
                      uint16_t x, uint16_t y)
{
    const uint32_t a5 = r->a[5];
    uint32_t a0;

    if (rd16(m, a5 + 0x1CF0u) == 0u)                 /* tst.w ; beq */
        return;
    a0 = rd32(m, a5 + 0x1D00u);                      /* movea.l $1d00(a5),a0 */
    a0 -= 2u; wr16(m, a0, 0u);                       /* clr.w -(a0) */
    a0 -= 2u; wr16(m, a0, 0u);                       /* clr.w -(a0) */
    a0 -= 2u; wr16(m, a0, 0x010Eu);                  /* move.w #$10e,-(a0) */
    a0 -= 2u; wr16(m, a0, y);                        /* move.w #$10/#$68/#$48,-(a0) */
    a0 -= 2u; wr16(m, a0, x);                        /* move.w #$60/#$8/#$c0,-(a0) */
    a0 -= 2u; wr16(m, a0, 0u);                       /* clr.w -(a0) */
    a0 -= 2u; wr16(m, a0, 0u);                       /* clr.w -(a0) */
    a0 -= 4u; wr32(m, a0, fn);                       /* move.l tbl(pc,d0.w),-(a0) */
    wr16(m, a5 + 0x1CF0u,                            /* subq.w #$1,$1cf0(a5) */
         (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u));
    wr32(m, a5 + 0x1D00u, a0);                       /* move.l a0,$1d00(a5) */
    r->a[0] = a0;
}

int Ea_131D84(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];
    uint16_t before, timer, idx, id;

    /* 0x131D84 subq.w #$1,$34e8(a5) ; 0x131D88 bgt.w $131dc2 */
    before = rd16(m, a5 + 0x34E8u);
    timer = (uint16_t)(before - 1u);
    wr16(m, a5 + 0x34E8u, timer);
    {
        const int v = (before == 0x8000u);           /* subq.w overflow */
        const int n = (timer & 0x8000u) != 0u;
        const int z = timer == 0u;

        if (z == 0 && n == v)
            goto L_131DC2;
    }

    idx = rd16(m, a5 + 0x34ECu);                     /* 0x131D8C move.w $34ec(a5),d0 */
    d0 = set_word(d0, idx);
    /* 0x131D90 move.w $c0(pc,d0.w*4),$34ea(a5): id table at 0x131E52 */
    id = rd16(m, 0x00131E52u + (uint32_t)(int32_t)(int16_t)idx * 4u);
    wr16(m, a5 + 0x34EAu, id);
    if ((int16_t)id < 0)                             /* 0x131D9A bmi.w $131e50 */
        goto L_131E50;
    /* 0x131D9E move.w $b4(pc,d0.w*4),$34e8(a5): duration table at 0x131E54 */
    wr16(m, a5 + 0x34E8u,
         rd16(m, 0x00131E54u + (uint32_t)(int32_t)(int16_t)idx * 4u));
    wr16(m, a5 + 0x34ECu,                            /* 0x131DA8 addq.w #$1 */
         (uint16_t)(rd16(m, a5 + 0x34ECu) + 1u));
    if (rd16(m, a5 + 0x34ECu) == 2u) {               /* 0x131DAC cmpi.w #$2 */
        push_word(m, r, 0x000Eu);                    /* 0x131DB6 move.w #$e,-(a7) */
        push_long(m, r, 0x131DC0u);                   /* 0x131DBA jsr $2f3a */
        (void)Ea_002F3A(m, r);
        r->a[7] += 2u;                               /* 0x131DC0 addq.l #$2,a7 */
    }

L_131DC2:
    id = rd16(m, a5 + 0x34EAu);                      /* 0x131DC2 move.w $34ea(a5),d0 */
    d0 = set_word(d0, id);

    /* 0x131DC6 tst.w $1cf0(a5) ; beq.b $131df4 */
    queue_rec(m, r, rd32(m, 0x00131E64u + (uint32_t)(int32_t)(int16_t)id * 4u),
              0x0060u, 0x0010u);                     /* 0x131DCC..0x131DF0 */
    /* 0x131DF4 tst.w $1cf0(a5) ; beq.b $131e22 */
    queue_rec(m, r, rd32(m, 0x00131E74u + (uint32_t)(int32_t)(int16_t)id * 4u),
              0x0008u, 0x0068u);                     /* 0x131DFA..0x131E1E */
    /* 0x131E22 tst.w $1cf0(a5) ; beq.b $131e50 */
    queue_rec(m, r, rd32(m, 0x00131E84u + (uint32_t)(int32_t)(int16_t)id * 4u),
              0x00C0u, 0x0048u);                     /* 0x131E28..0x131E4C */

L_131E50:
    r->d[0] = d0;
    r->a[7] += 4u;                                   /* 0x131E50 rts pops the PC */
    return 0;
}
