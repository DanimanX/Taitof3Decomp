/* ROM 0x000CB0: walk the 32 sprite-record slots at 0x416180 (6 bytes each:
 * word +0 = record count, +2 = lifetime, +4 = id). For each live slot pack
 * its count records of 0x18 bytes at 0x410000 + i*0x300 into 4-byte words
 * at 0x416240 + i*0x80 (0x000CFA), queue {count, packed ptr, id} for the
 * DMA copy at 0x416000 (0x000C58), then count the lifetime down and free
 * the slot when it reaches zero.
 *
 *   000CB0  lea.l $416180.l,a1 ; lea.l $410000.l,a2 ; lea.l $416240.l,a3
 *   000CC2  moveq #$1f,d7
 *   000CC4  move.w (a1),d6 ; beq next
 *   000CC8  jsr $cfa(pc)             pack d6 records a2 -> a3
 *   000CCC  move.w $4(a1),d0 ; move.w (a1),d1
 *   000CD2  push d1 ; push d0 ; push a3 ; jsr $c58.w ; lea $c(a7),a7
 *   000CE0  subq.w #$1,$2(a1) ; bne next ; clr.w (a1)
 *   000CE8  lea $6(a1),a1 ; lea $300(a2),a2 ; lea $80(a3),a3 ; dbra d7
 *   000CF8  rts
 *
 * The only static caller is the one-shot task at 0x0106F6 (behind the
 * 0x4007AC bit 4 gate), never reached in traced play, so the slot table
 * stays dead. The capture pokes live slot words + the queue count. */
#include "ea_auto.h"

/* ROM 0x000CFA: for D6.w records of 0x18 bytes at A2: add the delta at +0xC
 * to +0, the delta at +0x10 to +4 and the delta at +0x14 to +8, then emit
 * one packed long at (A3)+ = high word of +0, low word = bits 8..23 of +4,
 * low byte = bits 23..16 of +8. D4/D5 keep the original A2/A3 and restore
 * them; D0/D1/D2 stay at the last iteration and D6 ends at 0xFFFF (dbra). */
static void ea_000CFA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2], a3 = r->a[3];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint16_t d6 = (uint16_t)(((uint16_t)r->d[6]) - 1u);

    r->d[4] = a2;                                  /* 0x000CFA move.l a2,d4 */
    r->d[5] = a3;                                  /* 0x000CFC move.l a3,d5 */

    for (;;) {
        d2 = rd32(m, a2 + 0x0Cu);                  /* 0x000D00 move.l $c(a2),d2 */
        wr32(m, a2 + 0x00u, rd32(m, a2 + 0x00u) + d2); /* 0x000D04 add.l d2,(a2) */
        d0 = rd32(m, a2 + 0x00u);                  /* 0x000D06 move.l (a2),d0 */
        d2 = rd32(m, a2 + 0x10u);                  /* 0x000D08 move.l $10(a2),d2 */
        wr32(m, a2 + 0x04u, rd32(m, a2 + 0x04u) + d2); /* 0x000D0C add.l d2,$4(a2) */
        d1 = rd32(m, a2 + 0x04u) >> 8;             /* 0x000D10..0x000D14 lsr.l #8,d1 */
        d0 = (d0 & 0xFFFF0000u) | (d1 & 0xFFFFu);  /* 0x000D16 move.w d1,d0 */
        d2 = rd32(m, a2 + 0x14u);                  /* 0x000D18 move.l $14(a2),d2 */
        wr32(m, a2 + 0x08u, rd32(m, a2 + 0x08u) + d2); /* 0x000D1C add.l d2,$8(a2) */
        d1 = rd32(m, a2 + 0x08u);                  /* 0x000D20 move.l $8(a2),d1 */
        d1 = (d1 << 16) | (d1 >> 16);              /* 0x000D24 swap d1 */
        d0 = (d0 & 0xFFFFFF00u) | (d1 & 0xFFu);    /* 0x000D26 move.b d1,d0 */
        wr32(m, a3, d0);                           /* 0x000D28 move.l d0,(a3)+ */
        a3 += 4u;
        a2 += 0x18u;                               /* 0x000D2A lea $18(a2),a2 */
        d6 = (uint16_t)(d6 - 1u);                  /* 0x000D2E dbra d6,$d00 */
        if (d6 == 0xFFFFu)
            break;
    }

    r->a[2] = r->d[4];                             /* 0x000D32 movea.l d4,a2 */
    r->a[3] = r->d[5];                             /* 0x000D34 movea.l d5,a3 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint32_t)d6;
}

/* ROM 0x000C58: append one 8-byte entry {word 0x10(a6), long 0x8(a6),
 * word 0xc(a6)} at 0x416000 + 8*count, set the pending flag 0x417242 = 2
 * and bump the word at 0x417240. Returns 0 in D0, or -1 without writing
 * when that count is already >= 0x30. D1/D2/A0/A2 and A6 are preserved
 * (movem + unlk); only D0 and the queue change. */
