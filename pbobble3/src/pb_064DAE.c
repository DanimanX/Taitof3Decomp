/* ROM 0x064DAE: check bit 0 (and bit 1) of *(A4+4)+0x11, select ROM word table 0x064E4E or 0x064E56, and continue at shared tail 0x064E12. */
#include "pb_auto.h"

/* partial 0x064DFA: shared tail 0x064E12..0x064E3C; advance A5-0x60B0 mod 4, index A0 table, push word, call Pb_002FF8, and restore d0/a0. */
static int tail_064E12(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint16_t d0w;
    int rc;

    d0w = (uint16_t)(rd16(m, a5 - 0x60B0u) + 1u);   /* 0x064E12 addq.w #$1, -$60b0(a5) */
    wr16(m, a5 - 0x60B0u, d0w);
    r->d[0] = set_word(r->d[0], d0w);               /* 0x064E16 move.w -$60b0(a5), d0 */
    if ((int16_t)d0w >= 4) {                        /* 0x064E1A..0x064E1E cmpi.w #$4, d0 ; blt.w $64e28 */
        r->d[0] = 0u;                               /* 0x064E22 moveq #$0, d0 */
        d0w = 0u;
        wr16(m, a5 - 0x60B0u, 0u);                  /* 0x064E24 move.w d0, -$60b0(a5) */
    }

    d0w = rd16(m, a0 + (uint32_t)((int32_t)(int16_t)d0w * 2)); /* 0x064E28 move.w (a0, d0.w * 2), d0 */
    r->d[0] = set_word(r->d[0], d0w);

    push_word(m, r, d0w);                           /* 0x064E2C move.w d0, -(a7) */
    push_long(m, r, 0x00064E34u);                   /* 0x064E2E jsr $2ff8.l */
    if ((rc = Pb_002FF8(m, r)) < 0) {
        return rc;
    }

    r->a[7] += 2u;                                  /* 0x064E34 lea.l $2(a7), a7 */
    r->d[0] = rd32(m, r->a[7]);                     /* 0x064E38 movem.l (a7)+, d0/a0 */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                  /* 0x064E3C rts */
    return 0;
}

int Pb_064DAE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 8u;
    uint32_t a0;
    uint8_t flags;

    r->a[7] = save_sp;                              /* 0x064DAE movem.l d0/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->a[0]);

    a0 = rd32(m, r->a[4] + 4u);                     /* 0x064DB2 movea.l $4(a4), a0 */
    r->a[0] = a0;
    flags = rd8(m, a0 + 0x11u);

    if ((flags & 0x01u) == 0u) {                    /* 0x064DB6..0x064DBC btst.b #$0, $11(a0) ; beq.w $64df4 */
        r->d[0] = rd32(m, save_sp + 0u);            /* 0x064DF4 movem.l (a7)+, d0/a0 */
        r->a[0] = rd32(m, save_sp + 4u);
        r->a[7] = sp + 4u;                          /* 0x064DF8 rts */
        return 0;
    }

    if ((flags & 0x02u) == 0u) {                    /* 0x064DC0..0x064DC6 btst.b #$1, $11(a0) ; bne.b $64dde */
        a0 = 0x00064E4Eu;                           /* 0x064DC8 lea.l $64e4e(pc), a0 ; nop */
        if ((rd8(m, a0 + 0x10u) & 0x08u) != 0u) {   /* 0x064DCE..0x064DD4 btst.b #$3, $10(a0) ; beq.b $64e12 */
            a0 = 0x00064E5Eu;                       /* 0x064DD6 (no capture reaches it yet, not counted) */
        }
    } else {
        a0 = 0x00064E56u;                           /* 0x064DDE lea.l $64e56(pc), a0 ; nop */
        if ((rd8(m, a0 + 0x10u) & 0x08u) != 0u) {   /* 0x064DE4..0x064DEA btst.b #$3, $10(a0) ; beq.b $64e12 */
            a0 = 0x00064E66u;                       /* 0x064DEC (no capture reaches it yet, not counted) */
        }
    }

    r->a[0] = a0;
    return tail_064E12(m, r);                       /* 0x064DDC/0x064DF2 bra.b $64e12 */
}
