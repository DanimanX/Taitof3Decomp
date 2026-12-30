/* ROM 0x080D9A: check secret input state *(A5-0x045C) / *(A5-0x0450) and display sprite text via 0x080DC8. */
#include "pb_auto.h"

/* ROM 0x080DC8: draw sprite sequence from ROM table 0x080DFC using 0x002A70. */
static int sub_080DC8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x00080DFCu;                     /* 0x080DC8 lea.l $80dfc(pc), a0 */
    uint32_t d1 = set_word(r->d[1], 0x0030u);      /* 0x080DCC move.w #$30, d1 */
    uint32_t d2 = set_word(r->d[2], 0x00C8u);      /* 0x080DD0 move.w #$c8, d2 */
    uint32_t d0;
    int rc;

    for (;;) {
        d0 = rd32(m, a0);                          /* 0x080DD4 move.l (a0)+, d0 */
        a0 += 4u;
        if ((int32_t)d0 < 0) {                     /* 0x080DD6 bmi.b $80df6 */
            d1 = set_word(d1, (uint16_t)(d1 + 8u)); /* 0x080DF6 addq.w #$8, d1 */
            continue;                              /* 0x080DF8 bra.b $80dd4 */
        }
        if (d0 == 0u) {                            /* 0x080DD8 beq.b $80dfa */
            break;
        }

        push_word(m, r, 0x0000u);                  /* 0x080DDA move.w #$0, -(a7) */
        push_word(m, r, 0x0127u);                  /* 0x080DDE move.w #$127, -(a7) */
        push_word(m, r, (uint16_t)d2);             /* 0x080DE2 move.w d2, -(a7) */
        push_word(m, r, (uint16_t)d1);             /* 0x080DE4 move.w d1, -(a7) */
        push_word(m, r, 0x0000u);                  /* 0x080DE6 move.w #$0, -(a7) */
        push_long(m, r, d0);                       /* 0x080DEA move.l d0, -(a7) */
        r->a[0] = a0;
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;
        push_long(m, r, 0x00080DF2u);              /* 0x080DEC jsr $2a70.l */
        if ((rc = Pb_002A70(m, r)) < 0) return rc;
        r->a[7] += 14u;                            /* 0x080DF2 lea.l $e(a7), a7 */
        a0 = r->a[0];
        d1 = set_word(r->d[1], (uint16_t)(r->d[1] + 8u)); /* 0x080DF6 addq.w #$8, d1 */
        d2 = r->d[2];
    }

    r->a[0] = a0;
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[7] += 4u;                                 /* 0x080DFA rts */
    return 0;
}

int Pb_080D9A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = rd32(m, a5 - 0x0450u);           /* 0x080D9E movea.l -$450(a5), a0 */
    uint32_t a1 = rd32(m, a5 - 0x045Cu);           /* 0x080DA2 movea.l -$45c(a5), a1 */
    uint8_t b;
    int rc;

    wr8(m, a5 - 0x0442u, 0x00u);                   /* 0x080D9A sf.b -$442(a5) */
    r->a[0] = a0;
    r->a[1] = a1;

    b = rd8(m, a1);                                /* 0x080DA6 move.b (a1), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    if (b != 0u) {                                 /* 0x080DA8 bne.w $80b24 */
        wr16(m, a5 - 0x0448u, 0u);                 /* 0x080B24 clr.w -$448(a5) */
        r->a[7] += 4u;                             /* 0x080B28 rts */
        return 0;
    }

    b = rd8(m, a0);                                /* 0x080DAC move.b (a0), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    if (b == 0u) {                                 /* 0x080DAE beq.w $80dbe */
        push_long(m, r, 0x00080DC2u);              /* 0x080DBE bsr.w $80dc8 */
        if ((rc = sub_080DC8(m, r)) < 0) return rc;
        wr8(m, a5 - 0x0442u, 0xFFu);               /* 0x080DC2 st.b -$442(a5) */
        r->a[7] += 4u;                             /* 0x080DC6 rts */
        return 0;
    }

    /* 0x080DB2..0x080DBA cmpi.b #$10, d0 ; bne.w $80b24 ; bra.w $80b24 */
    wr16(m, a5 - 0x0448u, 0u);                     /* 0x080B24 clr.w -$448(a5) */
    r->a[7] += 4u;                                 /* 0x080B28 rts */
    return 0;
}
