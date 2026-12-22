/* ROM 0x01AB56: fighter code, one entry per move (A2+0x58 = move number, reached with jmp through a word table); table
 * 0x01A0F8: 0x01AB56 (move 29), 0x01AB5A (move 2A), 0x01AB5E (move 25), 0x01AB8C (move 27), 0x01ABA0 (move 28); other entries
 * 0x01AB74. */
#include "kk_auto.h"

int Kk_01AB56(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01AB5Au: goto L_01AB5A;
    case 0x01AB5Eu: goto L_01AB5E;
    case 0x01AB74u: goto L_01AB74;
    case 0x01AB8Cu: goto L_01AB8C;
    case 0x01ABA0u: goto L_01ABA0;
    default: goto L_01AB56;
    }
L_01AB56:
    r->pc = 0x005FA4u; return 0;                                       /* 0x01AB56 jmp $5fa4.w */
L_01AB5A:
    r->pc = 0x005FA4u; return 0;                                       /* 0x01AB5A jmp $5fa4.w */
L_01AB5E:
    wr16(m, a2 + 0x5Au, 0x0010u);                                      /* 0x01AB5E move.w #$10, $5a(a2) */
    wr16(m, a2 + 0x10u, 0x000Cu);                                      /* 0x01AB64 move.w #$c, $10(a2) */
    if (rd16(m, 0x1FFFFEu) != 0x0001u) goto L_01AB80;                  /* 0x01AB6A..0x01AB72 cmpi.w #$1, $1ffffe.l ; bne.b $1ab80 ; the ROM word is 3, so the game never takes this path (entry 0x01AB74 only for the capture) */
L_01AB74:
    wr32(m, a2 + 0xB8u, 0x1ABB4u);                                     /* 0x01AB74..0x01AB7C move.l #$1abb4, $b8(a2) ; jmp $605a.w */
    r->pc = 0x00605Au; return 0;
L_01AB80:
    wr32(m, a2 + 0xB8u, 0x1ABBAu);                                     /* 0x01AB80..0x01AB88 move.l #$1abba, $b8(a2) ; jmp $605a.w */
    r->pc = 0x00605Au; return 0;
L_01AB8C:
    wr32(m, a2 + 0xB8u, 0u);                                           /* 0x01AB8C clr.l $b8(a2) */
    wr16(m, a2 + 0x5Au, 0x0012u);                                      /* 0x01AB90 move.w #$12, $5a(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                      /* 0x01AB96..0x01AB9C move.w #$a, $10(a2) ; jmp $605a.w */
    r->pc = 0x00605Au; return 0;
L_01ABA0:
    wr32(m, a2 + 0xB8u, 0u);                                           /* 0x01ABA0 clr.l $b8(a2) */
    wr16(m, a2 + 0x5Au, 0x0013u);                                      /* 0x01ABA4 move.w #$13, $5a(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                      /* 0x01ABAA..0x01ABB0 move.w #$a, $10(a2) ; jmp $605a.w */
    r->pc = 0x00605Au; return 0;
}
