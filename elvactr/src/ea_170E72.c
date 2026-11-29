/* ROM 0x170E72: queue two banks of sprite blocks. The first loop walks the
 * (long pointer, word offset) table at 0x170EC4 and queues each block as type
 * 0x4000 + offset with height 0x20; the second loop does the same for the
 * table at 0x170F1A with the offset alone as the type. Both tables end with a
 * negative long (0xFFFF0001 / 0xFFFF0000), which leaves D0 holding it and A0
 * just past it.
 *
 *   170E72  A0 = 0x170EC4 ; D0 = (A0)+ ; bmi second bank
 *   170E7E  D1 = 0x4000 + (A0)+ ; 0x000C58(D0, D1, 0x20) ; bra
 *   170E9C  A0 = 0x170F1A ; D0 = (A0)+ ; bmi done
 *   170EA8  D1 = 0 + (A0)+ ; 0x000C58(D0, D1, 0x20) ; bra
 *   170EC2  rts */
#include "ea_auto.h"

/* 0x000C58: append one draw block to the 0x30-entry queue at 0x417240. The
 * arguments are 4(SP) = block, 8(SP) = type, 0xC(SP) = height; D0 = 0, or
 * -1 when the queue is full. D1, D2, A0 and A2 are saved and restored, and
 * the IPL mask is raised for the append and restored afterwards. */
static void sub_c58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = rd32(m, r->a[7] + 4u);             /* 0x000C64 movea.l $8(a6),a0 */
    uint32_t d0 = rd32(m, r->a[7] + 8u);             /* 0x000C68 move.l $c(a6),d0 */
    uint32_t d1 = rd32(m, r->a[7] + 12u);            /* 0x000C6C move.l $10(a6),d1 */
    uint16_t d2 = rd16(m, 0x00417240u);              /* 0x000C70 */
    uint32_t d1s = r->d[1], d2s = r->d[2];
    uint32_t a0s = r->a[0], a2s = r->a[2];

    /* 0x000C58 ori.w #$700,sr ... 0x000CAA andi.w #$f0ff,sr */
    r->sr = (uint16_t)((r->sr | 0x0700u) & 0xF0FFu);

    if ((int16_t)d2 >= 0x0030) {                     /* 0x000C76 bge 0x000CAC */
        r->d[0] = 0xFFFFFFFFu;                       /* 0x000CAC moveq #$ff,d0 */
    } else {
        uint32_t a2 = 0x00416000u + (uint32_t)(uint16_t)(d2 << 3); /* 0x000C7C..84 */

        wr16(m, a2, (uint16_t)d1);                   /* 0x000C86 move.w d1,(a2) */
        wr32(m, a2 + 2u, a0);                        /* 0x000C88 move.l a0,2(a2) */
        wr16(m, a2 + 6u, (uint16_t)d0);              /* 0x000C8C move.w d0,6(a2) */
        wr16(m, 0x00417242u, 0x0002u);               /* 0x000C90 */
        wr16(m, 0x00417240u, (uint16_t)(d2 + 1u));   /* 0x000C98 addq.w #1 */
        r->d[0] = 0u;                                /* 0x000C9E moveq #$0,d0 */
    }

    r->d[1] = d1s;                                   /* 0x000CA0 movem.l (a7)+ */
    r->d[2] = d2s;
    r->a[0] = a0s;
    r->a[2] = a2s;
    r->a[7] += 4u;                                   /* 0x000CAA rts */
}

int Ea_170E72(const f3mem_t *m, f3regs_t *r)
{
    uint32_t e = r->a[7];
    uint32_t a0, d0, d1;

    /* 0x170E72: the 0x4000-offset bank */
    a0 = 0x00170EC4u;                                /* lea.l $170ec4(pc),a0 */
    for (;;) {
        d0 = rd32(m, a0);                            /* 0x170E78 move.l (a0)+,d0 */
        a0 += 4u;
        r->d[0] = d0;
        if ((int32_t)d0 < 0)                         /* 0x170E7A bmi.w */
            break;
        d1 = 0x00004000u;                            /* 0x170E7E move.l #$4000,d1 */
        d1 = set_word(d1, (uint16_t)(0x4000u + rd16(m, a0))); /* 0x170E84 add.w (a0)+,d1 */
        a0 += 2u;
        r->d[1] = d1;
        push_long(m, r, 0x20u);                      /* 0x170E86 move.l #$20,-(a7) */
        push_long(m, r, d1);                         /* 0x170E8C */
        push_long(m, r, d0);                         /* 0x170E8E */
        push_long(m, r, 0x170E96u);                  /* 0x170E90 jsr $c58.l */
        sub_c58(m, r);
        r->a[7] += 0x0Cu;                            /* 0x170E96 lea $c(a7),a7 */
    }

    /* 0x170E9C: the plain bank */
    a0 = 0x00170F1Au;                                /* lea.l $170f1a(pc),a0 */
    for (;;) {
        d0 = rd32(m, a0);                            /* 0x170EA2 move.l (a0)+,d0 */
        a0 += 4u;
        r->d[0] = d0;
        if ((int32_t)d0 < 0)                         /* 0x170EA4 bmi.w */
            break;
        d1 = 0x00000000u;                            /* 0x170EA8 moveq #$0,d1 */
        d1 = set_word(d1, rd16(m, a0));              /* 0x170EAA add.w (a0)+,d1 */
        a0 += 2u;
        r->d[1] = d1;
        push_long(m, r, 0x20u);                      /* 0x170EAC move.l #$20,-(a7) */
        push_long(m, r, d1);                         /* 0x170EB2 */
        push_long(m, r, d0);                         /* 0x170EB4 */
        push_long(m, r, 0x170EBCu);                  /* 0x170EB6 jsr $c58.l */
        sub_c58(m, r);
        r->a[7] += 0x0Cu;                            /* 0x170EBC lea $c(a7),a7 */
    }

    r->a[0] = a0;                                    /* A0 is left past the terminator */
    r->a[7] = e + 4u;                                /* 0x170EC2 rts */
    return 0;
}
