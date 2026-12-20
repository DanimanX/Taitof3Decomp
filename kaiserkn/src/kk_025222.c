/* ROM 0x025222: fight HUD task entry; loads P1/P2 fighter pointers into A3/A4 and health into D3/D4, sets A3+0xE4 and A4+0xE4 to 0x0A when A5+0x13A4 == 4, and yields one frame via jsr $A86. */
#include "kk_auto.h"

int Kk_025222(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a3, a4;

    if (r->pc != 0x025222u) {
        return -1;
    }

    a3 = a5 + 0x31CCu;                                             /* 0x025222 lea.l $31cc(a5),a3 */
    a4 = a5 + 0x33CCu;                                             /* 0x025226 lea.l $33cc(a5),a4 */
    r->a[3] = a3;
    r->a[4] = a4;
    r->d[3] = set_word(r->d[3], rd16(m, a3 + 0x60u));              /* 0x02522A move.w $60(a3),d3 */
    r->d[4] = set_word(r->d[4], rd16(m, a4 + 0x60u));              /* 0x02522E move.w $60(a4),d4 */
    if (rd16(m, a5 + 0x13A4u) == 4u) {                             /* 0x025232..0x025238 cmpi.w #$4,$13a4(a5) ; bne.b $25246 */
        wr8(m, a3 + 0xE4u, 0x0Au);                                 /* 0x02523A move.b #$a,$e4(a3) */
        wr8(m, a4 + 0xE4u, 0x0Au);                                 /* 0x025240 move.b #$a,$e4(a4) */
    }
    push_word(m, r, 1u);                                           /* 0x025246 move.w #$1,-(a7) */
    push_long(m, r, 0x02524Eu);                                    /* 0x02524A jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}
