/* ROM 0x0204AE: task body that steps a sprite upward by 2 px/frame for 23 frames, updating its frame via Kk_003E34 every 4th step while pausing on bit 0 of A5+0x13A9. */
#include "kk_auto.h"

int Kk_0204AE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x0204AEu: break;
    case 0x0204EAu: goto L_0204EA;
    default: return -1;
    }

    r->d[2] = rd32(m, r->a[7]); r->a[7] += 4u;                       /* 0x0204AE move.l (a7)+,d2 */
    r->d[3] = 0u;                                                    /* 0x0204B0 moveq #0,d3 */
    r->d[4] = 0u;                                                    /* 0x0204B2 moveq #0,d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | 0x000Fu;                     /* 0x0204B4 move.w #$f,d4 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | 0x0304u;                     /* 0x0204B8 move.w #$304,d5 */
    r->d[6] = 0u;                                                    /* 0x0204BC moveq #0,d6 */

L_0204BE:
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)(r->d[6] + 1u);    /* 0x0204BE addq.w #1,d6 */
    if ((int16_t)r->d[6] >= 0x18) {                                  /* 0x0204C0 cmpi.w #$18,d6; 0x0204C4 bge.b $204f6 */
        push_long(m, r, 0x000204FAu);                    /* 0x0204F6 jsr $cfe.w (task ends) */
        r->pc = 0x00000CFEu;
        return 0;
    }
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(r->d[3] + 2u);    /* 0x0204C6 addq.w #2,d3 */

L_0204C8:
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[6] & 0xFFFFu);         /* 0x0204C8 move.w d6,d0 */
    if ((r->d[0] & 1u) == 0u) {                                      /* 0x0204CA btst.b #0,d0; 0x0204CE bne.b $204e2 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] >> 2); /* 0x0204D0 lsr.w #2,d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] + 0x12A8u);      /* 0x0204D2 addi.w #$12a8,d0 */
        push_long(m, r, r->d[6]);                                    /* 0x0204D6 movem.l d2-d6,-(a7) */
        push_long(m, r, r->d[5]);
        push_long(m, r, r->d[4]);
        push_long(m, r, r->d[3]);
        push_long(m, r, r->d[2]);
        push_long(m, r, 0x000204DEu);                                /* 0x0204DA jsr $3e34.w */
        if (Kk_003E34(m, r) < 0) return -1;
        r->d[2] = rd32(m, r->a[7]); r->a[7] += 4u;                   /* 0x0204DE movem.l (a7)+,d2-d6 */
        r->d[3] = rd32(m, r->a[7]); r->a[7] += 4u;
        r->d[4] = rd32(m, r->a[7]); r->a[7] += 4u;
        r->d[5] = rd32(m, r->a[7]); r->a[7] += 4u;
        r->d[6] = rd32(m, r->a[7]); r->a[7] += 4u;
    }

    push_word(m, r, 0x0001u);                                        /* 0x0204E2 move.w #1,-(a7) */
    push_long(m, r, 0x000204EAu);                                    /* 0x0204E6 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_0204EA:
    r->a[7] += 2u;                                                   /* 0x0204EA addq.l #2,a7 */
    if ((rd8(m, a5 + 0x13A9u) & 1u) != 0u) {                         /* 0x0204EC btst.b #0,$13a9(a5); 0x0204F2 bne.b $204c8 */
        goto L_0204C8;
    }
    goto L_0204BE;                                                   /* 0x0204F4 bra.b $204be */
}
