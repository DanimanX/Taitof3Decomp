#include "kk_auto.h"

/* ROM 0x08A420: injected scene and object segments. Calls stop at callee entry.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_08A420(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    int take = 0;
    switch (r->pc) {
    case 0x0008A420u: goto L08A420;
    case 0x0008A446u: goto L08A446;
    case 0x0008A44Au: goto L08A44A;
    case 0x0008A452u: goto L08A452;
    case 0x0008A45Cu: goto L08A45C;
    case 0x0008A468u: goto L08A468;
    case 0x0008A46Cu: goto L08A46C;
    case 0x0008A474u: goto L08A474;
    case 0x0008A478u: goto L08A478;
    case 0x0008A480u: goto L08A480;
    default: return -1;
    }
L08A420:
    /* 0x08A420 link.w a6, #$ffe0 */ push_long(m, r, r->a[6]); r->a[6] = r->a[7]; r->a[7] -= 32u;
    /* 0x08A424 move.l #$800000, -$20(a6) */ wr32(m, r->a[6] - 0x20u, 0x00800000u);
    /* 0x08A42C move.l #$2c0000, -$1c(a6) */ wr32(m, r->a[6] - 0x1Cu, 0x002C0000u);
    /* 0x08A434 move.w #$3, -$18(a6) */ wr16(m, r->a[6] - 0x18u, 0x3u);
    /* 0x08A43A lea.l $8a49a(pc), a0 */ r->a[0] = 0x0008A49Au;
    /* 0x08A43E lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x08A442 jsr $87514(pc) */ push_long(m, r, 0x0008A446u); r->pc = 0x00087514u; return 0;
L08A446:
    /* 0x08A446 jsr $8a478(pc) */ push_long(m, r, 0x0008A44Au); r->pc = 0x0008A478u; return 0;
L08A44A:
    /* 0x08A44A move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x08A44E jsr $a86.w */ push_long(m, r, 0x0008A452u); r->pc = 0xA86u; return 0;
L08A452:
    /* 0x08A452 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x08A454 cmpi.b #$2, $760c(a5) */ take = rd8(m, r->a[5] + 0x760Cu) != 0x2u;
    /* 0x08A45A bne.b $8a446 */ if (take) goto L08A446;
L08A45C:
    /* 0x08A45C lea.l $8a4d4(pc), a0 */ r->a[0] = 0x0008A4D4u;
    /* 0x08A460 lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x08A464 jsr $87514(pc) */ push_long(m, r, 0x0008A468u); r->pc = 0x00087514u; return 0;
L08A468:
    /* 0x08A468 jsr $8a478(pc) */ push_long(m, r, 0x0008A46Cu); r->pc = 0x0008A478u; return 0;
L08A46C:
    /* 0x08A46C move.w #$1, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x1u);
    /* 0x08A470 jsr $a86.w */ push_long(m, r, 0x0008A474u); r->pc = 0xA86u; return 0;
L08A474:
    /* 0x08A474 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x08A476 bra.b $8a468 */ goto L08A468;
L08A478:
    /* 0x08A478 lea.l -$6(a6), a2 */ r->a[2] = r->a[6] - 0x6u;
    /* 0x08A47C jsr $874ba(pc) */ push_long(m, r, 0x0008A480u); r->pc = 0x000874BAu; return 0;
L08A480:
    /* 0x08A480 move.w #$234, d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(0x234u);
    /* 0x08A484 move.w #$2c, d1 */ r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(0x2Cu);
    /* 0x08A488 move.w -$20(a6), d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x20u));
    /* 0x08A48C move.w -$1c(a6), d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x1Cu));
    /* 0x08A490 moveq #$0, d4 */ r->d[4] = 0x0u;
    /* 0x08A492 move.w -$18(a6), d4 */ r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[6] - 0x18u));
    /* 0x08A496 bra.w $87558 */ { r->pc = 0x00087558u; return 0; }
}
