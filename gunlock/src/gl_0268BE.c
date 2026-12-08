/* ROM 0x0268BE: print the 5-tile string at 0x2690A into the text column at
 * 0x61C204 (0x61C904 for player 2, whose two words above are cleared first)
 * with attribute 0x62 (0x64), then cap the column with 0xE2E6 (0xE4E6) and
 * clear the two words below it. */
#include "gl_auto.h"

/* 0x001D72 (no capture reaches it on its own): print the zero-terminated byte
 * string at A1 into the tilemap column at A0, one word per 0x80 step. */
static void sub_001D72(const f3mem_t *m, f3regs_t *r, uint32_t a0, uint32_t str)
{
    uint32_t a1 = str;

    for (;;) {
        uint8_t c = rd8(m, a1);                    /* 0x001D72 move.b (a1)+,d1 */
        a1 += 1u;
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | c;
        if (c == 0u) {                             /* 0x001D74 beq 0x1d7e */
            break;
        }
        wr16(m, a0, (uint16_t)r->d[1]);            /* 0x001D76 move.w d1,(a0) */
        a0 += 0x80u;                               /* 0x001D78 lea $80(a0),a0 */
    }
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                 /* 0x001D7E rts */
}

int Gl_0268BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];

    if (rd16(m, a4) != 0u) {                       /* 0x0268BE tst.w (a4) ; bne $268e6 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x6400u;   /* 0x0268E6 move.w #$6400,d1 */
        r->a[0] = 0x0061C904u;                     /* 0x0268EA lea $61c904,a0 */
        wr16(m, r->a[0] - 0x100u, 0u);             /* 0x0268F0 clr.w -$100(a0) */
        wr16(m, r->a[0] - 0x80u, 0u);              /* 0x0268F4 clr.w -$80(a0) */
        r->a[1] = 0x0002690Au;                     /* 0x0268F8 movea.l #$2690a,a1 */
        push_long(m, r, 0x00026904u);              /* 0x0268FE jsr $1d72 */
        sub_001D72(m, r, r->a[0], 0x0002690Au);
        wr16(m, r->a[0], 0xE4E6u);                 /* 0x026904 move.w #$e4e6,(a0) */
    } else {
        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x6200u;   /* 0x0268C2 move.w #$6200,d1 */
        r->a[0] = 0x0061C204u;                     /* 0x0268C6 lea $61c204,a0 */
        r->a[1] = 0x0002690Au;                     /* 0x0268CC movea.l #$2690a,a1 */
        push_long(m, r, 0x000268D8u);              /* 0x0268D2 jsr $1d72 */
        sub_001D72(m, r, r->a[0], 0x0002690Au);
        wr16(m, r->a[0], 0xE2E6u);                 /* 0x0268D8 move.w #$e2e6,(a0) */
        wr16(m, r->a[0] + 0x80u, 0u);              /* 0x0268DC clr.w $80(a0) */
        wr16(m, r->a[0] + 0x100u, 0u);             /* 0x0268E0 clr.w $100(a0) */
    }

    r->a[7] = sp + 4u;                             /* 0x0268E4 / 0x026908 rts */
    return 0;
}
