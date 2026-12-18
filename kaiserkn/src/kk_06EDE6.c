/* ROM 0x06EDE6: sanitize 4-char high-score initials at A0 (replace '/'/'#' with ' ', censor "SEX"/"KKK" to "AAA"). */
#include "kk_auto.h"

/* ROM 0x06EE32: check 3 bytes at A0 against null-terminated 4-byte table at 0x06EE6C; D0.b=0 if matched else 0xFF. */
static int sKk_06EE32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1;
    uint8_t d0b, d1b, d2b;

    r->a[7] -= 12u;                                                /* 0x06EE32 movem.l a0-a2,-(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);

    a1 = 0x0006EE6Cu;                                              /* 0x06EE36 lea.l $6ee6c(pc),a1 */
    d0b = rd8(m, r->a[0]);                                         /* 0x06EE3A move.b (a0),d0 */
    d1b = rd8(m, r->a[0] + 1u);                                    /* 0x06EE3C move.b $1(a0),d1 */
    d2b = rd8(m, r->a[0] + 2u);                                    /* 0x06EE40 move.b $2(a0),d2 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;

    for (;;) {
        if (rd32(m, a1) == 0u) {                                   /* 0x06EE44..0x06EE46 tst.l (a1) ; beq.b $6ee62 */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFFu;             /* 0x06EE62 move.b #$ff,d0 */
            break;
        }
        if (rd8(m, a1) == d0b && rd8(m, a1 + 1u) == d1b && rd8(m, a1 + 2u) == d2b) { /* 0x06EE48..0x06EE56 */
            r->d[0] &= 0xFFFFFF00u;                                /* 0x06EE58 clr.b d0 */
            break;
        }
        a1 += 4u;                                                  /* 0x06EE5C addq.w #$4,a1 */
    }

    r->a[0] = rd32(m, r->a[7] + 0u);                               /* 0x06EE66 movem.l (a7)+,a0-a2 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                                                 /* 0x06EE6A rts */
    return 0;
}

/* ROM 0x06EE20: overwrite 3 bytes at A0 with 'A' (0x41). */
static int sKk_06EE20(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, r->a[0], 0x41u);                                        /* 0x06EE20 move.b #$41,(a0) */
    wr8(m, r->a[0] + 1u, 0x41u);                                   /* 0x06EE24 move.b #$41,$1(a0) */
    wr8(m, r->a[0] + 2u, 0x41u);                                   /* 0x06EE2A move.b #$41,$2(a0) */
    r->a[7] += 4u;                                                 /* 0x06EE30/0x06EE18 rts */
    return 0;
}

/* ROM 0x06EDFE: sanitize character and 3-char word starting at A0. */
static int sKk_06EDFE(const f3mem_t *m, f3regs_t *r)
{
    uint8_t c = rd8(m, r->a[0]);                                   /* 0x06EDFE..0x06EE04 */

    if (c == 0x2Fu || c == 0x23u) {                                /* 0x06EE02..0x06EE08 beq.b $6ee1a */
        wr8(m, r->a[0], 0x20u);                                    /* 0x06EE1A move.b #$20,(a0) */
    } else {
        push_long(m, r, 0x0006EE0Eu);                              /* 0x06EE0A jsr $6ee32(pc) */
        sKk_06EE32(m, r);
        if ((int8_t)(uint8_t)r->d[0] >= 0) {                       /* 0x06EE0E..0x06EE10 tst.b d0 ; bmi.b $6ee18 */
            push_long(m, r, 0x0006EE18u);                          /* 0x06EE12 jsr $6ee20.l */
            sKk_06EE20(m, r);
        }
    }
    r->a[7] += 4u;                                                 /* 0x06EE18 rts */
    return 0;
}

int Kk_06EDE6(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0006EDEAu);                                  /* 0x06EDE6 jsr $6edfe(pc) */
    sKk_06EDFE(m, r);
    r->a[0] += 1u;                                                 /* 0x06EDEA addq.w #$1,a0 */

    push_long(m, r, 0x0006EDF0u);                                  /* 0x06EDEC jsr $6edfe(pc) */
    sKk_06EDFE(m, r);
    r->a[0] += 1u;                                                 /* 0x06EDF0 addq.w #$1,a0 */

    push_long(m, r, 0x0006EDF6u);                                  /* 0x06EDF2 jsr $6edfe(pc) */
    sKk_06EDFE(m, r);
    r->a[0] += 1u;                                                 /* 0x06EDF6 addq.w #$1,a0 */

    push_long(m, r, 0x0006EDFCu);                                  /* 0x06EDF8 jsr $6edfe(pc) */
    sKk_06EDFE(m, r);

    r->a[7] += 4u;                                                 /* 0x06EDFC rts */
    return 0;
}
