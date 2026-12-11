/* ROM 0x03A72C: cooperative task that reads an inline scroll-threshold spawn table from *(SP)+, yields via 0x0014F2, spawns via 0x03A312, and exits via 0x0016D0. */
#include "gl_auto.h"

/* ROM 0x0016D0: release the current task and resume the scheduler. */
static int finish_task(const f3mem_t *m, f3regs_t *r)
{
    r->a[6] = rd32(m, 0x413000u);                        /* 0x0016D0 movea.l $413000.l,a6 */
    wr16(m, r->a[6] - 2u, 0u);                          /* 0x0016D6 clr.w -$2(a6) */
    for (;;) {                                           /* 0x0016DA bra.w $1512 */
        r->a[6] += 0x1FEu;                               /* 0x001512 lea.l $1fe(a6),a6 */
        if (r->a[6] >= 0x413000u) {                      /* 0x001516..0x00151C cmpa.l #$413000,a6 ; bcs */
            r->a[7] = rd32(m, 0x413004u);                /* 0x001520 movea.l $413004.l,a7 */
            break;
        }
        /* 0x0014B6..0x0014F0 (no capture reaches it yet, not counted) */
        uint16_t status = rd16(m, r->a[6]);
        r->a[6] += 2u;
        r->d[1] = set_word(r->d[1], status);
        if ((status & 0x8000u) == 0u)
            continue;
        return -1;
    }

    r->sr &= 0xF0FFu;                                    /* 0x001526 andi.w #$f0ff,sr */
    r->pc = rd32(m, r->a[7]) & 0xFFFFFFu;                /* 0x00152A rts */
    r->a[7] += 4u;
    return 0;
}

int Gl_03A72C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = rd32(m, r->a[7]);                      /* 0x03A72C movea.l (a7)+,a4 */
    r->a[7] += 4u;
    r->d[7] = set_word(r->d[7], rd16(m, a4));            /* 0x03A72E move.w (a4)+,d7 */
    a4 += 2u;
    r->a[4] = a4;
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] + 0x0100u)); /* 0x03A730 addi.w #$100,d7 */

    for (;;) {
        uint32_t d6;
        int32_t prod;
        push_word(m, r, 1u);                             /* 0x03A734 move.w #$1,-(a7) */
        push_long(m, r, 0x0003A73Eu);                    /* 0x03A738 jsr $14f2.l */
        if (Gl_0014F2(m, r) < 0 || r->pc != 0x0003A73Eu)
            return -1;
        r->a[7] += 2u;                                   /* 0x03A73E addq.l #$2,a7 */

        d6 = rd32(m, r->a[5] - 0x2964u);                 /* 0x03A740 move.l -$2964(a5),d6 */
        r->d[6] = d6;
        if (d6 == 0u) {                                  /* 0x03A744 beq.b $3a78a */
            /* 0x03A744 (no capture reaches it yet, not counted) */
            return -1;
        }
        d6 = (uint32_t)((int32_t)d6 >> 8);               /* 0x03A746 asr.l #$8,d6 */
        prod = (int32_t)(int16_t)(uint16_t)r->d[7] * 0xC0; /* 0x03A748..0x03A74A move.w d7,d0 ; muls.w #$c0,d0 */
        r->d[0] = (uint32_t)(prod >> 8);                 /* 0x03A74E asr.l #$8,d0 */
        r->d[6] = set_word(d6, (uint16_t)(d6 + (uint16_t)r->d[0])); /* 0x03A750 add.w d0,d6 */

        for (;;) {
            uint16_t sentinel = rd16(m, r->a[4]);        /* 0x03A752 cmpi.w #$8000,(a4) */
            uint32_t d0;
            if (sentinel == 0x8000u) {                   /* 0x03A756 beq.b $3a78a */
                push_long(m, r, 0x0003A790u);            /* 0x03A78A jsr $16d0.l */
                return finish_task(m, r);
            }
            if ((int16_t)(uint16_t)r->d[6] < (int16_t)rd16(m, r->a[4] + 4u)) {
                /* 0x03A758..0x03A75C (no capture reaches it yet, not counted) */
                return -1;
            }
            r->d[3] = (uint32_t)rd8(m, r->a[4]++);       /* 0x03A75E..0x03A760 moveq #$0,d3 ; move.b (a4)+,d3 */
            r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16); /* 0x03A762 swap d3 */
            r->d[3] = (r->d[3] & 0xFFFFFF00u) | rd8(m, r->a[4]++); /* 0x03A764 move.b (a4)+,d3 */
            r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4]); /* 0x03A766 movem.w (a4)+,d0-d1 */
            r->a[4] += 2u;
            r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4]);
            r->a[4] += 2u;
            r->d[2] = set_word(r->d[2], (uint16_t)(r->d[7] - 0x0100u)); /* 0x03A76A..0x03A76C */
            r->d[4] = rd32(m, r->a[4]);                  /* 0x03A770 move.l (a4)+,d4 */
            r->a[4] += 4u;
            push_long(m, r, 0x0003A776u);                /* 0x03A772 jsr $3a312(pc) */
            if (Gl_03A312(m, r) < 0)
                return -1;
            if (r->a[1] == 0u) {                         /* 0x03A776 beq.b $3a752 */
                /* 0x03A776 (no capture reaches it yet, not counted) */
                return -1;
            }
            d0 = rd32(m, r->a[1] + 0x0Cu);               /* 0x03A778 move.l $c(a1),d0 */
            wr32(m, r->a[1] + 0x14u, d0);                /* 0x03A77C move.l d0,$14(a1) */
            d0 -= rd32(m, r->a[5] - 0x2964u);            /* 0x03A780 sub.l -$2964(a5),d0 */
            r->d[0] = d0;
            wr32(m, r->a[1] + 0x0Cu, d0);                /* 0x03A784 move.l d0,$c(a1) */
        }                                                /* 0x03A788 bra.b $3a752 */
    }
}
