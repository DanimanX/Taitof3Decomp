/* ROM 0x026872: draw P1/P2 "1UP"/"2UP" label on layer RAM using 0x001D72 */
#include "gl_auto.h"

/* ROM 0x001D72: write null-terminated string from (A1)+ vertically down A0 (+0x80 per row) with high byte in D1 */
static int sGl_001D72(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint16_t d1 = (uint16_t)r->d[1];

    for (;;) {
        uint8_t ch = rd8(m, a1++); /* 0x001D72 move.b (a1)+, d1 */
        d1 = (uint16_t)((d1 & 0xFF00u) | ch);
        if (ch == 0u) {
            break;                 /* 0x001D74 beq.b $1d7e */
        }
        wr16(m, a0, d1);           /* 0x001D76 move.w d1, (a0) */
        a0 += 0x80u;               /* 0x001D78 lea.l $80(a0), a0 */
    }

    r->d[1] = set_word(r->d[1], d1);
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                 /* 0x001D7E rts */
    return 0;
}

int Gl_026872(const f3mem_t *m, f3regs_t *r)
{
    /* 0x026872 tst.w (a4) ; bne.b $26896 */
    if (rd16(m, r->a[4]) == 0u) {
        /* 0x026876 move.w #$6200,d1 ; lea.l $61c204.l,a0 ; movea.l #$268b6,a1 */
        r->d[1] = set_word(r->d[1], 0x6200u);
        r->a[0] = 0x0061C204u;
        r->a[1] = 0x000268B6u;
        /* 0x026886 jsr $1d72.l */
        push_long(m, r, 0x0002688Cu);
        sGl_001D72(m, r);
        /* 0x02688C move.w #$e2e6,(a0) ; clr.w $80(a0) ; rts */
        wr16(m, r->a[0], 0xE2E6u);
        wr16(m, r->a[0] + 0x80u, 0u);
    } else {
        /* 0x026896 move.w #$6400,d1 ; lea.l $61c884.l,a0 ; clr.w -$80(a0) */
        r->d[1] = set_word(r->d[1], 0x6400u);
        r->a[0] = 0x0061C884u;
        wr16(m, r->a[0] - 0x80u, 0u);
        /* 0x0268A4 movea.l #$268b6,a1 ; jsr $1d72.l */
        r->a[1] = 0x000268B6u;
        push_long(m, r, 0x000268B0u);
        sGl_001D72(m, r);
        /* 0x0268B0 move.w #$e4e6,(a0) ; rts */
        wr16(m, r->a[0], 0xE4E6u);
    }

    r->a[7] += 4u;
    return 0;
}
