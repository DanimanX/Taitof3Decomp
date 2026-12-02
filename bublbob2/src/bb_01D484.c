/* ROM 0x01D484: freeze clock (A5+0x1B0, counting down; previous value
 * A5+0x1AE): when it starts the freeze tune 0x92 is requested (sound gate)
 * and the enemies are frozen (0x01B854); when it ends they are released
 * (0x01B89A) and, with A5+0x1B4 set, the stage tune A5+0x1E6 is requested
 * again unless it is already playing. */
#include "bb_auto.h"

/* run the script SP-word of each enemy in the list that matches: shared
 * loop of 0x01B854 / 0x01B89A. d0-d1/a6 are saved and restored. */
static int each(const f3mem_t *m, f3regs_t *r, int freeze, uint32_t ret)
{
    uint32_t sp = r->a[7], a6 = r->a[5] - 0x3EB8u;
    uint32_t sv0 = r->d[0], sv1 = r->d[1], sv6 = r->a[6];
    int i;

    wr32(m, sp - 12u, sv0); wr32(m, sp - 8u, sv1); wr32(m, sp - 4u, sv6); /* movem.l d0-d1/a6,-(a7) */
    r->a[7] = sp - 12u;
    for (i = 0x0F; i >= 0; i--) {              /* move.w #$f,d1 ... dbra */
        int hit;
        uint16_t code;

        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)i;
        r->a[6] = a6;
        if ((rd8(m, a6) & 0x80u) && !(rd8(m, a6 + 3u) & 0x80u)) { /* btst #7,(a6) ; btst #7,3(a6) */
            if (freeze) {
                hit = rd16(m, a6 + 0x3Eu) != 0u; /* 0x01B86E cmpi.w #0,$3e(a6) ; beq */
                if (hit)
                    wr16(m, a6 + 0x58u, 4u);   /* 0x01B876 */
                code = 0u;                     /* 0x01B87E */
            } else {
                hit = rd16(m, a6 + 0x3Eu) == 0u && rd16(m, a6 + 0x58u) == 4u; /* 0x01B8B4-0x01B8BC */
                code = rd16(m, a6 + 0x54u);    /* 0x01B8C6 */
            }
            if (hit) {
                r->a[7] -= 4u; wr32(m, r->a[7], a6); /* pea (a6) */
                r->a[7] -= 2u; wr16(m, r->a[7], code);
                push_long(m, r, ret);          /* jsr 0x01BE54 */
                if (Bb_01BE54(m, r) < 0)
                    return -1;
                r->a[7] += 6u;
            }
        }
        a6 += 0x80u;
    }
    r->d[0] = sv0; r->d[1] = sv1; r->a[6] = sv6; /* movem.l (a7)+ */
    r->a[7] = sp + 4u;                         /* rts */
    return 0;
}

static int tune(const f3mem_t *m, f3regs_t *r, uint16_t n, uint32_t ret)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 + 0x21Cu) != 0u && rd8(m, a5 - 0x326Bu) != 2u) /* sound gate */
        return 0;
    wr16(m, a5 + 0x20C8u, n);                  /* move.w n,$20c8(a5) */
    push_long(m, r, ret);                      /* jsr 0x045B5C */
    return Bb_045B5C(m, r);
}

int Bb_01D484(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d1 = rd16(m, a5 + 0x1B0u), d0;    /* 0x01D484 */

    if (d1 != 0u) {
        d1--;                                  /* 0x01D48A */
        wr16(m, a5 + 0x1B0u, d1);              /* 0x01D48C */
    }
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    d0 = rd16(m, a5 + 0x1AEu);                 /* 0x01D490 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    wr16(m, a5 + 0x1AEu, d1);                  /* 0x01D494 */
    if (d0 == 0u) {                            /* 0x01D498 */
        if (d1 != 0u) {                        /* 0x01D49C */
            if (tune(m, r, 0x0092u, 0x0001D4BCu) < 0) /* 0x01D4A2-0x01D4B6 */
                return -1;
            push_long(m, r, 0x0001D4C2u);      /* 0x01D4BC jsr 0x01B854 */
            if (each(m, r, 1, 0x0001B888u) < 0)
                return -1;
        }
    } else if (d1 == 0u) {                     /* 0x01D4C4 */
        push_long(m, r, 0x0001D4CEu);          /* 0x01D4C8 jsr 0x01B89A */
        if (each(m, r, 0, 0x0001B8D0u) < 0)
            return -1;
        if (rd16(m, a5 + 0x1B4u) != 0u) {      /* 0x01D4CE */
            d0 = rd16(m, a5 + 0x1E6u);         /* 0x01D4D6 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
            if (d0 != rd16(m, a5 + 0x20C4u))   /* 0x01D4DA */
                if (tune(m, r, rd16(m, a5 + 0x1E6u), 0x0001D4FAu) < 0) /* 0x01D4E0-0x01D4F4 */
                    return -1;
        }
    }
    r->a[7] += 4u;                             /* 0x01D4FA rts */
    return 0;
}
