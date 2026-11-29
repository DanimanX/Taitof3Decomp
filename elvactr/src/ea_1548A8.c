/* ROM 0x1548A8: queue a one-shot callback record through the kernel's timer
 * list (0x000C58): entry function 0x1548C6, argument 0x51F8, kind 2.
 *
 *   1548A8  move.l #$2,-(a7) ; move.l #$51f8,-(a7) ; move.l #$1548c6,-(a7)
 *   1548BA  jsr $c58.l ; 1548C0 lea.l $c(a7),a7 ; 1548C4 rts
 *
 * 0x000C58 appends the 8-byte record {w kind, l fn, w arg} to the table at
 * 0x416000 (index = w[0x417240], 0x30 slots, w[0x417242] = 2 marks it new),
 * bumping the index; a full table answers D0 = -1. D1/D2/A0/A2 and A6 are
 * saved/restored there, so only D0 and that table change. */
#include "ea_auto.h"

/* ROM 0x000C58: (SP+4) = entry function, (SP+8) = argument word,
 * (SP+12) = kind word. D0 = 0, or -1 when the queue is full. */
static void s_000c58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];                       /* points at the return address */
    uint32_t a0 = rd32(m, sp + 4u);              /* 0x000C64 movea.l $8(a6),a0 */
    uint32_t d0 = rd32(m, sp + 8u);              /* 0x000C68 move.l $c(a6),d0 */
    uint32_t d1 = rd32(m, sp + 12u);             /* 0x000C6C move.l $10(a6),d1 */
    uint16_t d2;

    r->sr |= 0x0700u;                            /* 0x000C58 ori.w #$700,sr */
    d2 = rd16(m, 0x00417240u);                   /* 0x000C70 move.w $417240.l,d2 */

    if ((int16_t)d2 >= 0x0030) {                 /* 0x000C76 cmpi.w #$30,d2 ; bge.b $cac */
        r->d[0] = 0xFFFFFFFFu;                   /* 0x000CAC moveq #$ff,d0 */
    } else {
        uint32_t a2 = 0x00416000u + (uint32_t)(int32_t)(int16_t)(uint16_t)(d2 << 3);

        /* 0x000C7C lsl.w #$3,d2 ; 0x000C7E lea.l $416000.l,a2 ; adda.w d2,a2 */
        wr16(m, a2 + 0u, (uint16_t)d1);          /* 0x000C86 move.w d1,(a2) */
        wr32(m, a2 + 2u, a0);                    /* 0x000C88 move.l a0,$2(a2) */
        wr16(m, a2 + 6u, (uint16_t)d0);          /* 0x000C8C move.w d0,$6(a2) */
        wr16(m, 0x00417242u, 0x0002u);           /* 0x000C90 move.w #$2,$417242.l */
        wr16(m, 0x00417240u, (uint16_t)(d2 + 1u)); /* 0x000C98 addq.w #$1,$417240.l */
        r->d[0] = 0u;                            /* 0x000C9E moveq #$0,d0 */
    }
    r->sr &= 0xF0FFu;                            /* 0x000CA6 andi.w #$f0ff,sr */
    r->a[7] = sp + 4u;                           /* 0x000CAA rts */
}

int Ea_1548A8(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00000002u);                /* 0x1548A8 move.l #$2,-(a7) */
    push_long(m, r, 0x000051F8u);                /* 0x1548AE move.l #$51f8,-(a7) */
    push_long(m, r, 0x001548C6u);                /* 0x1548B4 move.l #$1548c6,-(a7) */
    push_long(m, r, 0x001548C0u);                /* 0x1548BA jsr $c58.l */
    s_000c58(m, r);

    r->a[7] += 0x000Cu;                          /* 0x1548C0 lea.l $c(a7),a7 */
    r->a[7] += 4u;                               /* 0x1548C4 rts */
    return 0;
}
