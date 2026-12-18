/* ROM 0x06FB16: emit ordinal tile-map longs ("1ST".."9TH", "<n>TH", or "100TH") for rank D7.w+1 descending from A0. */
#include "kk_auto.h"

/* ROM 0x048114: emit null-terminated ASCII string at A1 as tile longs descending from A0 via Kk_04811C. */
static int sKk_048114(const f3mem_t *m, f3regs_t *r)
{
    for (;;) {
        uint16_t d0w = (uint16_t)rd8(m, r->a[1]);                  /* 0x048114..0x048116 clr.w d0 ; move.b (a1)+,d0 */
        r->d[0] = set_word(r->d[0], d0w);
        r->a[1] += 1u;
        if (d0w == 0u) {                                           /* 0x048118 bne.b $48112 */
            break;
        }
        push_long(m, r, 0x00048114u);                              /* 0x048112 bsr.b $4811c */
        if (Kk_04811C(m, r) < 0) {
            return -1;
        }
    }
    r->a[7] += 4u;                                                 /* 0x04811A rts */
    return 0;
}

int Kk_06FB16(const f3mem_t *m, f3regs_t *r)
{
    uint16_t rank = (uint16_t)((uint16_t)r->d[7] + 1u);            /* 0x06FB16..0x06FB1A moveq #0,d4 ; move.w d7,d4 ; addq.w #1,d4 */
    uint16_t quot, rem;

    r->d[4] = (uint32_t)rank;
    if (rank == 0x0064u) {                                         /* 0x06FB1C..0x06FB20 cmpi.w #$64,d4 ; bne.b $6fb2c */
        r->a[1] = 0x0006F9E2u;                                     /* 0x06FB22 lea.l $6f9e2(pc),a1 */
        return sKk_048114(m, r);                                   /* 0x06FB26 jmp $48114.l */
    }

    r->a[0] -= 4u;                                                 /* 0x06FB2C clr.l -(a0) */
    wr32(m, r->a[0], 0u);
    quot = (uint16_t)(rank / 10u);                                 /* 0x06FB2E divu.w #$a,d4 */
    rem = (uint16_t)(rank % 10u);
    r->d[4] = ((uint32_t)rem << 16) | (uint32_t)quot;
    if (quot == 0u) {                                              /* 0x06FB32 beq.b $6fb62 */
        uint16_t idx;
        r->a[0] -= 4u;                                             /* 0x06FB62 clr.l -(a0) */
        wr32(m, r->a[0], 0u);
        idx = (uint16_t)(rem - 1u);                                /* 0x06FB64..0x06FB66 swap d4 ; subq.w #$1,d4 */
        r->d[4] = ((uint32_t)quot << 16) | (uint32_t)idx;
        r->a[1] = 0x0006F9BAu + (uint32_t)((int32_t)(int16_t)idx * 4); /* 0x06FB68 lea.l $fe50(pc,d4.w*4),a1 */
        return sKk_048114(m, r);                                   /* 0x06FB6E jmp $48114.l */
    }

    r->d[0] = set_word(r->d[0], (uint16_t)(quot + 0x0030u));       /* 0x06FB34..0x06FB36 move.w d4,d0 ; addi.w #$30,d0 */
    push_long(m, r, 0x0006FB40u);                                  /* 0x06FB3A jsr $4811c.l */
    if (Kk_04811C(m, r) < 0) {
        return -1;
    }

    r->d[4] = ((uint32_t)quot << 16) | (uint32_t)rem;              /* 0x06FB40 swap d4 */
    r->d[0] = set_word(r->d[0], (uint16_t)(rem + 0x0030u));        /* 0x06FB42..0x06FB44 move.w d4,d0 ; addi.w #$30,d0 */
    push_long(m, r, 0x0006FB4Eu);                                  /* 0x06FB48 jsr $4811c.l */
    if (Kk_04811C(m, r) < 0) {
        return -1;
    }

    r->d[0] = set_word(r->d[0], 0x0054u);                          /* 0x06FB4E move.w #$54,d0 */
    push_long(m, r, 0x0006FB58u);                                  /* 0x06FB52 jsr $4811c.l */
    if (Kk_04811C(m, r) < 0) {
        return -1;
    }

    r->d[0] = set_word(r->d[0], 0x0048u);                          /* 0x06FB58 move.w #$48,d0 */
    return Kk_04811C(m, r);                                        /* 0x06FB5C jmp $4811c.l */
}
