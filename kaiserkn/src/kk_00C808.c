/* ROM 0x00C808: task segment; player 1 task entry: pops A2, tail-jumps to 0x00CCC0 if A2+0x1A != 0, else initializes P1 struct pointers/fields, optionally spawns 0x00C9A6 via 0x000C56, and yields at 0x000A86. */
#include "kk_auto.h"

int Kk_00C808(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0, a2;
    uint16_t d0w;

    switch (r->pc) {
    case 0x00C808u:
        goto L_00C808;
    case 0x00C816u:
        goto L_00C816;
    case 0x00C88Au:
        goto L_00C88A;
    default:
        return -1;
    }

L_00C808:
    a2 = rd32(m, r->a[7]);                                         /* 0x00C808 movea.l (a7)+, a2 */
    r->a[7] += 4u;
    r->a[2] = a2;
    d0w = rd16(m, a2 + 0x1Au);                                     /* 0x00C80A move.w $1a(a2), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w != 0u) {                                               /* 0x00C80E beq.b $c816 */
        r->pc = 0x00CCC0u;                                         /* 0x00C810 jmp $ccc0.l */
        return 0;
    }

L_00C816:
    a2 = r->a[2];
    wr16(m, a2 + 0x14u, 0x0006u);                                  /* 0x00C816 move.w #$6, $14(a2) */
    wr16(m, a2 + 0x08u, 0x0000u);                                  /* 0x00C81C move.w #$0, $8(a2) */
    wr16(m, a2 + 0x0Cu, 0x0300u);                                  /* 0x00C822 move.w #$300, $c(a2) */
    wr16(m, a2 + 0x12u, 0x0010u);                                  /* 0x00C828 move.w #$10, $12(a2) */
    a0 = a5 + 0x33CCu;                                             /* 0x00C82E lea.l $33cc(a5), a0 */
    wr32(m, a2 + 0x6Cu, a0);                                       /* 0x00C832 move.l a0, $6c(a2) */
    a0 = a5 + 0x35D0u;                                             /* 0x00C836 lea.l $35d0(a5), a0 */
    wr32(m, a2 + 0x70u, a0);                                       /* 0x00C83A move.l a0, $70(a2) */
    a0 = a5 + 0x378Cu;                                             /* 0x00C83E lea.l $378c(a5), a0 */
    wr32(m, a2 + 0x74u, a0);                                       /* 0x00C842 move.l a0, $74(a2) */
    a0 = a5 + 0x3948u;                                             /* 0x00C846 lea.l $3948(a5), a0 */
    wr32(m, a2 + 0x2Cu, a0);                                       /* 0x00C84A move.l a0, $2c(a2) */
    wr32(m, a0, 0u);                                               /* 0x00C84E clr.l (a0) */
    a0 = a5 + 0x3A20u;                                             /* 0x00C850 lea.l $3a20(a5), a0 */
    wr32(m, a2 + 0x30u, a0);                                       /* 0x00C854 move.l a0, $30(a2) */
    wr32(m, a0, 0u);                                               /* 0x00C858 clr.l (a0) */
    a0 = a5 + 0x3AF8u;                                             /* 0x00C85A lea.l $3af8(a5), a0 */
    wr32(m, a2 + 0xC0u, a0);                                       /* 0x00C85E move.l a0, $c0(a2) */
    wr32(m, a0, 0u);                                               /* 0x00C862 clr.l (a0) */
    a0 = a5 + 0x3BD0u;                                             /* 0x00C864 lea.l $3bd0(a5), a0 */
    wr32(m, a2 + 0xAAu, a0);                                       /* 0x00C868 move.l a0, $aa(a2) */
    r->a[0] = a0;
    if (rd8(m, a5 + 0x13CBu) != 0u) {                              /* 0x00C86C..0x00C870 tst.b $13cb(a5) ; beq.b $c882 */
        /* 0x00C872..0x00C880 (no capture reaches it yet) */
        push_long(m, r, 0x0000C9A6u);
        push_word(m, r, 3u);
        push_long(m, r, 0x0000C880u);
        if (Kk_000C56(m, r) < 0) {
            return -1;
        }
        r->a[7] += 6u;
    }
    push_word(m, r, 1u);                                           /* 0x00C882 move.w #$1, -(a7) */
    push_long(m, r, 0x0000C88Au);                                  /* 0x00C886 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_00C88A:
    r->a[7] += 2u;                                                 /* 0x00C88A addq.l #$2, a7 */
    r->a[0] = rd32(m, r->a[2] + 0x78u);                            /* 0x00C88C movea.l $78(a2), a0 */
    r->pc = r->a[0];                                               /* 0x00C890 jmp (a0) */
    return 0;
}
