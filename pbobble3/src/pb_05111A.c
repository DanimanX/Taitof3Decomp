/* ROM 0x05111A: (0x05111A is mid-instruction of 0x051118 move.w #$1a6, -(a7) in routine 0x051110..0x05116A): queue 3 palette fade-in-from-white slots via unrelocated kernel entry $3064, save D5-D6/A2-A3 to (A4), and set state (A6) to $132afc. */
#include "pb_auto.h"

static int call_003064(const f3mem_t *m, f3regs_t *r, uint16_t w0, uint16_t w1,
                       uint16_t w2, uint32_t ptr, uint32_t ret_pc)
{
    push_word(m, r, w0);
    push_word(m, r, w1);
    push_word(m, r, w2);
    push_long(m, r, ptr);
    push_long(m, r, ret_pc);
    r->pc = 0x00003064u;
    return 0;
}

int Pb_05111A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    switch (r->pc) {
    case 0x00051110u: break;
    case 0x00051128u: goto L_051128;
    case 0x00051144u: goto L_051144;
    case 0x0005115Cu: goto L_05115C;
    default: break;
    }

    push_word(m, r, 0x0010u);                       /* 0x051110 move.w #$10, -(a7) */
    push_word(m, r, 0x0006u);                       /* 0x051114 move.w #$6, -(a7) */
    push_word(m, r, 0x01A6u);                       /* 0x051118..0x05111A move.w #$1a6, -(a7) */
    push_long(m, r, 0x00127330u);                   /* 0x05111C move.l #$127330, -(a7) */
    push_long(m, r, 0x00051128u);                   /* 0x051122 jsr $3064.l */
    r->pc = 0x00003064u;
    return 0;

L_051128:
    r->a[7] += 0x0Au;                               /* 0x051128 lea.l $a(a7), a7 */
    return call_003064(m, r, 0x0010u, 0x0006u, 0x0020u, 0x001299F0u, 0x00051144u); /* 0x05112C..0x05113E */

L_051144:
    r->a[7] += 0x0Au;                               /* 0x051144 lea.l $a(a7), a7 */
    return call_003064(m, r, 0x0010u, 0x0006u, 0x01A8u, r->a[2], 0x0005115Cu); /* 0x051148..0x051156 */

L_05115C:
    r->a[7] += 0x0Au;                               /* 0x05115C lea.l $a(a7), a7 */
    wr32(m, a4 + 0u, r->d[5]);                      /* 0x051160 movem.l d5-d6/a2-a3, (a4) */
    wr32(m, a4 + 4u, r->d[6]);
    wr32(m, a4 + 8u, r->a[2]);
    wr32(m, a4 + 12u, r->a[3]);
    wr32(m, r->a[6], 0x00132AFCu);                  /* 0x051164 move.l #$132afc, (a6) */
    r->pc = rd32(m, r->a[7]);                       /* 0x05116A rts */
    r->a[7] += 4u;
    return 0;
}
