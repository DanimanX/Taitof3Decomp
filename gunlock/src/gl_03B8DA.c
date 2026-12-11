/* ROM 0x03B8DA: initialize sprite frame sequence and direction from velocity (A4+0x18/0x1C), select 0x02A04E/0x029BD8 renderer, and tail-call 0x03B86C. */
#include "gl_auto.h"

static uint32_t divs_w(uint32_t dividend, int16_t divisor)
{
    int32_t num = (int32_t)dividend;
    int32_t q, rem;

    if (divisor == 0 || (num == (-0x7FFFFFFF - 1) && divisor == -1)) {
        return dividend;
    }
    q = num / (int32_t)divisor;
    if (q < -32768 || q > 32767) {
        return dividend;
    }
    rem = num % (int32_t)divisor;
    return ((uint32_t)(uint16_t)(int16_t)rem << 16) | (uint16_t)(int16_t)q;
}

int Gl_03B8DA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1, d4;
    uint16_t w;
    uint8_t b0, b5;
    uint32_t a0;

    wr32(m, a4 + 0x60u, 0x0003BA8Bu);                  /* 0x03B8DA move.l #$3ba8b,$60(a4) */
    d0 = (uint32_t)((int32_t)rd32(m, a4 + 0x18u) >> 5); /* 0x03B8E2..0x03B8EA */
    d1 = (uint32_t)((int32_t)rd32(m, a4 + 0x1Cu) >> 5); /* 0x03B8E6..0x03B8EC */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = 0u;                                      /* 0x03B8EE moveq #$0,d2 */
    r->d[3] = 0u;                                      /* 0x03B8F0 move.l d2,d3 */
    push_long(m, r, 0x0003B8F8u);                      /* 0x03B8F2 jsr $a6ea.l */
    if (Gl_00A6EA(m, r) < 0)
        return -1;

    if ((uint16_t)r->d[1] <= 0x10u) {                  /* 0x03B8F8..0x03B8FC cmpi.w #$10,d1 ; bls $3b914 */
        wr32(m, a4 + 0x64u, rd32(m, 0x0003B55Cu));     /* 0x03B914 move.l $3b55c(pc),$64(a4) */
    } else {
        b0 = (uint8_t)((uint8_t)r->d[0] + 0x10u) >> 3; /* 0x03B8FE..0x03B902 addi.b #$10,d0 ; lsr.b #$3,d0 */
        r->d[0] = set_word(r->d[0], (uint16_t)(b0 & 0x1Cu)); /* 0x03B904 andi.w #$1c,d0 */
        wr32(m, a4 + 0x64u,
             rd32(m, 0x0003B54Cu + (uint32_t)(int16_t)(uint16_t)r->d[0]));
                                                       /* 0x03B908 move.l $3b54c(pc,d0.w),$64(a4) */
    }

    /* 0x03B910/0x03B91A bra.w $3b7bc */
    wr32(m, a4 + 0x6Cu, 0x0003B86Cu);                  /* 0x03B7BC move.l #$3b86c,$6c(a4) */

    /* 0x03B7C4 bra.b $3b7ce */
    w = (uint16_t)((rd8(m, a4 + 0x41u) & 0xC0u) + 0x0Au); /* 0x03B7CE..0x03B7D6 */
    r->d[0] = set_word(r->d[0], w);
    wr16(m, a4 + 0x46u, w);                            /* 0x03B7DA move.w d0,$46(a4) */

    w = rd16(m, a4 + 0x42u);                           /* 0x03B7DE move.w $42(a4),d0 */
    r->d[0] = set_word(r->d[0], w);
    if (w != 0u) {                                     /* 0x03B7E2 beq.b $3b83a */
        w = (uint16_t)(w + 0x0100u);                   /* 0x03B7E4 addi.w #$100,d0 */
        d0 = (uint32_t)((int32_t)(int16_t)w << 8);     /* 0x03B7E8..0x03B7EA ext.l d0 ; asl.l #$8,d0 */
        r->d[0] = d0;
        wr32(m, a4 + 0x68u, d0);                       /* 0x03B7EC move.l d0,$68(a4) */
        wr32(m, a4 + 0x04u, 0x0003B7F8u);              /* 0x03B7F0 move.l #$3b7f8,$4(a4) */
        a0 = rd32(m, a4 + 0x60u);                      /* 0x03B7F8 movea.l $60(a4),a0 */
        b5 = rd8(m, a0++);                             /* 0x03B7FC move.b (a0)+,d5 */
        r->d[5] = set_word(r->d[5], (uint16_t)(int16_t)(int8_t)b5); /* 0x03B7FE ext.w d5 */
        if ((int8_t)b5 < 0) {                          /* 0x03B800 bmi.b $3b868 */
            return -1;                                 /* 0x03B868 (no capture reaches it yet, not counted) */
        }
        wr32(m, a4 + 0x60u, a0);                       /* 0x03B802 move.l a0,$60(a4) */
        w = (uint16_t)(rd16(m, a4 + 0x11u) + 0x0100u); /* 0x03B806..0x03B80A */
        r->d[0] = set_word(r->d[0], w);
        d4 = rd32(m, a4 + 0x68u);                      /* 0x03B80E move.l $68(a4),d4 */
        d4 = divs_w(d4, (int16_t)w);                   /* 0x03B812 divs.w d0,d4 */
        w = (uint16_t)((uint16_t)(-(int16_t)(uint16_t)d4) + 0x0100u); /* 0x03B814..0x03B816 */
        d4 = set_word(d4, w);
        if (w >= 0x0100u) {                            /* 0x03B81A..0x03B81E cmpi.w #$100,d4 ; bcs */
            d4 = 0u;                                   /* 0x03B820 moveq #$0,d4 */
        }
        r->d[4] = d4;
        r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x03B822 movem.l $8(a4),d0-d2 */
        r->d[1] = rd32(m, a4 + 0x0Cu);
        r->d[2] = rd32(m, a4 + 0x10u);
        r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u)); /* 0x03B828 move.w $46(a4),d3 */
        r->a[0] = rd32(m, a4 + 0x64u);                 /* 0x03B82C movea.l $64(a4),a0 */
        push_long(m, r, rd32(m, a4 + 0x6Cu));          /* 0x03B830 move.l $6c(a4),-(a7) */
        if (Gl_02A04E(m, r) < 0)                       /* 0x03B834 jmp $2a04e.l */
            return -1;
        return Gl_03B86C(m, r);                        /* 0x03B86C */
    } else {
        wr32(m, a4 + 0x04u, 0x0003B842u);              /* 0x03B83A move.l #$3b842,$4(a4) */
        a0 = rd32(m, a4 + 0x60u);                      /* 0x03B842 movea.l $60(a4),a0 */
        b5 = rd8(m, a0++);                             /* 0x03B846 move.b (a0)+,d5 */
        r->d[5] = set_word(r->d[5], (uint16_t)(int16_t)(int8_t)b5); /* 0x03B848 ext.w d5 */
        if ((int8_t)b5 < 0) {                          /* 0x03B84A bmi.b $3b868 */
            return -1;                                 /* 0x03B868 (no capture reaches it yet, not counted) */
        }
        wr32(m, a4 + 0x60u, a0);                       /* 0x03B84C move.l a0,$60(a4) */
        r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x03B850 movem.l $8(a4),d0-d2 */
        r->d[1] = rd32(m, a4 + 0x0Cu);
        r->d[2] = rd32(m, a4 + 0x10u);
        r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u)); /* 0x03B856 move.w $46(a4),d3 */
        r->a[0] = rd32(m, a4 + 0x64u);                 /* 0x03B85A movea.l $64(a4),a0 */
        push_long(m, r, rd32(m, a4 + 0x6Cu));          /* 0x03B85E move.l $6c(a4),-(a7) */
        if (Gl_029BD8(m, r) < 0)                       /* 0x03B862 jmp $29bd8.l */
            return -1;
        return Gl_03B86C(m, r);                        /* 0x03B86C */
    }
}
