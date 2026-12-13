/* ROM 0x0861C0: install state 0x08636E at A4+0x84 and run the left-wing segment tick/draw/hitbox routine. */
#include "gl_auto.h"

int Gl_0861C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w, d3w;

    wr32(m, a4 + 0x0084u, 0x0008636Eu);                 /* 0x0861C0 move.l #$8636e,$84(a4) */

    /* 0x08636E */
    r->a[0] = a4 + 0x0088u;                             /* 0x08636E lea.l $88(a4),a0 */
    push_long(m, r, 0x00086378u);                       /* 0x086372 jsr $307f8.l */
    if (Gl_0307F8(m, r) < 0)
        return -1;
    a4 = r->a[4];
    if ((uint16_t)r->d[1] != 0u) {                      /* 0x086378 beq.b $86394 */
        /* 0x08637A (no capture reaches it yet, not counted) */
        uint16_t dmg = (uint16_t)r->d[1] & 0x3FFFu;
        r->d[0] = set_word(r->d[0], dmg);
        w = (uint16_t)(rd16(m, a4 + 0x008Eu) - dmg);
        wr16(m, a4 + 0x008Eu, w);
        if ((int16_t)w < 0) {
            return -1;                                  /* 0x086410 (no capture reaches it yet, not counted) */
        }
        if ((int16_t)rd16(m, a4 + 0x008Cu) < 0) {
            wr16(m, a4 + 0x008Cu, 1u);
        }
    }

    /* 0x086394 */
    d3w = rd16(m, a4 + 0x0046u);                        /* 0x086394 move.w $46(a4),d3 */
    if ((int16_t)rd16(m, a4 + 0x008Cu) >= 0) {          /* 0x086398 tst.w $8c(a4) ; 0x08639C bmi.b $863a6 */
        w = (uint16_t)(rd16(m, a4 + 0x008Cu) - 1u);     /* 0x08639E subq.w #$1,$8c(a4) */
        wr16(m, a4 + 0x008Cu, w);
        if ((int16_t)w >= 0) {                          /* 0x0863A2 bmi.b $863a6 */
            d3w = 2u;                                   /* 0x0863A4 moveq #$2,d3 */
        }
    }
    r->d[3] = set_word(r->d[3], d3w);
    r->d[0] = rd32(m, a4 + 0x0008u) - 0x00002000u;      /* 0x0863A6..0x0863AC */
    r->d[1] = rd32(m, a4 + 0x000Cu) - 0x00001000u;      /* 0x0863B2 */
    r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x0092u)); /* 0x0863B8 move.w $92(a4),d5 */
    r->a[0] = 0x000C40EEu;                              /* 0x0863BC lea.l $c40ee.l,a0 */
    push_long(m, r, 0x000863C8u);                       /* 0x0863C2 jsr $2de44.l */
    if (Gl_02DE44(m, r) < 0)
        return -1;
    a4 = r->a[4];
    w = rd16(m, a4 + 0x008Eu);                          /* 0x0863C8 move.w $8e(a4),d2 */
    r->d[2] = set_word(r->d[2], w);
    if ((int16_t)w < 0) {                               /* 0x0863CC bmi.b $8640e */
        r->a[7] += 4u;                                  /* 0x08640E rts */
        return 0;
    }

    {
        int16_t idx = (int16_t)rd16(m, a4 + 0x0092u);   /* 0x0863CE move.w $92(a4),d0 */
        uint32_t t = (uint32_t)(0x000869BAu + (int32_t)idx * 4); /* 0x0863D2 lea $5e6(pc,d0.w*4),a0 */
        uint16_t dx = rd16(m, t);                       /* 0x0863D8 move.w (a0)+,d0 */
        uint16_t dy = rd16(m, t + 2u);                  /* 0x0863DA move.w (a0),d1 */

        r->d[5] = set_word(r->d[5], dx);                /* 0x0863DC move.w d0,d5 */
        r->d[6] = set_word(r->d[6], dy);                /* 0x0863DE move.w d1,d6 */
        r->d[0] = set_word(r->d[0], (uint16_t)(dx + rd16(m, a4 + 0x0024u))); /* 0x0863E0 add.w $24(a4),d0 */
        r->d[1] = set_word(r->d[1], (uint16_t)(dy + rd16(m, a4 + 0x0026u))); /* 0x0863E4 add.w $26(a4),d1 */
        r->d[2] = (r->d[2] << 16) | 2u;                 /* 0x0863E8 swap d2 ; 0x0863EA move.w #$2,d2 */
        r->d[3] = 2u;                                   /* 0x0863EE moveq #$2,d3 */
        r->d[4] = 0u;                                   /* 0x0863F0 moveq #$0,d4 */
        r->d[5] = (uint32_t)((int32_t)(int16_t)dx << 8) + rd32(m, a4 + 0x0008u); /* 0x0863F2..0x0863FA */
        r->d[6] = (uint32_t)((int32_t)(int16_t)dy << 8) + rd32(m, a4 + 0x000Cu); /* 0x0863F4..0x0863FE */
        r->d[7] = 0u;                                   /* 0x086402 moveq #$0,d7 */
        r->a[0] = a4 + 0x0088u;                         /* 0x086404 lea.l $88(a4),a0 */
        return Gl_030446(m, r);                         /* 0x086408 jmp $30446.l */
    }
}
