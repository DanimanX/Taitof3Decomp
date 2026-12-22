#include "kk_auto.h"

/* ROM 0x084A0C: injected scene segments. The listed start is not an instruction boundary.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_084A0A(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    switch (r->pc) {
    case 0x00084A0Cu: goto L084A0C;
    case 0x00084A12u: goto L084A12;
    case 0x00084A24u: goto L084A24;
    case 0x00084A36u: goto L084A36;
    case 0x00084A48u: goto L084A48;
    case 0x00084A5Au: goto L084A5A;
    case 0x00084A6Cu: goto L084A6C;
    case 0x00084A7Eu: goto L084A7E;
    case 0x00084A90u: goto L084A90;
    case 0x00084AA2u: goto L084AA2;
    default: return -1;
    }
L084A0C:
    /* 0x084A0C jsr $27fa.l */ push_long(m, r, 0x00084A12u); r->pc = 0x27FAu; return 0;
L084A12:
    /* 0x084A12 move.l #$e40001f, d0 */ r->d[0] = 0x0E40001Fu;
    /* 0x084A18 lea.l $84ae4.l, a0 */ r->a[0] = 0x00084AE4u;
    /* 0x084A1E jsr $27fa.l */ push_long(m, r, 0x00084A24u); r->pc = 0x27FAu; return 0;
L084A24:
    /* 0x084A24 move.l #$e60001f, d0 */ r->d[0] = 0x0E60001Fu;
    /* 0x084A2A lea.l $84aa4.l, a0 */ r->a[0] = 0x00084AA4u;
    /* 0x084A30 jsr $27fa.l */ push_long(m, r, 0x00084A36u); r->pc = 0x27FAu; return 0;
L084A36:
    /* 0x084A36 move.l #$1200001f, d0 */ r->d[0] = 0x1200001Fu;
    /* 0x084A3C lea.l $84b24.l, a0 */ r->a[0] = 0x00084B24u;
    /* 0x084A42 jsr $27fa.l */ push_long(m, r, 0x00084A48u); r->pc = 0x27FAu; return 0;
L084A48:
    /* 0x084A48 move.l #$1b00001f, d0 */ r->d[0] = 0x1B00001Fu;
    /* 0x084A4E lea.l $84b24.l, a0 */ r->a[0] = 0x00084B24u;
    /* 0x084A54 jsr $27fa.l */ push_long(m, r, 0x00084A5Au); r->pc = 0x27FAu; return 0;
L084A5A:
    /* 0x084A5A move.l #$1f20001f, d0 */ r->d[0] = 0x1F20001Fu;
    /* 0x084A60 lea.l $84b64.l, a0 */ r->a[0] = 0x00084B64u;
    /* 0x084A66 jsr $27fa.l */ push_long(m, r, 0x00084A6Cu); r->pc = 0x27FAu; return 0;
L084A6C:
    /* 0x084A6C move.l #$1f40001f, d0 */ r->d[0] = 0x1F40001Fu;
    /* 0x084A72 lea.l $85b3c.l, a0 */ r->a[0] = 0x00085B3Cu;
    /* 0x084A78 jsr $27fa.l */ push_long(m, r, 0x00084A7Eu); r->pc = 0x27FAu; return 0;
L084A7E:
    /* 0x084A7E move.l #$e00001f, d0 */ r->d[0] = 0x0E00001Fu;
    /* 0x084A84 lea.l $85b7c.l, a0 */ r->a[0] = 0x00085B7Cu;
    /* 0x084A8A jsr $27fa.l */ push_long(m, r, 0x00084A90u); r->pc = 0x27FAu; return 0;
L084A90:
    /* 0x084A90 move.l #$1f60001f, d0 */ r->d[0] = 0x1F60001Fu;
    /* 0x084A96 lea.l $85b7c.l, a0 */ r->a[0] = 0x00085B7Cu;
    /* 0x084A9C jsr $27fa.l */ push_long(m, r, 0x00084AA2u); r->pc = 0x27FAu; return 0;
L084AA2:
    /* 0x084AA2 rts  */ r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;
}
