/* ROM 0x09D8AA: advance the firework angle and timer (A5+0x23FC/0x23FE) and
 * spawn an item slot at A5-0x55B8 when the timer reaches 0x100. */
#include "bb_auto.h"

/* ROM 0x0174B2: find a free slot: the first of count+1 records (word SP+8,
 * stride word SP+0xA, base SP+0xC) with bit 7 of byte 0 clear gets bytes
 * 0-3 and 0xF cleared; its address goes to SP+4 and its index to SP+8.
 * d0-d2/a0 are saved and restored. */
static void h_0174B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = rd32(m, sp + 0x0Cu);         /* 0x0174B6 */
    uint16_t d0 = rd16(m, sp + 8u), d1 = rd16(m, sp + 0x0Au); /* 0x0174BA-0x0174BE */
    uint32_t d2 = 0u;                          /* 0x0174C2 moveq #0,d2 */

    wr32(m, sp - 16u, r->d[0]);                /* 0x0174B2 movem.l d0-d2/a0,-(a7) */
    wr32(m, sp - 12u, r->d[1]);
    wr32(m, sp - 8u, r->d[2]);
    wr32(m, sp - 4u, r->a[0]);
    for (;;) {
        if (!(rd8(m, a0) & 0x80u)) {           /* 0x0174C4 btst #7,(a0) */
            wr8(m, a0, 0u);                    /* 0x0174CA-0x0174E0 */
            wr8(m, a0 + 1u, 0u);
            wr8(m, a0 + 2u, 0u);
            wr8(m, a0 + 3u, 0u);
            wr8(m, a0 + 0x0Fu, 0u);
            wr32(m, sp + 4u, a0);              /* 0x0174E6 */
            wr16(m, sp + 8u, (uint16_t)d2);    /* 0x0174EA */
            break;
        }
        a0 += (uint32_t)(int32_t)(int16_t)d1;  /* 0x0174F0 adda.w d1,a0 */
        d2 += 1u;                              /* 0x0174F2 */
        d0 = (uint16_t)(d0 - 1u);              /* 0x0174F4 dbra */
        if (d0 == 0xFFFFu)
            break;
    }
    r->a[7] += 4u;                             /* 0x0174F8 movem.l (a7)+ ; 0x0174FC rts */
}

int Bb_09D8AA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t timer;
    uint32_t a6, d0, d1;

    wr16(m, a5 + 0x23FCu, (uint16_t)(rd16(m, a5 + 0x23FCu) + 0xE800u)); /* 0x09D8AA */
    timer = (uint16_t)(rd16(m, a5 + 0x23FEu) + 0x60u);
    wr16(m, a5 + 0x23FEu, timer);              /* 0x09D8B4 */
    if ((uint16_t)(timer - 0x100u) & 0x8000u)  /* 0x09D8BE cmpi.w #$100 ; bmi */
        goto out;
    wr16(m, a5 + 0x23FEu, 0u);                 /* 0x09D8CC */
    push_long(m, r, a5 - 0x55B8u);             /* 0x09D8D6 pea */
    push_word(m, r, 0x40u);                    /* 0x09D8DE */
    push_word(m, r, 0x47u);                    /* 0x09D8E2 */
    push_long(m, r, 0u);                       /* 0x09D8E6 */
    push_long(m, r, 0x09D8F2u);                /* 0x09D8EC jsr 0x174B2 */
    h_0174B2(m, r);
    a6 = rd32(m, r->a[7]);                     /* 0x09D8F2 */
    r->a[6] = a6;
    r->a[7] += 0xCu;                           /* 0x09D8F4 */
    if (a6 == 0u)                              /* 0x09D8F8 */
        goto out;
    wr8(m, a6, 0x8Cu);                         /* 0x09D900 */
    wr16(m, a6 + 0x10u, 0xEEEEu);              /* 0x09D904 */
    wr8(m, a6 + 0x34u, 0xEEu);                 /* 0x09D90A */
    wr16(m, a6 + 6u, 0xA0u);                   /* 0x09D910 */
    wr16(m, a6 + 0xAu, 0x70u);                 /* 0x09D916 */
    wr16(m, a6 + 4u, 0x505u);                  /* 0x09D91C */
    wr8(m, a6 + 0xEu, 0u);                     /* 0x09D922 */
    wr16(m, a6 + 0x12u, 0u);                   /* 0x09D928 */
    d0 = rd8(m, a5 + 0x23FCu);                 /* 0x09D92E-0x09D930 */
    r->d[0] = d0;
    d1 = (uint32_t)((int32_t)(int16_t)rd16(m, 0x00005D16u + d0 * 2u) * 0x300 >> 8); /* 0x09D938-0x09D944 */
    wr32(m, a6 + 0x38u, d1);                   /* 0x09D946 */
    d1 = (uint32_t)((int32_t)(int16_t)rd16(m, 0x00005B16u + d0 * 2u) * 0x300 >> 8); /* 0x09D94A-0x09D956 */
    r->d[1] = d1;
    wr32(m, a6 + 0x3Cu, d1);                   /* 0x09D958 */
out:
    r->a[7] += 4u;                             /* 0x09D95C rts */
    return 0;
}
