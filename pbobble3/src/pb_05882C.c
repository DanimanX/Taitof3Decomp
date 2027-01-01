/* ROM 0x05882C: compute sprite flip/position/frame args from object+0x4->+0x4 and call 0x12BD1E (dead code; callee 0x12BD1E holds ROM data, captured segment-by-segment). */
#include "pb_auto.h"

int Pb_05882C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 32u;
    uint32_t a0 = r->a[0];
    uint32_t d0 = r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d2w = (uint16_t)r->d[2];
    uint16_t d3w = (uint16_t)r->d[3];
    uint16_t d4w = (uint16_t)r->d[4];
    uint16_t d5w;
    uint16_t d6w = (uint16_t)r->d[6];
    uint16_t w;

    /* Game never calls 0x05882C or resumes past 0x12BD1E; segment entry 0x05888C is for capture coverage. */
    switch (r->pc) {
    case 0x0005888Cu: goto L_05888C;
    default: break;
    }

    r->a[7] = save_sp;                              /* 0x05882C movem.l d0-d5/a0-a1, -(a7) */
    wr32(m, save_sp + 0u, d0);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->d[5]);
    wr32(m, save_sp + 24u, a0);
    wr32(m, save_sp + 28u, r->a[1]);

    a0 = rd32(m, a0 + 4u);                          /* 0x058830 movea.l $4(a0), a0 */
    a0 = rd32(m, a0 + 4u);                          /* 0x058834 movea.l $4(a0), a0 */
    d5w = rd16(m, a0 + 8u);                         /* 0x058838 move.w $8(a0), d5 */
    d0 = set_word(d0, (uint16_t)(d0 & 1u));         /* 0x05883C andi.w #$1, d0 */
    d5w ^= (uint16_t)d0;                            /* 0x058840 eor.w d0, d5 */
    d6w = (uint16_t)(d6w + rd16(m, a0 + 0x0Au));    /* 0x058842 add.w $a(a0), d6 */

    if ((d5w & 1u) == 0u) {                         /* 0x058846..0x05884A btst.b #$0, d5 ; bne.b $58852 */
        d1w = (uint16_t)(d1w + rd16(m, a0 + 4u));   /* 0x05884C add.w $4(a0), d1 */
        goto L_058856;                              /* 0x058850 bra.b $58856 */
    } else {
        d1w = (uint16_t)(d1w - rd16(m, a0 + 4u));   /* 0x058852 sub.w $4(a0), d1 */
    }
L_058856:
    d2w = (uint16_t)(d2w + rd16(m, a0 + 6u));       /* 0x058856 add.w $6(a0), d2 */

    a0 = rd32(m, a0);                               /* 0x05885A movea.l (a0), a0 */
    w = (uint16_t)rd8(m, a0 + 1u);                  /* 0x05885C..0x058860 move.b $1(a0), d0 ; andi.w #$ff, d0 */
    w = (uint16_t)((uint16_t)(w + 1u) << 3);        /* 0x058864..0x058866 addq.w #$1, d0 ; lsl.w #$3, d0 */
    d1w = (uint16_t)(d1w - w);                      /* 0x058868 sub.w d0, d1 */

    w = (uint16_t)rd8(m, a0);                       /* 0x05886A..0x05886C move.b (a0), d0 ; andi.w #$ff, d0 */
    w = (uint16_t)((uint16_t)(w + 1u) << 4);        /* 0x058870..0x058872 addq.w #$1, d0 ; lsl.w #$4, d0 */
    d2w = (uint16_t)(d2w - w);                      /* 0x058874 sub.w d0, d2 */
    d0 = set_word(d0, w);

    r->d[0] = d0;
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->d[5] = set_word(r->d[5], d5w);
    r->d[6] = set_word(r->d[6], d6w);
    r->a[0] = a0;

    push_word(m, r, d3w);                           /* 0x058876 move.w d3, -(a7) */
    push_word(m, r, d4w);                           /* 0x058878 move.w d4, -(a7) */
    push_word(m, r, d5w);                           /* 0x05887A move.w d5, -(a7) */
    push_word(m, r, 0u);                            /* 0x05887C move.w #$0, -(a7) */
    push_word(m, r, d2w);                           /* 0x058880 move.w d2, -(a7) */
    push_word(m, r, d1w);                           /* 0x058882 move.w d1, -(a7) */
    push_long(m, r, a0);                            /* 0x058884 move.l a0, -(a7) */
    push_long(m, r, 0x0005888Cu);                   /* 0x058886 jsr $12bd1e.l (ROM data table, not code) */
    r->pc = 0x0012BD1Eu;
    return 0;

L_05888C:
    r->a[7] += 16u;                                 /* 0x05888C lea.l $10(a7), a7 */
    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x058890 movem.l (a7)+, d0-d5/a0-a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->a[0] = rd32(m, r->a[7] + 24u);
    r->a[1] = rd32(m, r->a[7] + 28u);
    r->a[7] += 32u;
    r->pc = rd32(m, r->a[7]);                       /* 0x058894 rts */
    r->a[7] += 4u;
    return 0;
}
