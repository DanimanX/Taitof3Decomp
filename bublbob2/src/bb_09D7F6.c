/* ROM 0x09D7F6: task continuation after the Line-A 0xA010 yield at 0x09D7F4 —
 * 0x01C98A blanks the two text rows 0x201/0x202 (0xBBBB and |0x1FF), then,
 * when A5+0x21C is zero or A5-0x326B is 2, sprite/tile 0x90 is written to
 * A5+0x20C8 and 0x045B5C is called; afterwards the task waits five frames
 * with Line-A 0xA010 at 0x09D828 (the capture's post state is taken there).
 * (0x09D82C onwards — the endless 0x01C98A / 0x00A894 wait loop — belongs to
 * later frames and no capture reaches it.) */
#include "bb_auto.h"

/* 0x0EA2BC Line-A dispatcher for 0xA038 (same as in bb_01C6F2.c): the column
 * is at A6+0xC, the row at A6+0xE; the text RAM address comes back in D0. */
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

/* ROM 0x01C98A: blank text row 0x201 (0xBBBB) and set bits 0-8 of row 0x202
 * for the 0xE0 columns of the current screen, then clear A5+0x344. */
static int h_01C98A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5], a0, a1, args_sp;
    uint16_t d0, d1;

    d0 = rd16(m, a5 - 0x8000u);                /* 0x01C98A move.w -$8000(a5),d0 */
    d0 = rd16(m, 0x64D4u + (uint32_t)(int32_t)(int16_t)d0 * 2u); /* 0x01C98E */
    push_word(m, r, 0x0201u);                  /* 0x01C996 move.w #$201,-(a7) */
    push_word(m, r, d0);                       /* 0x01C99A move.w d0,-(a7) */
    args_sp = r->a[7];
    if (trap_a038(m, r, 0x0001C99Eu, args_sp) < 0) /* 0x01C99C $a038 */
        return -1;
    r->a[7] = args_sp + 4u;                    /* 0x01C9A0 adda.w #$4,a7 */
    a0 = r->d[0];                              /* 0x01C9A4 movea.l d0,a0 */

    d0 = rd16(m, a5 - 0x8000u);                /* 0x01C9A6 */
    d0 = rd16(m, 0x64D4u + (uint32_t)(int32_t)(int16_t)d0 * 2u); /* 0x01C9AA */
    push_word(m, r, 0x0202u);                  /* 0x01C9B2 move.w #$202,-(a7) */
    push_word(m, r, d0);                       /* 0x01C9B6 move.w d0,-(a7) */
    args_sp = r->a[7];
    if (trap_a038(m, r, 0x0001C9BAu, args_sp) < 0) /* 0x01C9B8 $a038 */
        return -1;
    r->a[7] = args_sp + 4u;                    /* 0x01C9BC adda.w #$4,a7 */
    a1 = r->d[0];                              /* 0x01C9C0 movea.l d0,a1 */

    d1 = 0x00DFu;                              /* 0x01C9C2 move.w #$df,d1 */
    do {
        wr16(m, a0, 0xBBBBu);                  /* 0x01C9C6 move.w #$bbbb,(a0)+ */
        a0 += 2u;
        wr16(m, a1, (uint16_t)(rd16(m, a1) | 0x01FFu)); /* 0x01C9CA ori.w #$1ff,(a1)+ */
        a1 += 2u;
        d1 = (uint16_t)(d1 - 1u);              /* 0x01C9CE dbra d1,0x01c9c6 */
    } while (d1 != 0xFFFFu);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->a[0] = a0;
    r->a[1] = a1;
    wr8(m, a5 + 0x0344u, 0u);                  /* 0x01C9D2 clr.b $344(a5) */
    r->a[7] = sp + 4u;                         /* 0x01C9D6 rts */
    return 0;
}

int Bb_09D7F6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[7] += 2u;                             /* 0x09D7F6 addq.l #$2,a7 */
    push_long(m, r, 0x0009D7FEu);              /* 0x09D7F8 jsr $1c98a.l */
    if (h_01C98A(m, r) < 0)
        return -1;

    if (rd8(m, a5 + 0x021Cu) != 0u &&         /* 0x09D7FE tst.b $21c(a5) ; 0x09D806 beq */
        rd8(m, a5 - 0x326Bu) != 2u)            /* 0x09D808 cmpi.b #$2,-$326b(a5) */
        goto wait;                             /* 0x09D812 bne 0x09D824 */
    wr16(m, a5 + 0x20C8u, 0x0090u);            /* 0x09D814 move.w #$90,$20c8(a5) */
    push_long(m, r, 0x0009D824u);              /* 0x09D81E jsr $45b5c.l */
    if (Bb_045B5C(m, r) < 0)
        return -1;
wait:
    /* 0x09D824 move.w #$5,-(a7) ; 0x09D828 $a010: five-frame wait; the
     * capture's post state is taken at the trap. */
    push_word(m, r, 5u);
    r->pc = 0x0009D828u;
    return 0;
}
