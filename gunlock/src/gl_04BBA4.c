/* ROM 0x04BBA4: start the object's motion handler.  The caller's D0.w/D1.w
 * seed the vector words at $48/$4a(a4); the handler is armed at $60(a4) with
 * 0x02A9D4, its parameter block at $40(a4) with one of two ROM records picked
 * by bit 0 of the pad/joy word at -$7f0a(a5) (0x4000F6), and $44(a4) with the
 * matching offset ($00 or $20).
 *
 *   04BBA4 movem.w d0-d1,$48(a4)
 *   04BBAA move.w #$24,$46(a4)
 *   04BBB0 move.w -$7f0a(a5),d0 ; andi.w #$3,d0 ; move.w d0,$34(a4)
 *   04BBBC lea $c565c.l,a0 ; moveq #$0,d0
 *   04BBC4 btst.b #$0,-$7f0a(a5) ; beq ; lea $c564a.l,a0 ; moveq #$20,d0
 *   04BBD4 move.l a0,$40(a4) ; move.b d0,$44(a4) ; move.l #$2a9d4,$60(a4)
 *   04BBE4 bra.w $4bc7a
 *
 * The branch into 0x04BC7A has no rts of its own, so that state is inlined
 * here in the order the ROM runs it. */
#include "gl_auto.h"

int Gl_04BBA4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    wr16(m, a4 + 0x0048u, (uint16_t)r->d[0]);       /* 0x04BBA4 movem.w d0-d1,$48(a4) */
    wr16(m, a4 + 0x004Au, (uint16_t)r->d[1]);
    wr16(m, a4 + 0x0046u, 0x0024u);                 /* 0x04BBAA move.w #$24,$46(a4) */

    r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x7F0Au)); /* 0x04BBB0 move.w -$7f0a(a5),d0 */
    r->d[0] = set_word(r->d[0],                 /* 0x04BBB4 andi.w #$3,d0 */
                       (uint16_t)((uint16_t)r->d[0] & 0x0003u));
    wr16(m, a4 + 0x0034u, (uint16_t)r->d[0]);       /* 0x04BBB8 move.w d0,$34(a4) */

    r->a[0] = 0x000C565Cu;                          /* 0x04BBBC lea $c565c.l,a0 */
    r->d[0] = 0u;                                   /* 0x04BBC2 moveq #$0,d0 */
    if ((rd8(m, a5 - 0x7F0Au) & 0x01u) != 0u) {     /* 0x04BBC4 btst.b #$0,-$7f0a(a5) ; beq.b */
        r->a[0] = 0x000C564Au;                      /* 0x04BBCC lea $c564a.l,a0 */
        r->d[0] = 0x00000020u;                      /* 0x04BBD2 moveq #$20,d0 */
    }
    wr32(m, a4 + 0x0040u, r->a[0]);                 /* 0x04BBD4 move.l a0,$40(a4) */
    wr8(m, a4 + 0x0044u, (uint8_t)(r->d[0] & 0xFFu)); /* 0x04BBD8 move.b d0,$44(a4) */
    wr32(m, a4 + 0x0060u, 0x0002A9D4u);             /* 0x04BBDC move.l #$2a9d4,$60(a4) */

    /* 0x04BBE4 bra.w $4bc7a -- the next state follows with no rts */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x0048u); /* 0x04BC7A movem.w $48(a4),d0-d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x004Au);
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x0046u)); /* 0x04BC80 move.w $46(a4),d3 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint32_t)rd8(m, a4 + 0x0044u); /* 0x04BC84 move.b $44(a4),d4 */
    r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x0034u)); /* 0x04BC88 move.w $34(a4),d5 */
    r->a[0] = rd32(m, a4 + 0x0040u);                /* 0x04BC8C movea.l $40(a4),a0 */
    r->a[1] = rd32(m, a4 + 0x0060u);                /* 0x04BC90 movea.l $60(a4),a1 */

    if (r->a[1] != 0x0002A9D4u) {                   /* 0x04BC94 jsr (a1) */
        return -1;                                  /* dispatch target not translated */
    }
    push_long(m, r, 0x04BC96u);
    if (Gl_02A9D4(m, r) < 0) {
        return -1;
    }

    wr16(m, a4 + 0x0024u, (uint16_t)r->d[0]);       /* 0x04BC96 movem.w d0-d1,$24(a4) */
    wr16(m, a4 + 0x0026u, (uint16_t)r->d[1]);
    if ((int16_t)(uint16_t)r->d[1] < (int16_t)0xFF48) { /* 0x04BC9C cmpi.w #$ff48,d1 ; bge.b */
        wr16(m, a4, 0u);                            /* 0x04BCA2 clr.w (a4) */
    }
    r->a[7] += 4u;                                  /* 0x04BCA4 rts */
    return 0;
}
