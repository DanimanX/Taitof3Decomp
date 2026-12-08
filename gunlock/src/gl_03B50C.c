/* ROM 0x03B50C: chooses the wind-trail parameter table for the object: stores
 * state 0x3BA8B in a4+0x60, converts the a4+0x18 / a4+0x1C velocities to
 * screen steps through 0x00A6EA, then picks a4+0x64 from the 16-entry pointer
 * table at 0x3B54C (index from the returned D0) or the default 0x3B55C and
 * falls into 0x03B450. */
#include "gl_auto.h"

/* ROM 0x03B450 (tail-jumped at 0x03B53E / 0x03B548; same body as
 * gl_03B450.c): one step of the trail effect. Entered without a pushed
 * return address, so its own rts returns to our caller. */
static int b450(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a0, d0, d1, d5;
    int32_t b;

    wr32(m, a4 + 4u, 0x0003B458u);                /* 0x03B450 */
    a0 = rd32(m, a4 + 0x60u);                     /* 0x03B458 */
    b = (int8_t)rd8(m, a0);                       /* 0x03B45C */
    a0 += 1u;
    d5 = (r->d[5] & 0xFFFF0000u) | (uint16_t)(int16_t)b; /* 0x03B45E ext.w d5 */
    if (b < 0) {                                  /* 0x03B460 bmi */
        wr16(m, a4, 0x0000u);                     /* 0x03B4A4 clr.w (a4) */
        r->d[5] = d5;
        r->a[7] = sp + 4u;                        /* 0x03B4A6 rts */
        return 0;
    }
    wr32(m, a4 + 0x60u, a0);                      /* 0x03B462 */
    r->d[0] = rd32(m, a4 + 0x08u);                /* 0x03B466 */
    r->d[1] = rd32(m, a4 + 0x0Cu);                /* 0x03B46A */
    r->d[3] = 0x0000000Au;                        /* 0x03B46E moveq #$a,d3 */
    r->d[5] = d5;
    r->a[0] = rd32(m, a4 + 0x64u);                /* 0x03B470 */
    push_long(m, r, 0x0003B47Au);                 /* 0x03B474 jsr $2d544.l */
    if (Gl_02D544(m, r) < 0)
        return -1;

    d1 = rd32(m, a4 + 0x18u);                     /* 0x03B47A */
    d0 = d1;
    d0 = (uint32_t)((int32_t)d0 >> 5);            /* 0x03B480 asr.l #$5,d0 */
    d1 -= d0;                                     /* 0x03B482 */
    wr32(m, a4 + 0x18u, d1);                      /* 0x03B484 */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d1); /* 0x03B488 add.l d1,$8(a4) */

    d0 = rd32(m, 0x4056B4u) - rd32(m, a4 + 0x1Cu); /* 0x03B48C..0x03B494 */
    d0 = (uint32_t)((int32_t)d0 >> 4);            /* 0x03B496 asr.l #$4,d0 */
    d1 = rd32(m, a4 + 0x1Cu) + d0;                /* 0x03B498 */
    wr32(m, a4 + 0x1Cu, d1);                      /* 0x03B49A */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d1); /* 0x03B49E add.l d1,$c(a4) */

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] = sp + 4u;                            /* 0x03B4A2 rts */
    return 0;
}

static uint32_t asr5(uint32_t v) { return (uint32_t)((int32_t)v >> 5); }

int Gl_03B50C(const f3mem_t *m, f3regs_t *r)
{

    uint32_t a4 = r->a[4];
    uint32_t d0, d1;

    wr32(m, a4 + 0x60u, 0x0003BA8Bu);             /* 0x03B50C move.l #$3ba8b,$60(a4) */
    d0 = asr5(rd32(m, a4 + 0x18u));               /* 0x03B514 asr.l #$5,d0 */
    d1 = asr5(rd32(m, a4 + 0x1Cu));               /* 0x03B518 asr.l #$5,d1 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = 0x00000000u;                        /* 0x03B520 moveq #$0,d2 */
    r->d[3] = 0x00000000u;                        /* 0x03B522 move.l d2,d3 */
    push_long(m, r, 0x0003B52Au);                 /* 0x03B524 jsr $a6ea.l */
    if (Gl_00A6EA(m, r) < 0)
        return -1;

    d0 = r->d[0];
    d1 = r->d[1];
    if ((uint16_t)d1 <= 0x10u) {                  /* 0x03B52A cmpi.w #$10,d1 ; bls */
        wr32(m, a4 + 0x64u, rd32(m, 0x3B55Cu));   /* 0x03B542 move.l $3b55c(pc),$64(a4) */
    } else {
        d0 = (d0 & 0xFFFFFF00u) | (((d0 & 0xFFu) + 8u) & 0xFFu); /* 0x03B530 addq.b #$8,d0 */
        d0 = (d0 & 0xFFFFFF00u) | ((d0 & 0xFFu) >> 2);           /* 0x03B532 lsr.b #$2,d0 */
        d0 = (d0 & 0xFFFF0000u) | ((d0 & 0xFFFFu) & 0x003Cu);    /* 0x03B534 andi.w #$3c,d0 */
        /* 0x03B538 move.l $3b54c(pc,d0.w),$64(a4): brief ext word 0x0012,
         * index D0.w scale 1, base = 0x3B53A + 0x12 = 0x3B54C */
        wr32(m, a4 + 0x64u, rd32(m, 0x3B54Cu + (uint32_t)(d0 & 0xFFFFu)));
    }
    /* 0x03B53E / 0x03B548 bra.w $3b450 */
    return b450(m, r);
}
