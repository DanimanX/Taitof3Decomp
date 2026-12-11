/* ROM 0x007B9A: draw P2 status prompt ("GAME OVER", "INSERT COIN(S)", or "PUSH 2P / TO CONTINUE|START") into layer RAM 0x61C846/0x61C848. */
#include "gl_auto.h"

/* ROM 0x001D58: print inline null-terminated string after jsr into tilemap A0 (row stride 0x80), advancing return PC past string. */
static void sGl_001D58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = rd32(m, r->a[7]);                      /* 0x001D58 movea.l (a7), a1 */
    uint16_t d1 = (uint16_t)r->d[1];

    for (;;) {
        uint8_t ch = rd8(m, a1++);                       /* 0x001D5A move.b (a1)+, d1 */
        d1 = (uint16_t)((d1 & 0xFF00u) | ch);
        if (ch == 0u)                                    /* 0x001D5C beq.b $1d66 */
            break;
        wr16(m, a0, d1);                                 /* 0x001D5E move.w d1, (a0) */
        a0 += 0x80u;                                     /* 0x001D60 lea.l $80(a0), a0 */
    }

    r->d[0] = (a1 + 1u) & ~1u;                           /* 0x001D66..0x001D6A */
    r->d[1] = set_word(r->d[1], d1);
    r->a[0] = a0;
    r->a[1] = a1;
    wr32(m, r->a[7], r->d[0]);                           /* 0x001D6E move.l d0, (a7) */
    r->a[7] += 4u;                                       /* 0x001D70 rts */
}

/* ROM 0x001D72: print null-terminated string at A1 into tilemap A0 (row stride 0x80) with palette/attr in D1.w high byte. */
static void sGl_001D72(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint16_t d1 = (uint16_t)r->d[1];

    for (;;) {
        uint8_t ch = rd8(m, a1++);                       /* 0x001D72 move.b (a1)+, d1 */
        d1 = (uint16_t)((d1 & 0xFF00u) | ch);
        if (ch == 0u)                                    /* 0x001D74 beq.b $1d7e */
            break;
        wr16(m, a0, d1);                                 /* 0x001D76 move.w d1, (a0) */
        a0 += 0x80u;                                     /* 0x001D78 lea.l $80(a0), a0 */
    }

    r->d[1] = set_word(r->d[1], d1);
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                       /* 0x001D7E rts */
}

int Gl_007B9A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((int8_t)rd8(m, a5 - 0x5D1Cu) >= 0) {             /* 0x007B9A..0x007B9E tst.b -$5d1c(a5) ; bpl.b $7be2 */
        r->a[7] += 4u;                                   /* 0x007BE2 rts */
        return 0;
    }
    if ((int8_t)rd8(m, a5 - 0x5CF8u) < 0) {              /* 0x007BA0..0x007BA4 tst.b -$5cf8(a5) ; bmi.b $7be2 */
        r->a[7] += 4u;                                   /* 0x007BE2 rts */
        return 0;
    }

    if (rd8(m, a5 - 0x5D17u) != 0u && rd8(m, a5 - 0x5D4Cu) == 0u) { /* 0x007BA6..0x007BB0 */
        r->d[1] = set_word(r->d[1], 0x4200u);            /* 0x007BB2 move.w #$4200, d1 */
        r->a[0] = 0x0061C848u;                           /* 0x007BB6 lea.l $61c848.l, a0 */
        push_long(m, r, 0x00007BC2u);                    /* 0x007BBC jsr $1d58.l ("   GAME OVER") */
        sGl_001D58(m, r);
        r->a[0] = 0x0061C846u;                           /* 0x007BD0 lea.l $61c846.l, a0 */
        r->a[1] = 0x00007B4Cu;                           /* 0x007BD6 movea.l #$7b4c, a1 */
        push_long(m, r, 0x00007BE2u);                    /* 0x007BDC jsr $1d72.l */
        sGl_001D72(m, r);
        r->a[7] += 4u;                                   /* 0x007BE2 rts */
        return 0;
    }

    if (rd16(m, 0x000FFFFEu) == 2u) {                    /* 0x007BE4 cmpi.w #$2, $ffffe.l ; beq.w $7c84 */
        return -1;                                       /* 0x007C84 (ROM 0xFFFFE == 3, never reached) */
    }

    if (rd16(m, a5 - 0x5D9Cu) == 0u) {                   /* 0x007BF0..0x007BF4 tst.w -$5d9c(a5) ; bne.b $7c58 */
        uint16_t d0 = (uint16_t)(rd16(m, a5 - 0x5D94u) - rd16(m, a5 - 0x5D78u)); /* 0x007BF6..0x007BFA */
        r->d[0] = set_word(r->d[0], d0);
        r->d[1] = set_word(r->d[1], 0x4200u);            /* 0x007C04/0x007C2E move.w #$4200, d1 */
        r->a[0] = 0x0061C848u;                           /* 0x007C08/0x007C32 lea.l $61c848.l, a0 */
        r->a[1] = (d0 == 1u) ? 0x00007B8Du : 0x00007B80u; /* 0x007BFE..0x007C38 */
        push_long(m, r, (d0 == 1u) ? 0x00007C1Au : 0x00007C44u); /* 0x007C14/0x007C3E jsr $1d72.l */
        sGl_001D72(m, r);
        r->a[0] = 0x0061C846u;                           /* 0x007C1A/0x007C44 lea.l $61c846.l, a0 */
        r->a[1] = 0x00007B4Cu;                           /* 0x007C20/0x007C4A movea.l #$7b4c, a1 */
        push_long(m, r, (d0 == 1u) ? 0x00007C2Cu : 0x00007C56u); /* 0x007C26/0x007C50 jsr $1d72.l */
        sGl_001D72(m, r);
        r->a[7] += 4u;                                   /* 0x007C2C/0x007C56 rts */
        return 0;
    }

    r->d[1] = set_word(r->d[1], 0x4200u);                /* 0x007C58 move.w #$4200, d1 */
    r->a[0] = 0x0061C848u;                               /* 0x007C5C lea.l $61c848.l, a0 */
    push_long(m, r, 0x00007C68u);                        /* 0x007C62 jsr $1d58.l ("     PUSH 2P") */
    sGl_001D58(m, r);

    r->a[0] = 0x0061C846u;                               /* 0x007C76 lea.l $61c846.l, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x5D18u));  /* 0x007C7C move.w -$5d18(a5), d0 */
    if ((uint8_t)r->d[0] != 0u) {                        /* 0x007C80->0x007B1C tst.b d0 ; beq.b $7b36 */
        push_long(m, r, 0x00007B26u);                    /* 0x007B20 jsr $1d58.l (" TO CONTINUE") */
        sGl_001D58(m, r);
    } else {
        push_long(m, r, 0x00007B3Cu);                    /* 0x007B36 jsr $1d58.l ("    TO START") */
        sGl_001D58(m, r);
    }
    r->a[7] += 4u;                                       /* 0x007B34/0x007B4A rts */
    return 0;
}
