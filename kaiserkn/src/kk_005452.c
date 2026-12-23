/* ROM 0x005452: task-body segment; yield 2 frames at 0x000A86, then loop back to 0x0053C8 (dbra D7) or return. */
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

int Kk_005452(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d7w;

    switch (r->pc) {
    case 0x00005452u:
        goto L_005452;
    case 0x0000545Au:
        goto L_00545A;
    case 0x00005460u:
        r->pc = rd32(m, r->a[7]);                                  /* 0x005460 rts: end of the message */
        r->a[7] += 4u;
        return 0;
    default:
        return -1;
    }

L_005452:
    push_word(m, r, 0x0002u);                                      /* 0x005452 move.w #$2,-(a7) */
    push_long(m, r, 0x0000545Au);                                  /* 0x005456 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;

L_00545A:
    r->a[7] += 2u;                                                 /* 0x00545A addq.l #$2,a7 */
    d7w = (uint16_t)((uint16_t)r->d[7] - 1u);                      /* 0x00545C dbra d7,$53c8 */
    r->d[7] = set_word(r->d[7], d7w);
    if (d7w != 0xFFFFu) {
        r->d[6] = set_word(r->d[6], 0x8D00u);                      /* 0x0053C8 move.w #$8d00,d6 */
        r->a[0] = 0x0061C93Au;                                     /* 0x0053CC lea.l $61c93a.l,a0 */
        push_long(m, r, 0x000053D6u);                              /* 0x0053D2 jsr $22b2.w ("ANOTHER CHALLENGER") */
        sub_0022B2(m, r);
        r->a[0] = 0x0061C83Au;                                     /* 0x0053EA lea.l $61c83a.l,a0 */
        push_long(m, r, 0x000053F4u);                              /* 0x0053F0 jsr $22b2.w ("     APPEARS!     ") */
        sub_0022B2(m, r);
        push_word(m, r, 0x0002u);                                  /* 0x005408 move.w #$2,-(a7) */
        push_long(m, r, 0x00005410u);                              /* 0x00540C jsr $a86.w */
        r->pc = 0x00000A86u;
        return 0;
    }

    r->pc = 0x00005460u;                                           /* exit boundary */
    return 0;
}
