/* ROM 0x096C7C: copy length-prefixed byte packet at A0 into sound DPRAM 0xC00000 ring buffer via 0x096EBC. */
#include "kk_auto.h"

/* ROM 0x096EBC: copy (A0)+ count bytes from A0 into DPRAM ring A1 + (D1.w & 0x3FF). */
static int sKk_096EBC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d0w = (uint16_t)rd8(m, a0);                           /* 0x096EBC..0x096EBE moveq #$0,d0 ; move.b (a0)+,d0 */
    a0 += 1u;

    for (;;) {                                                     /* 0x096EC0 bra.b $96ecc */
        d0w = (uint16_t)(d0w - 1u);                                /* 0x096ECC dbra d0,$96ec2 */
        if (d0w == 0xFFFFu) {
            break;
        }
        wr8(m, a1 + (uint32_t)(int32_t)(int16_t)d1w, rd8(m, a0));  /* 0x096EC2 move.b (a0)+,(a1,d1.w) */
        a0 += 1u;
        d1w = (uint16_t)((d1w + 1u) & 0x03FFu);                    /* 0x096EC6..0x096EC8 addq.w #$1,d1 ; andi.w #$3ff,d1 */
    }

    r->a[0] = a0;
    r->d[0] = 0x0000FFFFu;
    r->d[1] = set_word(r->d[1], d1w);
    r->a[7] += 4u;                                                 /* 0x096ED0 rts */
    return 0;
}

int Kk_096C7C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a1 = 0x00C00000u;                                     /* 0x096C80 lea.l $c00000.l,a1 */
    uint16_t d1w = (uint16_t)(rd16(m, a1 + 0x0480u) >> 1);         /* 0x096C86..0x096C8A move.w $480(a1),d1 ; lsr.w #$1,d1 */

    r->a[7] = sp - 20u;                                            /* 0x096C7C movem.l d0-d1/a0-a2,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[1]);
    wr32(m, r->a[7] + 16u, r->a[2]);

    r->a[1] = a1;
    r->d[1] = set_word(r->d[1], d1w);
    push_long(m, r, 0x00096C90u);                                  /* 0x096C8C bsr.w $96ebc */
    sKk_096EBC(m, r);

    d1w = (uint16_t)((uint16_t)r->d[1] << 1);                      /* 0x096C90 add.w d1,d1 */
    wr16(m, a1 + 0x0480u, d1w);                                    /* 0x096C92 move.w d1,$480(a1) */

    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x096C96 movem.l (a7)+,d0-d1/a0-a2 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[2] = rd32(m, r->a[7] + 16u);
    r->a[7] = sp + 4u;                                             /* 0x096C9A rts */
    return 0;
}
