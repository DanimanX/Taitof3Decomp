/* ROM 0x03A67C: cooperative task that reads an inline scroll-threshold spawn table from *(SP)+, yields via 0x0014F2 until scroll >= threshold, spawns via 0x03A312, and exits via 0x0016D0. */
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

int Gl_03A67C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = rd32(m, r->a[7]);                      /* 0x03A67C movea.l (a7)+,a4 */
    r->a[7] += 4u;
    r->a[4] = a4;

    for (;;) {
        uint32_t d1;
        uint16_t d0w;
        uint8_t b3;

        push_word(m, r, 1u);                             /* 0x03A67E move.w #$1,-(a7) */
        push_long(m, r, 0x0003A688u);                    /* 0x03A682 jsr $14f2.l */
        if (Gl_0014F2(m, r) < 0 || r->pc != 0x0003A688u)
            return -1;
        r->a[7] += 2u;                                   /* 0x03A688 addq.l #$2,a7 */

        for (;;) {
            d1 = rd32(m, r->a[5] - 0x2964u);             /* 0x03A68A move.l -$2964(a5),d1 */
            r->d[1] = d1;
            if (d1 == 0u) {                              /* 0x03A68E beq.b $3a6d0 */
                /* 0x03A68E (no capture reaches it yet, not counted) */
                push_long(m, r, 0x0003A6D6u);
                return finish_task(m, r);
            }
            d0w = rd16(m, r->a[4]);                      /* 0x03A690 move.w (a4),d0 */
            r->d[0] = set_word(r->d[0], d0w);
            if (d0w == 0x8000u) {                        /* 0x03A692..0x03A696 cmpi.w #$8000,d0 ; beq */
                push_long(m, r, 0x0003A6D6u);            /* 0x03A6D0 jsr $16d0.l */
                return finish_task(m, r);
            }
            d1 = (uint32_t)((int32_t)d1 >> 8);           /* 0x03A698 asr.l #$8,d1 */
            r->d[1] = d1;
            if ((int16_t)d0w > (int16_t)(uint16_t)d1) {  /* 0x03A69A..0x03A69C cmp.w d1,d0 ; bgt */
                /* 0x03A69C (no capture reaches it yet, not counted) */
                break;
            }

            r->a[4] += 2u;                               /* 0x03A69E addq.l #$2,a4 */
            b3 = rd8(m, r->a[4]++);                      /* 0x03A6A0..0x03A6A2 moveq #$0,d3 ; move.b (a4)+,d3 */
            r->d[3] = (uint32_t)b3;
            if ((int8_t)b3 >= 0) {                       /* 0x03A6A4 bmi.b $3a6b6 */
                r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16); /* 0x03A6A6 swap d3 */
                r->d[3] = (r->d[3] & 0xFFFFFF00u) | rd8(m, r->a[4]++); /* 0x03A6A8 move.b (a4)+,d3 */
                r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4]); /* 0x03A6AA movem.w (a4)+,d0-d2 */
                r->a[4] += 2u;
                r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4]);
                r->a[4] += 2u;
                r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4]);
                r->a[4] += 2u;
                r->d[4] = rd32(m, r->a[4]);              /* 0x03A6AE move.l (a4)+,d4 */
                r->a[4] += 4u;
                push_long(m, r, 0x0003A6B4u);            /* 0x03A6B0 jsr $3a312(pc) */
                if (Gl_03A312(m, r) < 0)
                    return -1;
            } else {
                r->d[0] = set_word(r->d[0], rd16(m, r->a[5] - 0x2967u)); /* 0x03A6B6 move.w -$2967(a5),d0 */
                r->d[3] &= 0xFFFFFF7Fu;                  /* 0x03A6BA andi.b #$7f,d3 */
                r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16); /* 0x03A6BE swap d3 */
                r->d[3] = (r->d[3] & 0xFFFFFF00u) | rd8(m, r->a[4]++); /* 0x03A6C0 move.b (a4)+,d3 */
                r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + rd16(m, r->a[4]))); /* 0x03A6C2 add.w (a4)+,d0 */
                r->a[4] += 2u;
                r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4]); /* 0x03A6C4 movem.w (a4)+,d1-d2 */
                r->a[4] += 2u;
                r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4]);
                r->a[4] += 2u;
                r->d[4] = rd32(m, r->a[4]);              /* 0x03A6C8 move.l (a4)+,d4 */
                r->a[4] += 4u;
                push_long(m, r, 0x0003A6CEu);            /* 0x03A6CA jsr $3a312(pc) */
                if (Gl_03A312(m, r) < 0)
                    return -1;
            }                                            /* 0x03A6B4/0x03A6CE bra.b $3a68a */
        }
    }
}
