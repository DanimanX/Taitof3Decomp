/* ROM 0x0A94C6: queue the five projected sprite entries of the player ship
 * (list bases 0xC6472..0xC64D0) through 0x2E68C/0x2ECCE, preserving D0-D2. */
#include "gl_auto.h"

static uint32_t divs_w(uint32_t dividend, int16_t divisor)
{
    int32_t num = (int32_t)dividend;
    int32_t q, rem;

    if (divisor == 0 || (num == (-0x7FFFFFFF - 1) && divisor == -1))
        return dividend;
    q = num / (int32_t)divisor;
    if (q < -32768 || q > 32767)
        return dividend;
    rem = num % (int32_t)divisor;
    return ((uint32_t)(uint16_t)(int16_t)rem << 16) | (uint16_t)(int16_t)q;
}

/* 0x02E68C: project (D0,D1,D2) and queue one entry, scale word from the
 * PC-relative ramp at 0x2EE74 (or 0x100-div for far depths). */
static void add_sprite_2e68c(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    uint32_t a5 = r->a[5];
    uint16_t d6;
    uint32_t a1, d4;

    push_long(m, r, ret);                       /* jsr return address */
    if ((int16_t)rd16(m, a5 - 0x291Au) >= 0x7F) /* 0x02E68C cmpi.w #$7f,-$291a(a5) */
        goto fail;                              /* 0x02E692 bge.w $2e6f6 */

    push_word(m, r, (uint16_t)r->d[3]);         /* 0x02E696 move.w d3,-(a7) */
    push_long(m, r, 0x02E69Cu);                 /* 0x02E698 jsr $2e458(pc) */
    (void)Gl_02E458(m, r);
    if ((int16_t)(uint16_t)r->d[3] < 0) {       /* 0x02E69C tst.w d3; negative-depth path 0x02E6A0..0x02E6A2 (no capture reaches it yet) */
        r->a[7] += 2u;                          /* 0x02E6A0 addq.l #$2,a7 */
        goto fail;
    }

    d6 = (uint16_t)(rd16(m, a5 - 0x291Au) + 1u); /* 0x02E6A6 addq.w #$1,d6 */
    r->d[6] = set_word(r->d[6], d6);
    wr16(m, a5 - 0x291Au, d6);                  /* 0x02E6AC */

    a1 = rd32(m, a5 - 0x2918u);                 /* 0x02E6B0 */
    wr16(m, a1, d6);                            /* 0x02E6B4 */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]);             /* 0x02E6B6 */
    a1 += 2u;
    wr32(m, a5 - 0x2918u, a1);                  /* 0x02E6B8 */

    a1 = rd32(m, a5 - 0x2914u);                 /* 0x02E6BC */
    wr16(m, a1, 0u);                            /* 0x02E6C0 clr.w (a1)+ */
    a1 += 2u;

    if ((uint16_t)r->d[3] >= 0x800u) {          /* 0x02E6C2 cmpi.w #$800,d3; far-depth path 0x02E6C8..0x02E6D6 (no capture reaches it yet, not counted) */
        d4 = 0x10000u;                          /* 0x02E6C8 move.l #$10000,d4 */
        d4 = divs_w(d4, (int16_t)(uint16_t)r->d[3]); /* 0x02E6CE divs.w d3,d4 */
        d4 = set_word(d4, (uint16_t)-(uint16_t)d4);  /* 0x02E6D0 neg.w d4 */
        d4 = set_word(d4, (uint16_t)((uint16_t)d4 + 0x100u)); /* 0x02E6D2 addi.w #$100,d4 */
        /* 0x02E6D6 bra.b $2e6de */
    } else {
        d4 = (r->d[4] & 0xFFFFFF00u) | rd8(m, 0x2EE74u + (uint16_t)r->d[3]); /* 0x02E6D8 */
    }
    r->d[4] = d4;

    wr16(m, a1, (uint16_t)d4);                  /* 0x02E6DE move.w d4,(a1)+ */
    a1 += 2u;
    wr16(m, a1, rd16(m, r->a[7]));              /* 0x02E6E0 move.w (a7)+,(a1)+ */
    r->a[7] += 2u;
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]);             /* 0x02E6E2 */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[2]);             /* 0x02E6E4 */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);             /* 0x02E6E6 */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                       /* 0x02E6E8 */
    a1 += 4u;
    wr32(m, a1, 0x03247Cu);                     /* 0x02E6EA */
    a1 += 4u;
    r->a[1] = a1;
    wr32(m, a5 - 0x2914u, a1);                  /* 0x02E6F0 */
    r->a[7] += 4u;                              /* 0x02E6F4 rts */
    return;

