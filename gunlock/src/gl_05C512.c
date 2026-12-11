/* ROM 0x05C512: tick multi-part orbital enemy attached to A5+0x6918 boss anchor. */
#include "gl_auto.h"

/* ROM 0x030880: clear collision masks on A4+0x3C via Gl_030884 (0x30880 is 4 bytes before 0x30884). */
static int sub_030880(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = r->a[4] + 0x003Cu;                                    /* 0x030880 lea.l $3c(a4), a0 */
    return Gl_030884(m, r);                                         /* falls through into 0x030884 */
}

int Gl_05C512(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    if ((int16_t)rd16(m, a5 + 0x6918u) < 0) {                       /* 0x05C512 tst.w $6918(a5) ; bpl.b $5c522 */
        /* 0x05C518 (no capture reaches it yet, not counted) */
        push_long(m, r, 0x0005C51Eu);
        if (sub_030880(m, r) < 0) return -1;
        wr16(m, a4, 0u);
        r->a[7] += 4u;
        return 0;
    }

    push_long(m, r, 0x0005C528u);                                   /* 0x05C522 jsr $30798.l */
    if (Gl_030798(m, r) < 0) return -1;
    if ((uint16_t)r->d[1] != 0u) {                                  /* 0x05C528 beq.b $5c574 */
        /* 0x05C52A (no capture reaches it yet, not counted) */
        int16_t hp = (int16_t)(rd16(m, a4 + 0x0036u) - (int16_t)r->d[1]);
        wr16(m, a4 + 0x0036u, (uint16_t)hp);
        if (hp < 0) {
            return -1;
        }
        if ((int16_t)rd16(m, a4 + 0x003Au) < 0) {
            wr16(m, a4 + 0x003Au, 1u);
        }
    }

    /* 0x05C574 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x0066u);    /* 0x05C574 movem.w $66(a4), d0-d1 (sign-extended) */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x0068u);
    r->d[4] = set_word(r->d[4], rd16(m, a5 + 0x6918u));             /* 0x05C57A move.w $6918(a5), d4 */
    push_long(m, r, 0x0005C584u);                                   /* 0x05C57E jsr $2ea64.l */
    if (Gl_02EA64(m, r) < 0) return -1;

    uint16_t sx = (uint16_t)((uint16_t)r->d[0] + rd16(m, a5 + 0x691Au)); /* 0x05C584 add.w $691a(a5), d0 */
    uint16_t sy = (uint16_t)((uint16_t)r->d[1] + rd16(m, a5 + 0x691Cu)); /* 0x05C588 add.w $691c(a5), d1 */
    r->d[0] = set_word(r->d[0], sx);
    r->d[1] = set_word(r->d[1], sy);
    wr16(m, a4 + 0x0024u, sx);                                      /* 0x05C58C movem.w d0-d1, $24(a4) */
    wr16(m, a4 + 0x0026u, sy);

    uint16_t d2 = (uint16_t)(rd16(m, a5 + 0x691Eu) + 0x00FFu);      /* 0x05C592..05C596 */
    r->d[2] = set_word(r->d[2], d2);
    wr16(m, a4 + 0x006Au, d2);                                      /* 0x05C59A move.w d2, $6a(a4) */

    if ((int16_t)rd16(m, a4 + 0x0036u) < 0) {                       /* 0x05C59E tst.w $36(a4) ; bmi.w $5c63a */
        r->d[3] = 0x24u;                                            /* 0x05C63A moveq #$24, d3 */
        r->d[5] = 0u;                                               /* 0x05C63C moveq #$0, d5 */
        r->a[0] = 0x000C565Cu;                                      /* 0x05C63E lea.l $c565c.l, a0 */
        push_long(m, r, 0x0005C64Au);                               /* 0x05C644 jsr $2ecce.l */
        if (Gl_02ECCE(m, r) < 0) return -1;
        wr16(m, a4 + 0x0024u, (uint16_t)r->d[0]);                   /* 0x05C64A movem.w d0-d1, $24(a4) */
        wr16(m, a4 + 0x0026u, (uint16_t)r->d[1]);
        r->a[7] += 4u;                                              /* 0x05C650 rts */
        return 0;
    }

    /* 0x05C5A6 */
    uint16_t d3 = rd16(m, a4 + 0x0046u);                            /* 0x05C5A6 move.w $46(a4), d3 */
    int16_t w3a = (int16_t)rd16(m, a4 + 0x003Au);                   /* 0x05C5AA tst.w $3a(a4) */
    if (w3a >= 0) {                                                 /* 0x05C5AE bmi.b $5c5bc */
        /* 0x05C5B0 (no capture reaches it yet, not counted) */
        w3a--;
        wr16(m, a4 + 0x003Au, (uint16_t)w3a);
        if (w3a >= 0) {
            d3 = (uint16_t)((d3 & 0x00C0u) + 2u);
        }
    }
    r->d[3] = set_word(r->d[3], d3);

    r->d[0] = 0u;                                                   /* 0x05C5BC moveq #$0, d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x0064u));             /* 0x05C5BE move.w $64(a4), d1 */
    push_long(m, r, 0x0005C5C8u);                                   /* 0x05C5C2 jsr $2ea64.l */
    if (Gl_02EA64(m, r) < 0) return -1;

    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a4 + 0x0024u))); /* 0x05C5C8 add.w $24(a4), d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + rd16(m, a4 + 0x0026u))); /* 0x05C5CC add.w $26(a4), d1 */
    r->d[2] = set_word(r->d[2], (uint16_t)(rd16(m, a4 + 0x006Au) - 1u)); /* 0x05C5D0..05C5D4 */
    r->d[5] = (uint32_t)(rd8(m, a4 + 0x008Cu) >> 4);                /* 0x05C5D6..05C5DC */
    r->a[0] = 0x000C29EAu;                                          /* 0x05C5DE lea.l $c29ea.l, a0 */
    push_long(m, r, 0x0005C5EAu);                                   /* 0x05C5E4 jsr $2ecce.l */
    if (Gl_02ECCE(m, r) < 0) return -1;

    r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x0070u));             /* 0x05C5EA move.w $70(a4), d5 */
    r->a[0] = (rd8(m, a4 + 0x0062u) != 0u) ? 0x000C29D0u : 0x000C29B6u; /* 0x05C5EE..05C5FA */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x0024u);    /* 0x05C600 movem.w $24(a4), d0-d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x0026u);
    r->d[2] = set_word(r->d[2], rd16(m, a4 + 0x006Au));             /* 0x05C606 move.w $6a(a4), d2 */
    push_long(m, r, 0x0005C610u);                                   /* 0x05C60A jsr $2ecce.l */
    if (Gl_02ECCE(m, r) < 0) return -1;

    uint16_t w6a = rd16(m, a4 + 0x006Au);                           /* 0x05C610 move.w $6a(a4), d2 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)w6a * (int32_t)(int16_t)(uint16_t)r->d[0]); /* 0x05C614 muls.w d2, d0 */
    r->d[1] = (uint32_t)((int32_t)(int16_t)w6a * (int32_t)(int16_t)(uint16_t)r->d[1]); /* 0x05C616 muls.w d2, d1 */
    int32_t z = ((int32_t)(int16_t)rd16(m, a5 + 0x691Eu)) << 8;     /* 0x05C618..05C61E */
    r->d[2] = (uint32_t)z;
    uint32_t old10 = rd32(m, a4 + 0x0010u);                         /* 0x05C620 move.l $10(a4), d4 */
    r->d[4] = old10;
    wr32(m, a4 + 0x0008u, r->d[0]);                                 /* 0x05C624 movem.l d0-d2, $8(a4) */
    wr32(m, a4 + 0x000Cu, r->d[1]);
    wr32(m, a4 + 0x0010u, (uint32_t)z);
    r->d[2] = (uint32_t)z - old10;                                  /* 0x05C62A sub.l d4, d2 */
    wr32(m, a4 + 0x0020u, r->d[2]);                                 /* 0x05C62C move.l d2, $20(a4) */
    r->d[2] = set_word(r->d[2], 3u);                                /* 0x05C630 move.w #$3, d2 */
    return Gl_03058A(m, r);                                         /* 0x05C634 jmp $3058a.l */
}
