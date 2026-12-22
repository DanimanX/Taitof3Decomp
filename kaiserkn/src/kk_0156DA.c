/* ROM 0x0156DA: cancel or play attack sounds and choose animation by distance. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_0156DA(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0156FAu: goto L_0156FA;
    case 0x01570Cu: goto L_01570C;
    case 0x015714u: goto L_015714;
    case 0x015718u: goto L_015718;
    default: goto L_0156DA;
    }

L_0156DA:
    if ((rd8(m, r->a[2] + 1u) & 0x20u) != 0u) {                        /* 0x0156DA btst.b #$5, $1(a2); 0x0156E0 beq.b $156ec */
        wr8(m, r->a[2] + 1u, (uint8_t)(rd8(m, r->a[2] + 1u) & ~ 0x20u)); /* 0x0156E2 bclr.b #$5, $1(a2) */
        return leave(r, 0x0153A4u);                                    /* 0x0156E8 bra.w $153a4 */
    }
    push_long(m, r, r->d[0]);                                          /* 0x0156EC movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0xAEu);                                /* 0x0156F0 move.w #$ae, d0 */
    push_long(m, r, 0x0156FAu);                                        /* 0x0156F4 jsr $7c16.l */
    return leave(r, 0x007C16u);
L_0156FA:
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x0156FA movem.l (a7)+, d0 */
    r->a[7] += 4u;
    push_long(m, r, r->d[0]);                                          /* 0x0156FE movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x2Au);                                /* 0x015702 move.w #$2a, d0 */
    push_long(m, r, 0x01570Cu);                                        /* 0x015706 jsr $7c16.l */
    return leave(r, 0x007C16u);
L_01570C:
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x01570C movem.l (a7)+, d0 */
    r->a[7] += 4u;
    push_long(m, r, 0x015714u);                                        /* 0x015710 jsr $76f0.w */
    return leave(r, 0x0076F0u);
L_015714:
    push_long(m, r, 0x015718u);                                        /* 0x015714 jsr $7722.w */
    return leave(r, 0x007722u);
L_015718:
    if ((int16_t)r->d[0] > 0x54) {                                     /* 0x015718 cmpi.w #$54, d0; 0x01571C ble.b $15728 */
        wr16(m, r->a[2] + 0x5Au, 0x23u);                               /* 0x01571E move.w #$23, $5a(a2) */
        return leave(r, 0x005B7Au);                                    /* 0x015724 jmp $5b7a.w */
    }
    wr16(m, r->a[2] + 0x5Au, 0x19u);                                   /* 0x015728 move.w #$19, $5a(a2) */
    return leave(r, 0x005B7Au);                                        /* 0x01572E jmp $5b7a.w */
}
