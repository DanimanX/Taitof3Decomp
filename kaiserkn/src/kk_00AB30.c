/* ROM 0x00AB30: clear 14-char slot in tilemap RAM at 0x61CE52, jump to 0x00AB80, pop D0-D7, and return. */
#include "kk_auto.h"

/* ROM 0x0022B2: write inline NUL-terminated byte string at (SP) backwards as words to -(A0) and advance return PC. */
static int sub_0022B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = rd32(m, r->a[7]);                                /* 0x0022B2 movea.l (a7),a1 */
    uint32_t d6 = r->d[6];
    uint32_t a0 = r->a[0];
    uint32_t next_pc;

    for (;;) {
        uint8_t b = rd8(m, a1);                                    /* 0x0022B4 move.b (a1)+,d6 */
        a1 += 1u;
        d6 = (d6 & 0xFFFFFF00u) | b;
        if (b == 0u) {                                             /* 0x0022B6 beq.b $22bc */
            break;
        }
        a0 -= 2u;                                                  /* 0x0022B8 move.w d6,-(a0) */
        wr16(m, a0, (uint16_t)d6);
    }

    next_pc = (a1 + 1u) & ~1u;                                     /* 0x0022BC..0x0022C0 exg d6,a1 ; addq.l #1,d6 ; bclr #0,d6 */
    wr32(m, r->a[7], next_pc);                                     /* 0x0022C4 move.l d6,(a7) */
    r->a[0] = a0;
    r->a[1] = next_pc;                                             /* 0x0022C6 exg d6,a1 */
    r->d[6] = d6;
    r->a[7] += 4u;                                                 /* 0x0022C8 rts */
    return 0;
}

int Kk_00AB30(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp;
    int i;

    r->a[0] = 0x0061CE52u;                                         /* 0x00AB30 lea.l $61ce52.l,a0 */
    push_long(m, r, 0x0000AB3Au);                                  /* 0x00AB36 jsr $22b2.w ("              ") */
    sub_0022B2(m, r);

    sp = r->a[7];                                                  /* 0x00AB4A bra.b $ab80 */
    for (i = 0; i < 8; i++) {                                      /* 0x00AB80 movem.l (a7)+,d0-d7 */
        r->d[i] = rd32(m, sp);
        sp += 4u;
    }
    r->a[7] = sp + 4u;                                             /* 0x00AB84 rts */
    return 0;
}
