/* ROM 0x0B6692: game-over/result task body — 0x01C7AE (fast path: the task
 * flag A5+0x344 is already set, so 0x01C93C clears the text rows 0x201/0x202
 * and the flag) then 0x01B3E0, and the 0x48-effect block at A5-0x55B8 is
 * rebuilt through 0x01754C with 0x40 entries of 0x47; the task then waits one
 * frame with Line-A 0xA010 at 0x0B66B8 (the capture's post state is taken
 * there; 0x0B66BC onwards is the next frame's body).
 * The 0x01C7AE slow path (A5+0x344 == 0: Line-A 0xA038 dispatch and the
 * 0x0A0/Multi-frame loop with 0xA010 yields) is not translated; no capture
 * reaches it (the capture pokes A5+0x344 = 1). */
#include "bb_auto.h"

/* 0x0EA2BC Line-A dispatcher for 0xA038 (same as in bb_01C6F2.c). */
static int trap_a038(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc, uint32_t args_sp)
{
    uint32_t sv_a6 = r->a[6], frame;

    r->a[7] -= 8u;
    wr16(m, r->a[7] + 0u, (uint16_t)r->sr);
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    r->d[0] = 0x00000038u;
    push_long(m, r, 0x000EA2DAu);
    if (Bb_0EE180(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, frame - 8u);
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);
    r->a[7] = args_sp;
    return 0;
}

/* ROM 0x01C93C: clear text row 0x201 (0xFFFF) and bits 0-8 of row 0x202 for
 * the 0xE0 columns, then clear A5+0x344. */
static int h_01C93C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5], a0, a1, args_sp;
    uint16_t d0, d1;

    d0 = rd16(m, a5 - 0x8000u);                /* 0x01C93C */
    d0 = rd16(m, 0x64D4u + (uint32_t)(int32_t)(int16_t)d0 * 2u); /* 0x01C940 */
    push_word(m, r, 0x0201u);                  /* 0x01C948 */
    push_word(m, r, d0);                       /* 0x01C94C */
    args_sp = r->a[7];
    if (trap_a038(m, r, 0x0001C950u, args_sp) < 0) /* 0x01C94E $a038 */
        return -1;
    r->a[7] = args_sp + 4u;                    /* 0x01C952 */
    a0 = r->d[0];                              /* 0x01C956 movea.l d0,a0 */

    d0 = rd16(m, a5 - 0x8000u);                /* 0x01C958 */
    d0 = rd16(m, 0x64D4u + (uint32_t)(int32_t)(int16_t)d0 * 2u); /* 0x01C95C */
    push_word(m, r, 0x0202u);                  /* 0x01C964 */
    push_word(m, r, d0);                       /* 0x01C968 */
    args_sp = r->a[7];
    if (trap_a038(m, r, 0x0001C96Cu, args_sp) < 0) /* 0x01C96A $a038 */
        return -1;
    r->a[7] = args_sp + 4u;                    /* 0x01C96E */
    a1 = r->d[0];                              /* 0x01C972 movea.l d0,a1 */

    d1 = 0x00DFu;                              /* 0x01C974 move.w #$df,d1 */
    do {
        wr16(m, a0, 0xFFFFu);                  /* 0x01C978 move.w #$ffff,(a0)+ */
        a0 += 2u;
        wr16(m, a1, (uint16_t)(rd16(m, a1) & 0xFE00u)); /* 0x01C97C andi.w #$fe00,(a1)+ */
        a1 += 2u;
        d1 = (uint16_t)(d1 - 1u);              /* 0x01C980 dbra d1,0x01c978 */
    } while (d1 != 0xFFFFu);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->a[0] = a0;
    r->a[1] = a1;
    wr8(m, a5 + 0x0344u, 0u);                  /* 0x01C984 clr.b $344(a5) */
    r->a[7] = sp + 4u;                         /* 0x01C988 rts */
    return 0;
}

/* ROM 0x01C7AE fast path: A5+0x344 already set -> 0x01C824 bsr 0x01C93C,
 * 0x01C828 clr.b $344(a5), 0x01C82C rts. */
static int h_01C7AE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    if (rd8(m, r->a[5] + 0x0344u) == 0u)       /* 0x01C7AE tst.b $344(a5) ; bne 0x01c824 */
        return -1;                             /* slow path, not translated */
    push_long(m, r, 0x0001C828u);              /* 0x01C824 bsr $1c93c */
    if (h_01C93C(m, r) < 0)
        return -1;
    wr8(m, r->a[5] + 0x0344u, 0u);             /* 0x01C828 clr.b $344(a5) */
    r->a[7] = sp + 4u;                         /* 0x01C82C rts */
    return 0;
}

int Bb_0B6692(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    push_long(m, r, 0x000B6698u);              /* 0x0B6692 jsr $1c7ae.l */
    if (h_01C7AE(m, r) < 0)
        return -1;
    push_long(m, r, 0x000B669Eu);              /* 0x0B6698 jsr $1b3e0.l */
    if (Bb_01B3E0(m, r) < 0)
        return -1;
    push_long(m, r, a5 - 0x55B8u);             /* 0x0B669E pea.l -$55b8(a5) */
    push_word(m, r, 0x0040u);                  /* 0x0B66A2 move.w #$40,-(a7) */
    push_word(m, r, 0x0047u);                  /* 0x0B66A6 move.w #$47,-(a7) */
    push_long(m, r, 0x000B66B0u);              /* 0x0B66AA jsr $1754c.l */
    if (Bb_01754C(m, r) < 0)
        return -1;
    r->a[7] += 8u;                             /* 0x0B66B0 lea.l $8(a7),a7 */
    /* 0x0B66B4 move.w #$2,-(a7) ; 0x0B66B8 $a010: one-frame wait; the
     * capture's post state is taken at the trap. */
    push_word(m, r, 2u);
    r->pc = 0x000B66B8u;
    return 0;
}
