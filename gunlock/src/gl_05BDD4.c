/* ROM 0x05BDD4: draw shadow (0x02ACE0) and projected sprite (0x02A04E) for object A4, then update bounds/collision via 0x05BE3A. */
#include "gl_auto.h"

/* 0x0308A4 (no capture reaches it yet, not counted): set byte at A1 + D1.b*0x1C0 for bits in D0 below D2.b. */
static void sGl_0308A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint8_t d1 = 0u;

    do {
        if (((r->d[0] >> (d1 & 31u)) & 1u) != 0u)      /* 0x0308A6 btst.l d1, d0 */
            wr8(m, a1, 0xFFu);                         /* 0x0308AA st.b (a1) */
        a1 += 0x1C0u;                                  /* 0x0308AC lea.l $1c0(a1), a1 */
        r->a[1] = a1;
        d1 = (uint8_t)(d1 + 1u);                       /* 0x0308B0 addq.w #$1, d1 */
        r->d[1] = set_word(r->d[1], d1);
    } while ((uint16_t)d1 < ((uint16_t)r->d[2] & 0xFFu)); /* 0x0308B4 bcs.b $308a6 */
    r->a[7] += 4u;                                     /* 0x0308B6 rts */
}

/* 0x030880 (no capture reaches it yet, not counted): release collision layers at A4+$3C/$3E. */
static void sGl_030880(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[4] + 0x3Cu;

    r->a[0] = a0;                                      /* 0x030880 lea.l $3c(a4), a0 */
    r->d[2] = 8u;                                      /* 0x030884 moveq #$8, d2 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a0);    /* 0x030886 move.b (a0), d0 */
    if ((r->d[0] & 0xFFu) != 0u) {                     /* 0x030888 beq.b $30892 */
        r->a[1] = r->a[5] + 0x464Au;                   /* 0x03088A lea.l $464a(a5), a1 */
        push_long(m, r, 0x00030892u);                  /* 0x03088E jsr $308a4(pc) */
        sGl_0308A4(m, r);
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a0 + 2u); /* 0x030892 move.b $2(a0), d0 */
    if ((r->d[0] & 0xFFu) != 0u) {                     /* 0x030896 beq.b $308a0 */
        r->a[1] = r->a[5] + 0x544Au;                   /* 0x030898 lea.l $544a(a5), a1 */
        push_long(m, r, 0x000308A0u);                  /* 0x03089C jsr $308a4(pc) */
        sGl_0308A4(m, r);
    }
    wr32(m, a0, 0u);                                   /* 0x0308A0 clr.l (a0) */
    r->a[7] += 4u;                                     /* 0x0308A2 rts */
}

/* ROM 0x05BE3A: cull out-of-bounds object or run ground/airborne sprite tick. */
static int sGl_05BE3A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    if (rd8(m, a4 + 0x41u) == 1u) {                    /* 0x05BE3A cmpi.b #$1, $41(a4) ; 0x05BE40 beq.b */
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x24u); /* 0x05BE6E movem.w $24(a4), d0-d1 */
        r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x26u);
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x00D0u)); /* 0x05BE74 addi.w #$d0, d0 */
        if ((uint16_t)r->d[0] <= 0x01A0u && (int16_t)r->d[1] <= 0x0110) { /* 0x05BE78..0x05BE82 */
            r->a[7] += 4u;                             /* 0x05BE84 rts */
            return 0;
        }
        push_long(m, r, 0x0005BE8Cu);                  /* 0x05BE86 jsr $30880.l */
        sGl_030880(m, r);
        wr16(m, a4, 0u);                               /* 0x05BE8C clr.w (a4) */
        r->a[7] += 4u;                                 /* 0x05BE8E rts */
        return 0;
    }

    if ((int32_t)rd32(m, a4 + 0x10u) < 0x4000) {       /* 0x05BE42 cmpi.l #$4000, $10(a4) ; 0x05BE4A bge.b */
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x24u); /* 0x05BE4C movem.w $24(a4), d0-d1 */
        r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x26u);
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x0088u)); /* 0x05BE52 addi.w #$88, d0 */
        if ((uint16_t)r->d[0] > 0x0110u || (int16_t)r->d[1] <= (int16_t)0xFF20u) { /* 0x05BE56..0x05BE60 */
            push_long(m, r, 0x0005BE6Au);              /* 0x05BE64 jsr $30880.l */
            sGl_030880(m, r);
            wr16(m, a4, 0u);                           /* 0x05BE6A clr.w (a4) */
            r->a[7] += 4u;                             /* 0x05BE6C rts */
            return 0;
        }
    }

    if (rd8(m, a4 + 0x64u) != 0u) {                    /* 0x05BE90 tst.b $64(a4) ; 0x05BE94 bne.b */
        r->a[7] += 4u;                                 /* 0x05BEB0 rts */
        return 0;
    }
    if (rd32(m, a4 + 0x10u) == 0u)                     /* 0x05BE96 tst.l $10(a4) ; 0x05BE9A bne.b */
        return Gl_030738(m, r);                        /* 0x05BE9C jmp $30738.l */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x44u); /* 0x05BEA2 move.b $44(a4), d4 */
    r->d[2] = set_word(r->d[2], 4u);                   /* 0x05BEA6 move.w #$4, d2 */
    return Gl_03058A(m, r);                            /* 0x05BEAA jmp $3058a.l */
}

int Gl_05BDD4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int16_t idx;

    r->a[0] = 0x000C2842u;                             /* 0x05BDD4 lea.l $c2842.l, a0 */
    r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x6Eu));  /* 0x05BDDA move.w $6e(a4), d5 */
    r->d[0] = rd32(m, a4 + 0x08u);                     /* 0x05BDDE movem.l $8(a4), d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = 0x00000024u;                             /* 0x05BDE4 moveq #$24, d3 */
    push_long(m, r, 0x0005BDECu);                      /* 0x05BDE6 jsr $2ace0.l */
    if (Gl_02ACE0(m, r) < 0)
        return -1;

    r->a[0] = 0x000C2938u;                             /* 0x05BDEC lea.l $c2938.l, a0 */
    r->d[0] = rd32(m, a4 + 0x08u);                     /* 0x05BDF2 movem.l $8(a4), d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = 0x00000024u;                             /* 0x05BDF8 moveq #$24, d3 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x44u); /* 0x05BDFA move.b $44(a4), d4 */
    idx = (int16_t)rd16(m, a4 + 0x6Eu);                /* 0x05BDFE move.w $6e(a4), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, 0x0005BE1Au + (uint32_t)((int32_t)idx * 2))); /* 0x05BE02 move.w $5be1a(pc, d5.w*2), d5 */
    push_long(m, r, 0x0005BE0Eu);                      /* 0x05BE08 jsr $2a04e.l */
    if (Gl_02A04E(m, r) < 0)
        return -1;

    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);            /* 0x05BE0E movem.w d0-d1, $24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x44u, (uint8_t)r->d[4]);              /* 0x05BE14 move.b d4, $44(a4) */
    return sGl_05BE3A(m, r);                           /* 0x05BE18 bra.b $5be3a */
}