fail:   /* 0x02E6F6..0x02E702 (no capture reaches it yet, not counted) */
    r->d[0] = set_word(r->d[0], 0x7FFu);        /* 0x02E6F6 */
    r->d[2] = set_word(r->d[2], 0x7FFu);        /* 0x02E6FA */
    r->d[3] = set_word(r->d[3], 0xFFFFu);       /* 0x02E6FE */
    r->a[7] += 4u;                              /* 0x02E702 rts */
}

int Gl_0A94C6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    r->a[7] = sp - 12u;                         /* 0x0A94C6 movem.l d0-d2,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);

    r->d[3] = set_word(r->d[3], 0x120u);        /* 0x0A94CA move.w #$120,d3 */
    r->a[0] = 0x0C6472u;                        /* 0x0A94CE lea $c6472.l,a0 */
    r->d[5] = set_word(r->d[5], 1u);            /* 0x0A94D4 move.w #$1,d5 */
    add_sprite_2e68c(m, r, 0x0A94DEu);          /* 0x0A94D8 jsr $2e68c.l */

    r->d[1] = set_word(r->d[1], (uint16_t)r->d[2]); /* 0x0A94DE move.w d2,d1 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[3]); /* 0x0A94E0 move.w d3,d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - 1u)); /* 0x0A94E2 subq.w #$1,d2 */
    r->d[3] = set_word(r->d[3], 0x120u);        /* 0x0A94E4 move.w #$120,d3 */

    r->a[0] = 0x0C647Cu;                        /* 0x0A94E8 lea $c647c.l,a0 */
    r->d[5] = set_word(r->d[5], 3u);            /* 0x0A94EE move.w #$3,d5 */
    push_long(m, r, 0x0A94F8u);                 /* 0x0A94F2 jsr $2ecce.l */
    if (Gl_02ECCE(m, r) < 0) return -1;

    r->a[0] = 0x0C648Eu;                        /* 0x0A94F8 lea $c648e.l,a0 */
    r->d[5] = set_word(r->d[5], 3u);            /* 0x0A94FE move.w #$3,d5 */
    push_long(m, r, 0x0A9508u);                 /* 0x0A9502 jsr $2ecce.l */
    if (Gl_02ECCE(m, r) < 0) return -1;

    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 2u)); /* 0x0A9508 addq.w #$2,d2 */

    if (rd8(m, 0x40F04Du) & 1u)                 /* 0x0A950A btst.b #$0,$40f04d.l */
        r->d[5] = set_word(r->d[5], 1u);        /* 0x0A9516 move.w #$1,d5 */
    else
        r->d[5] = set_word(r->d[5], 0u);        /* 0x0A951E move.w #$0,d5 */

    r->a[0] = 0x0C64BCu;                        /* 0x0A9522 lea $c64bc.l,a0 */
    push_long(m, r, 0x0A952Eu);                 /* 0x0A9528 jsr $2ecce.l */
    if (Gl_02ECCE(m, r) < 0) return -1;

    r->a[0] = 0x0C64D0u;                        /* 0x0A952E lea $c64d0.l,a0 */
    push_long(m, r, 0x0A953Au);                 /* 0x0A9534 jsr $2ecce.l */
    if (Gl_02ECCE(m, r) < 0) return -1;

    r->d[0] = rd32(m, sp - 12u);                /* 0x0A953A movem.l (a7)+,d0-d2 */
    r->d[1] = rd32(m, sp - 8u);
    r->d[2] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;                          /* 0x0A953E rts */
    return 0;
}
