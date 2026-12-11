/* ROM 0x03A6D6: cooperative task that reads an inline spawn table from *(SP)+, yields per frame via 0x0014F2 until tick <= D7, spawns via 0x03A312, and exits via 0x0016D0. */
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

int Gl_03A6D6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = rd32(m, r->a[7]);                      /* 0x03A6D6 movea.l (a7)+,a4 */
    r->a[7] += 4u;
    r->a[4] = a4;
    r->d[7] = 0xFFFFFFFFu;                               /* 0x03A6D8 moveq #$ff,d7 */

    for (;;) {
        r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] + 1u)); /* 0x03A6DA addq.w #$1,d7 */
        push_word(m, r, 1u);                             /* 0x03A6DC move.w #$1,-(a7) */
        push_long(m, r, 0x0003A6E6u);                    /* 0x03A6E0 jsr $14f2.l */
        if (Gl_0014F2(m, r) < 0 || r->pc != 0x0003A6E6u)
            return -1;
        r->a[7] += 2u;                                   /* 0x03A6E6 addq.l #$2,a7 */

        for (;;) {
            uint16_t d0w = rd16(m, r->a[4]);             /* 0x03A6E8 move.w (a4),d0 */
            uint8_t b3;
            r->d[0] = set_word(r->d[0], d0w);
            if (d0w == 0x8000u) {                        /* 0x03A6EA..0x03A6EE cmpi.w #$8000,d0 ; beq */
                push_long(m, r, 0x0003A72Cu);            /* 0x03A726 jsr $16d0.l */
                return finish_task(m, r);
            }
            if ((int16_t)d0w > (int16_t)(uint16_t)r->d[7]) { /* 0x03A6F0..0x03A6F2 cmp.w d7,d0 ; bgt */
                break;
            }
            r->a[4] += 2u;                               /* 0x03A6F4 addq.l #$2,a4 */
            b3 = rd8(m, r->a[4]++);                      /* 0x03A6F6..0x03A6F8 moveq #$0,d3 ; move.b (a4)+,d3 */
            r->d[3] = (uint32_t)b3;
            if ((int8_t)b3 >= 0) {                       /* 0x03A6FA bmi.b $3a70c */
                r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16); /* 0x03A6FC swap d3 */
                r->d[3] = (r->d[3] & 0xFFFFFF00u) | rd8(m, r->a[4]++); /* 0x03A6FE move.b (a4)+,d3 */
                r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4]); /* 0x03A700 movem.w (a4)+,d0-d2 */
                r->a[4] += 2u;
                r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4]);
                r->a[4] += 2u;
                r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4]);
                r->a[4] += 2u;
                r->d[4] = rd32(m, r->a[4]);              /* 0x03A704 move.l (a4)+,d4 */
                r->a[4] += 4u;
                push_long(m, r, 0x0003A70Au);            /* 0x03A706 jsr $3a312(pc) */
                if (Gl_03A312(m, r) < 0)
                    return -1;
            } else {
                r->d[0] = set_word(r->d[0], rd16(m, r->a[5] - 0x2967u)); /* 0x03A70C move.w -$2967(a5),d0 */
                r->d[3] &= 0xFFFFFF7Fu;                  /* 0x03A710 andi.b #$7f,d3 */
                r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16); /* 0x03A714 swap d3 */
                r->d[3] = (r->d[3] & 0xFFFFFF00u) | rd8(m, r->a[4]++); /* 0x03A716 move.b (a4)+,d3 */
                r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + rd16(m, r->a[4]))); /* 0x03A718 add.w (a4)+,d0 */
                r->a[4] += 2u;
                r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4]); /* 0x03A71A movem.w (a4)+,d1-d2 */
                r->a[4] += 2u;
                r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4]);
                r->a[4] += 2u;
                r->d[4] = rd32(m, r->a[4]);              /* 0x03A71E move.l (a4)+,d4 */
                r->a[4] += 4u;
                push_long(m, r, 0x0003A724u);            /* 0x03A720 jsr $3a312(pc) */
                if (Gl_03A312(m, r) < 0)
                    return -1;
            }                                            /* 0x03A70A/0x03A724 bra.b $3a6e8 */
        }
    }
}
