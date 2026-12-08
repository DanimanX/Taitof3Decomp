/* ROM 0x03D820: when the flag byte at A5+0x68E0 is negative, clear the D7
 * words from A4+0x80 on and hand the object to the 0x03D850 handler; otherwise
 * queue the 0x40 entry against the PC-relative descriptor 0x03D88E through
 * 0x02941E. */
#include "gl_auto.h"

int Gl_03D820(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 + 0x68E0u) & 0x80u) {                /* 0x03D820 tst.b $68e0(a5) ; 0x03D824 bmi */
        uint32_t a4 = r->a[4];

        r->d[7] = set_word(r->d[7], rd16(m, a4 + 0x68u));      /* 0x03D836 move.w $68(a4),d7 */
        r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u)); /* 0x03D83A subq.w #1,d7 */
        r->a[0] = a4 + 0x0080u;                        /* 0x03D83C lea $80(a4),a0 */
        r->d[0] = set_word(r->d[0], 0u);               /* 0x03D840 moveq #0,d0 */
        for (;;) {                                     /* 0x03D842 move.w d0,(a0)+ ; 0x03D844 dbra */
            wr16(m, r->a[0], (uint16_t)r->d[0]);
            r->a[0] += 2u;
            r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));
            if ((uint16_t)r->d[7] != 0xFFFFu)
                continue;
            break;
        }
        wr32(m, a4 + 0x04u, 0x0003D850u);              /* 0x03D848 move.l #$3d850,$4(a4) */
        /* 0x03D84E falls through into 0x03D850 (not translated) */
        return -1;
    }

    r->d[0] = set_word(r->d[0], 0x0040u);              /* 0x03D826 move.w #$40,d0 */
    r->a[0] = 0x0003D88Eu;                             /* 0x03D82A lea $3d88e(pc),a0 */
    push_long(m, r, 0x0003D834u);                      /* 0x03D82E jsr $2941e */
    Gl_02941E(m, r);
    r->a[7] += 4u;                                     /* 0x03D834 rts */
    return 0;
}
