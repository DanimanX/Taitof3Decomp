/* ROM 0x08C74A: clear VRAM rect at 0x61C000 using header 0x0B70E4 (when A5+0x2FE4 == 0) or 0x0B79A6 (when != 0) via 0x005654. */
#include "pb_auto.h"

/* ROM 0x005654: clear (rows+1) x (cols+1) word rectangle at dst(arg1) using [rows, cols] header at src(arg0). */
static int sub_005654(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;                        /* 0x005654 link.w a6, #$0 */
    uint32_t save_sp = a6_frame - 24u;
    uint32_t a0, a1;
    uint16_t d1w, d2w, d3w;

    wr32(m, a6_frame, r->a[6]);
    r->a[7] = save_sp;                                  /* 0x005658 movem.l d0-d3/a0-a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->a[0]);
    wr32(m, save_sp + 20u, r->a[1]);

    a0 = rd32(m, a6_frame + 8u);                        /* 0x00565C movea.l $8(a6), a0 */
    a1 = rd32(m, a6_frame + 12u);                       /* 0x005660 movea.l $c(a6), a1 */
    d3w = rd8(m, a0++);                                 /* 0x005664..0x005668 moveq #0, d3 ; move.b (a0)+, d3 */
    d1w = rd8(m, a0++);                                 /* 0x005666..0x00566A moveq #0, d1 ; move.b (a0)+, d1 */

    for (;;) {                                          /* 0x00566E..0x00567C */
        d2w = d1w;
        a0 = a1;
        for (;;) {                                      /* 0x005672..0x005674 */
            wr16(m, a0, 0u);
            a0 += 2u;
            if (d2w == 0u) {
                break;
            }
            d2w--;
        }
        a1 += 0x80u;                                    /* 0x005678 lea.l $80(a1), a1 */
        if (d3w == 0u) {
            break;
        }
        d3w--;
    }

    r->d[0] = rd32(m, save_sp + 0u);                    /* 0x005680 movem.l (a7)+, d0-d3/a0-a1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->a[0] = rd32(m, save_sp + 16u);
    r->a[1] = rd32(m, save_sp + 20u);
    r->a[6] = rd32(m, a6_frame);                        /* 0x005684 unlk a6 */
    r->a[7] = sp + 4u;                                  /* 0x005686 rts */
    return 0;
}

int Pb_08C74A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 + 0x2FE4u) == 0u) {                   /* 0x08C74A..0x08C74E tst.b $2fe4(a5) ; bne.b $8c768 */
        push_long(m, r, 0x0061C000u);                   /* 0x08C750 pea.l $61c000.l */
        push_long(m, r, 0x000B70E4u);                   /* 0x08C756 move.l #$b70e4, -(a7) */
        push_long(m, r, 0x0008C762u);                   /* 0x08C75C jsr $5654.l */
        sub_005654(m, r);
        r->a[7] += 8u;                                  /* 0x08C762 lea.l $8(a7), a7 */
    } else {
        push_long(m, r, 0x0061C000u);                   /* 0x08C768 pea.l $61c000.l */
        push_long(m, r, 0x000B79A6u);                   /* 0x08C76E move.l #$b79a6, -(a7) */
        push_long(m, r, 0x0008C77Au);                   /* 0x08C774 jsr $5654.l */
        sub_005654(m, r);
        r->a[7] += 8u;                                  /* 0x08C77A lea.l $8(a7), a7 */
    }
    r->a[7] += 4u;                                      /* 0x08C766/0x08C77E rts */
    return 0;
}
