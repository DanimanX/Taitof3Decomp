/* ROM 0x04A572: tile (D3+1)x(D4+1) copies of block A0 into 0x611000 at (D0.w, D2.w) stepping by D6 via unrelocated 005430. */
#include "pb_auto.h"

int Pb_04A572(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1w, d2w, cnt;

    switch (r->pc) {
    case 0x0004A59Eu:
        goto L_04A59E;
    default:
        break;
    }

L_04A572:
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]); /* 0x04A572 move.w d0, d1 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);    /* 0x04A574 swap d0 */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[0]); /* 0x04A576 move.w d0, d3 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);    /* 0x04A578 swap d0 */

L_04A57A:
    r->a[7] -= 8u;                                  /* 0x04A57A movem.l d1-d2, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->d[2]);

    push_word(m, r, 0u);                            /* 0x04A57E clr.w -(a7) */
    push_word(m, r, 0u);                            /* 0x04A580 clr.w -(a7) */
    push_word(m, r, 0u);                            /* 0x04A582 clr.w -(a7) */
    push_word(m, r, (uint16_t)r->d[5]);             /* 0x04A584 move.w d5, -(a7) */

    d1w = (uint16_t)((uint16_t)r->d[1] << 2);       /* 0x04A586 asl.w #$2, d1 */
    d2w = (uint16_t)((uint16_t)r->d[2] << 7);       /* 0x04A588 asl.w #$7, d2 */
    r->d[2] = set_word(r->d[2], d2w);
    d1w = (uint16_t)(d1w + d2w);                    /* 0x04A58A add.w d2, d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)d1w;      /* 0x04A58C ext.l d1 */
    r->d[1] += 0x00611000u;                         /* 0x04A58E addi.l #$611000, d1 */

    push_long(m, r, r->d[1]);                       /* 0x04A594 move.l d1, -(a7) */
    push_long(m, r, r->a[0]);                       /* 0x04A596 move.l a0, -(a7) */
    push_long(m, r, 0x0004A59Eu);                   /* 0x04A598 jsr $5430.l */
    r->pc = 0x00005430u;
    return 0;

L_04A59E:
    r->a[7] += 16u;                                 /* 0x04A59E lea.l $10(a7), a7 */
    r->d[1] = rd32(m, r->a[7] + 0u);                /* 0x04A5A2 movem.l (a7)+, d1-d2 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[6])); /* 0x04A5A6 add.w d6, d1 */
    cnt = (uint16_t)((uint16_t)r->d[3] - 1u);       /* 0x04A5A8 dbra d3, $4a57a */
    r->d[3] = set_word(r->d[3], cnt);
    if (cnt != 0xFFFFu) {
        goto L_04A57A;
    }

    r->d[6] = (r->d[6] >> 16) | (r->d[6] << 16);    /* 0x04A5AC swap d6 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[6])); /* 0x04A5AE add.w d6, d2 */
    r->d[6] = (r->d[6] >> 16) | (r->d[6] << 16);    /* 0x04A5B0 swap d6 */
    cnt = (uint16_t)((uint16_t)r->d[4] - 1u);       /* 0x04A5B2 dbra d4, $4a572 */
    r->d[4] = set_word(r->d[4], cnt);
    if (cnt != 0xFFFFu) {
        goto L_04A572;
    }

    r->pc = rd32(m, r->a[7]);                       /* 0x04A5B6 rts */
    r->a[7] += 4u;
    return 0;
}