static void ea_000C58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];                         /* SP after the jsr pushed the return PC */
    uint32_t a0 = rd32(m, sp + 4u);                /* 0x000C64 movea.l $8(a6),a0  (arg 3 = a3) */
    uint32_t d0 = rd32(m, sp + 8u);                /* 0x000C68 move.l $c(a6),d0   (arg 2) */
    uint32_t d1 = rd32(m, sp + 12u);               /* 0x000C6C move.l $10(a6),d1  (arg 1) */
    uint16_t d2 = rd16(m, 0x417240u);              /* 0x000C70 move.w $417240.l,d2 */

    if ((int16_t)d2 >= 0x30) {                     /* 0x000C76 cmpi.w #$30,d2 ; bge $cac */
        r->d[0] = 0xFFFFFFFFu;                     /* 0x000CAC moveq #$ff,d0 */
    } else {
        uint32_t a2 = 0x416000u + (uint32_t)(uint16_t)(d2 << 3); /* 0x000C7C..0x000C84 */
        wr16(m, a2, (uint16_t)d1);                 /* 0x000C86 move.w d1,(a2) */
        wr32(m, a2 + 2u, a0);                      /* 0x000C88 move.l a0,$2(a2) */
        wr16(m, a2 + 6u, (uint16_t)d0);            /* 0x000C8C move.w d0,$6(a2) */
        wr16(m, 0x417242u, 2u);                    /* 0x000C90 move.w #$2,$417242.l */
        wr16(m, 0x417240u, (uint16_t)(d2 + 1u));   /* 0x000C98 addq.w #$1,$417240.l */
        r->d[0] = 0u;                              /* 0x000C9E moveq #$0,d0 */
    }
    r->a[7] = sp + 4u;                             /* 0x000CAA rts pops the return PC */
}

int Ea_000CB0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t d7 = 0x1Fu;

    r->a[1] = 0x416180u;                           /* 0x000CB0 lea.l $416180.l,a1 */
    r->a[2] = 0x410000u;                           /* 0x000CB6 lea.l $410000.l,a2 */
    r->a[3] = 0x416240u;                           /* 0x000CBC lea.l $416240.l,a3 */
    r->d[7] = 0x1Fu;                               /* 0x000CC2 moveq #$1f,d7 */

    for (;;) {
        uint16_t cnt = rd16(m, r->a[1]);           /* 0x000CC4 move.w (a1),d6 */
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint32_t)cnt;
        if (cnt != 0u) {                           /* 0x000CC6 beq.b $ce8 */
            push_long(m, r, 0x000CCCu);            /* 0x000CC8 jsr $cfa(pc) */
            ea_000CFA(m, r);

            r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)rd16(m, r->a[1] + 4u); /* 0x000CCC */
            r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint32_t)cnt;                   /* 0x000CD0 */

            push_long(m, r, r->d[1]);              /* 0x000CD2 move.l d1,-(a7) */
            push_long(m, r, r->d[0]);              /* 0x000CD4 move.l d0,-(a7) */
            push_long(m, r, r->a[3]);              /* 0x000CD6 move.l a3,-(a7) */
            push_long(m, r, 0x000CDCu);            /* 0x000CD8 jsr $c58.w */
            ea_000C58(m, r);
            r->a[7] += 12u;                        /* 0x000CDC lea.l $c(a7),a7 */

            {   /* 0x000CE0 subq.w #$1,$2(a1) ; 0x000CE4 bne $ce8 ; 0x000CE6 clr.w (a1) */
                uint16_t life = (uint16_t)(rd16(m, r->a[1] + 2u) - 1u);
                wr16(m, r->a[1] + 2u, life);
                if (life == 0u)
                    wr16(m, r->a[1], 0u);
            }
        }

        r->a[1] += 6u;                             /* 0x000CE8 lea.l $6(a1),a1 */
        r->a[2] += 0x300u;                         /* 0x000CEC lea.l $300(a2),a2 */
        r->a[3] += 0x80u;                          /* 0x000CF0 lea.l $80(a3),a3 */
        d7 = (uint16_t)(d7 - 1u);                  /* 0x000CF4 dbra d7,$cc4 */
        if (d7 == 0xFFFFu)
            break;
    }

    r->d[7] = 0x0000FFFFu;                         /* dbra left -1 in the low word */
    r->a[7] = sp + 4u;                             /* 0x000CF8 rts */
    return 0;
}
