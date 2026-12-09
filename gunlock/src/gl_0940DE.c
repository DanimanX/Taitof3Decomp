/* ROM 0x0940DE: per-frame object update: if the frame's flag byte bit0 is clear,
 * call the shared 0x02D044 helper with (A4+8, A4+0xC, 0x22, word at A4+0x44) and
 * store the returned words to A4+0x24 / A4+0x26; then bump the word at A4+0x78. */
#include "gl_auto.h"

int Gl_0940DE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t flagbyte;
    uint32_t d0, d1, d3, d4;
    uint16_t w;

    /* 0x0940DE btst.b #$0,$79(a4) : bit 0 of the byte at A4+0x79 */
    flagbyte = rd8(m, a4 + 0x0079u);

    /* 0x0940E4 bne.b $9410a : taken when bit0 is set -> skip the helper call */
    if ((flagbyte & 1u) == 0u) {
        /* 0x0940E6 lea.l $c45b4.l,a0 */
        r->a[0] = 0x000C45B4u;

        /* 0x0940EC move.l $8(a4),d0 */
        d0 = rd32(m, a4 + 0x0008u);
        r->d[0] = d0;

        /* 0x0940F0 move.l $c(a4),d1 */
        d1 = rd32(m, a4 + 0x000Cu);
        r->d[1] = d1;

        /* 0x0940F4 move.w #$22,d3 : only the low word changes */
        d3 = (r->d[3] & 0xFFFF0000u) | 0x0022u;
        r->d[3] = d3;

        /* 0x0940F8 move.w $44(a4),d4 : zero-extended word */
        d4 = (uint32_t)rd16(m, a4 + 0x0044u);
        r->d[4] = d4;

        /* 0x0940FC jsr $2d044.l : push the return address, callee pops it */
        push_long(m, r, 0x00094102u);
        Gl_02D044(m, r);

        /* 0x094102 move.w d0,$24(a4) */
        wr16(m, r->a[4] + 0x0024u, (uint16_t)r->d[0]);

        /* 0x094106 move.w d1,$26(a4) */
        wr16(m, r->a[4] + 0x0026u, (uint16_t)r->d[1]);
    }

    /* 0x09410A addq.w #$1,$78(a4) */
    w = (uint16_t)(rd16(m, r->a[4] + 0x0078u) + 1u);
    wr16(m, r->a[4] + 0x0078u, w);

    /* 0x09410E rts : pop the caller's return address */
    (void)sp;
    r->a[7] = sp + 4u;
    return 0;
}
