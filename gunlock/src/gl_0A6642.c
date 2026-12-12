/* ROM 0x0A6642: per-frame queue builder - folds a table at 0xA6D68 into two 16-bit
 * accumulators at A2-0x2C/A2-0x2E and emits one 20-byte record per pass via 0x02CE84,
 * then adds 0x2001 to the long counter at A2-0x0C. */
#include "gl_auto.h"

/* 0x02CE84: append one 20-byte record at the write pointer kept in A5-0x199C
 * (bumping the word counter at A5-0x1998); once the pointer reaches 0x406B6A the
 * queue is "full" and D0/D1/D2 are clamped instead. */
static void Sub_02CE84(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = rd32(m, a5 - 0x199Cu);              /* 0x02CE84 movea.l -$199c(a5),a1 */

    if (a1 >= 0x00406B6Au) {                          /* 0x02CE88 cmpa.l #$406b6a,a1 ; bcc.b */
        r->d[0] = 0x000007FFu;                        /* 0x02CEB6 move.w #$7ff,d0 */
        r->d[1] = 0x000007FFu;                        /* 0x02CEBA move.w #$7ff,d1 */
        r->d[2] = 0x0000FFFFu;                        /* 0x02CEBE move.w #$ffff,d2 */
        r->a[7] += 4u;                                /* 0x02CEC2 rts */
        return;
    }

    wr16(m, a5 - 0x1998u,                             /* 0x02CE90 addq.w #1,-$1998(a5) */
         (uint16_t)(rd16(m, a5 - 0x1998u) + 1u));
    r->d[0] -= rd32(m, a5 - 0x2968u);                 /* 0x02CE94 sub.l -$2968(a5),d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);      /* 0x02CE98 asr.l #8,d0 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 8);      /* 0x02CE9A asr.l #8,d1 */

    wr16(m, a1 + 0u, 0u);                             /* 0x02CE9C clr.w (a1)+ */
    wr16(m, a1 + 2u, 0u);                             /* 0x02CE9E clr.w (a1)+ */
    wr16(m, a1 + 4u, (uint16_t)r->d[3]);              /* 0x02CEA0 move.w d3,(a1)+ */
    wr16(m, a1 + 6u, (uint16_t)r->d[0]);              /* 0x02CEA2 move.w d0,(a1)+ */
    wr16(m, a1 + 8u, (uint16_t)r->d[1]);              /* 0x02CEA4 move.w d1,(a1)+ */
    wr16(m, a1 + 10u, (uint16_t)r->d[5]);             /* 0x02CEA6 move.w d5,(a1)+ */
    wr32(m, a1 + 12u, r->a[0]);                       /* 0x02CEA8 move.l a0,(a1)+ */
    wr32(m, a1 + 16u, 0x00032446u);                   /* 0x02CEAA move.l #$32446,(a1)+ */
    wr32(m, a5 - 0x199Cu, a1 + 20u);                  /* 0x02CEB0 move.l a1,-$199c(a5) */
    r->a[7] += 4u;                                    /* 0x02CEB4 rts */
}

int Gl_0A6642(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a2, a3, cnt, i;

    /* 0x0A6642 movem.l d0-d6/a0-a2,-(a7) : 10 longs, d0..d6 then a0..a2 */
    r->a[7] = sp - 40u;
    for (i = 0; i < 7u; i++) wr32(m, r->a[7] + 4u * i, r->d[i]);
    for (i = 0; i < 3u; i++) wr32(m, r->a[7] + 28u + 4u * i, r->a[i]);

    r->a[0] = 0x000C6F34u;                            /* 0x0A6646 lea.l $c6f34,a0 */
    r->a[3] = 0x000A6D68u;                            /* 0x0A664C lea.l $a6d68,a3 */
    r->d[2] = 0x00000135u;                            /* 0x0A6652 move.w #$135,d2 */
    r->d[3] = 0x00000120u;                            /* 0x0A6656 move.w #$120,d3 */

    a2 = r->a[2];
    wr16(m, a2 - 0x002Cu, 0u);                        /* 0x0A665A move.w #0,-$2c(a2) */
    wr16(m, a2 - 0x002Eu, 0u);                        /* 0x0A6660 move.w #0,-$2e(a2) */
    cnt = (uint32_t)rd16(m, a2 - 0x000Cu);            /* 0x0A6666 move.w -$c(a2),d6 */
    r->d[6] = cnt;

    do {
        r->d[0] = 0u;                                 /* 0x0A666A moveq #0,d0 */
        r->d[1] = 0u;                                 /* 0x0A666C moveq #0,d1 */
        r->d[0] = (uint32_t)rd16(m, a2 - 0x002Cu);    /* 0x0A666E move.w -$2c(a2),d0 */
        r->d[1] = (uint32_t)rd16(m, a2 - 0x002Eu);    /* 0x0A6672 move.w -$2e(a2),d1 */

        a3 = r->a[3];
        r->d[0] = (r->d[0] + (uint32_t)rd16(m, a3)) & 0xFFFFu; /* 0x0A6676 add.w (a3)+,d0 */
        r->a[3] = a3 + 2u;
        r->d[1] = (r->d[1] + (uint32_t)rd16(m, a3 + 2u)) & 0xFFFFu; /* 0x0A6678 add.w (a3)+,d1 */
        r->a[3] = a3 + 4u;

        wr16(m, a2 - 0x002Cu, (uint16_t)r->d[0]);     /* 0x0A667A move.w d0,-$2c(a2) */
        wr16(m, a2 - 0x002Eu, (uint16_t)r->d[1]);     /* 0x0A667E move.w d1,-$2e(a2) */

        r->d[0] <<= 8;                                /* 0x0A6682 lsl.l #8,d0 */
        r->d[1] <<= 8;                                /* 0x0A6684 lsl.l #8,d1 */

        r->d[5] = (uint32_t)rd16(m, a3 + 4u);         /* 0x0A6686 move.w (a3)+,d5 */
        r->a[3] = a3 + 6u;

        push_long(m, r, 0x000A668Eu);                 /* 0x0A6688 jsr $2ce84.l */
        Sub_02CE84(m, r);

        cnt = (cnt - 1u) & 0xFFFFFFFFu;               /* 0x0A668E dbra d6,$a666a */
        r->d[6] = cnt;
    } while (cnt != 0xFFFFFFFFu);

    wr32(m, a2 - 0x000Cu, rd32(m, a2 - 0x000Cu) + 0x2001u); /* 0x0A6692 addi.l #$2001,-$c(a2) */

    /* 0x0A669A movem.l (a7)+,d0-d6/a0-a2 (A3 is NOT restored) */
    for (i = 0; i < 7u; i++) r->d[i] = rd32(m, r->a[7] + 4u * i);
    for (i = 0; i < 3u; i++) r->a[i] = rd32(m, r->a[7] + 28u + 4u * i);
    r->a[7] = sp + 4u;                                /* 0x0A669E rts */
    return 0;
}
