/* ROM 0x096160: Step and queue the particles, then age the effect. */
#include "gl_auto.h"

int Gl_096160(const f3mem_t *m, f3regs_t *r)
{
    do {
        uint32_t a3 = r->a[3];
        r->d[5] = set_word(r->d[5], rd16(m, a3));        /* 0x096160 move.w */
        r->d[5] = set_word(r->d[5], r->d[5] + rd16(m, a3 + 2u)); /* 0x096162 add.w */
        r->d[5] &= 0xFFFF03FFu;                         /* 0x096164 andi.w */
        wr16(m, a3, r->d[5]);                           /* 0x096168 move.w */
        r->d[5] = set_word(r->d[5], (uint16_t)r->d[5] >> 8); /* 0x09616C lsr.w */
        if ((r->d[7] & 1u) != 0u)                       /* 0x09616E btst, 0x096172 beq */
            r->d[5] += 4u;                              /* 0x096174 addq.w */

        a3 += 4u;
        r->d[0] = rd32(m, a3);                           /* 0x096176 move.l */
        r->d[0] += rd32(m, a3 + 4u);                     /* 0x096178 add.l */
        wr32(m, a3 + 4u, r->d[0]);                      /* 0x09617A move.l */
        a3 += 8u;
        r->d[1] = rd32(m, a3);                           /* 0x09617C move.l */
        r->d[1] += rd32(m, a3 + 4u);                     /* 0x09617E add.l */
        wr32(m, a3 + 4u, r->d[1]);                      /* 0x096180 move.l */
        a3 += 8u;
        r->d[2] = rd32(m, a3);                           /* 0x096182 move.l */
        r->d[2] += rd32(m, a3 + 4u);                     /* 0x096184 add.l */
        wr32(m, a3 + 4u, r->d[2]);                      /* 0x096186 move.l */
        r->a[3] = a3 + 8u;
        if ((int32_t)r->d[2] < -0x8000) {               /* 0x096188 cmpi, 0x09618E bge */
            r->d[2] = 0xFFFF8000u;                      /* 0x096190 move.l */
            wr32(m, a3 + 4u, r->d[2]);                   /* 0x096196 move.l */
        }
        r->a[0] = rd32(m, r->a[6]);                      /* 0x09619A movea.l */
        r->a[6] += 4u;
        push_long(m, r, 0x0961A2u);                      /* 0x09619C jsr */
        if (Gl_029BD8(m, r) < 0)
            return -1;
        r->d[7] = set_word(r->d[7], r->d[7] - 1u);       /* 0x0961A2 dbra */
    } while ((uint16_t)r->d[7] != 0xFFFFu);

    const uint32_t a4 = r->a[4];
    const uint16_t age = (uint16_t)(rd16(m, a4 + 0x36u) + 1u);
    wr16(m, a4 + 0x36u, age);                           /* 0x0961A6 addq.w */
    if (age > 0xB0u)                                    /* 0x0961AA cmpi, 0x0961B0 bhi */
        wr16(m, a4, 0u);                                /* 0x0961B4 clr.w */
    r->a[7] += 4u;                                      /* 0x0961B2 / 0x0961B6 rts */
    return 0;
}
