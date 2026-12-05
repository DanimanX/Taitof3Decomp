/* ROM 0x001354: stage-start task body — 0x01C93C clears the two text rows
 * 0x201/0x202 (0xFFFF and &~0x1FF), then the sprite set of the descriptor at
 * 0x0004B556 is (re)loaded through 0x00CFE6.  Afterwards the task queues
 * 0x01C87E through Line-A 0xA011 and waits 0x3C frames (0x137E), releases the
 * 0x344 flag, queues 0x01C7AE and yields again — those later frames are not
 * part of the 32-byte body and no capture reaches them; the capture ends at
 * the A011 trap at 0x001374. */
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

/* ROM 0x01C93C: clear text row 0x201 (0xFFFF) and the bits 0-8 of row 0x202
 * for the 0xE0 columns, then clear A5+0x344. */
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

int Bb_001354(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0000135Au);              /* 0x001354 jsr $1c93c.l */
    if (h_01C93C(m, r) < 0)
        return -1;
    r->a[0] = 0x0004B556u;                     /* 0x00135A lea $4b556.l,a0 */
    push_long(m, r, 0x00001366u);              /* 0x001360 jsr $cfe6.l */
    if (Bb_00CFE6(m, r) < 0)
        return -1;
    push_word(m, r, 0x000Cu);                  /* 0x001366 move.w #$c,-(a7) */
    push_word(m, r, 1u);                       /* 0x00136A move.w #$1,-(a7) */
    push_long(m, r, 0x0001C87Eu);              /* 0x00136E pea.l $1c87e.l */
    /* 0x001374 $a011: the capture's post state is taken at the trap. */
    r->pc = 0x00001374u;
    return 0;
}
