/* ROM 0x0A47C6: player control gate - skip when mode word A5+0x34FA is set
 * with mode A5-0x6104 == 5, else pick the D2 table (0x61C086 / 0x61C0A8) and
 * the masked input long A5-0x6108 (bit 2 / bit 3) for 0x0A485C, then dispatch
 * 0x000AD6 / 0x000B00 / 0x0A44AA on the flag byte at A5-0x6105. */
#include "ea_auto.h"

int Ea_0A47C6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    /* 0x0A47C6 cmpi.w #$5,-$6104(a5) ; bne ; tst.w $34fa(a5) ; beq ; rts */
    if (rd16(m, a5 - 0x6104u) == 5u && rd16(m, a5 + 0x34FAu) != 0u)
        goto rts;

    /* 0x0A47D6 btst.b #$0,-$6105(a5) ; bne $a4808 */
    if ((rd8(m, a5 - 0x6105u) & 0x01u) == 0)
        goto path_bit0_clear;

    /* ---- 0x0A4808: bit 0 of A5-0x6105 is set ---- */
    /* 0x0A4808 btst.b #$0,-$7f32(a5) ; bne $a485a */
    if (rd8(m, a5 - 0x7F32u) & 0x01u)
        goto rts;
    /* 0x0A4810 btst.b #$1,-$6105(a5) ; bne $a485a */
    if (rd8(m, a5 - 0x6105u) & 0x02u)
        goto rts;

    /* 0x0A4818 move.l #$61c0a8,d2 ; move.l -$6108(a5),d1 ; andi.l #$8,d1 */
    r->d[2] = 0x0061C0A8u;
    r->d[1] = rd32(m, a5 - 0x6108u) & 0x00000008u;
    /* 0x0A4828 bsr.w $a485c */
    push_long(m, r, 0x0A482Cu);
    Ea_0A485C(m, r);

    /* 0x0A482C tst.b -$7f70(a5) ; bne $a4856 */
    if (rd8(m, a5 - 0x7F70u) != 0)
        goto call_a44aa;
    /* 0x0A4832 tst.w -$7f2d(a5) ; bne $a4856 */
    if (rd16(m, a5 - 0x7F2Du) != 0)
        goto call_a44aa;
    /* 0x0A4838 btst.b #$3,-$6105(a5) ; bne $a484c */
    if (rd8(m, a5 - 0x6105u) & 0x08u)
        goto call_b00;
    /* 0x0A483E: falls through to 0x0A4840 */
    goto call_ad6;

path_bit0_clear:
    /* ---- 0x0A47DE: bit 0 of A5-0x6105 is clear ---- */
    /* 0x0A47DE move.l #$61c086,d2 ; move.l -$6108(a5),d1 ; andi.l #$4,d1 */
    r->d[2] = 0x0061C086u;
    r->d[1] = rd32(m, a5 - 0x6108u) & 0x00000004u;
    /* 0x0A47EE bsr.w $a485c */
    push_long(m, r, 0x0A47F2u);
    Ea_0A485C(m, r);

    /* 0x0A47F2 tst.b -$7f70(a5) ; bne $a4856 */
    if (rd8(m, a5 - 0x7F70u) != 0)
        goto call_a44aa;
    /* 0x0A47F8 tst.w -$7f2d(a5) ; bne $a4856 */
    if (rd16(m, a5 - 0x7F2Du) != 0)
        goto call_a44aa;
    /* 0x0A47FE btst.b #$2,-$6105(a5) ; bne $a484c */
    if (rd8(m, a5 - 0x6105u) & 0x04u)
        goto call_b00;
    /* 0x0A4806 bra.b $a4840 */

call_ad6:
    /* 0x0A4840 jsr $ad6.l ; tst.b d0 ; beq $a4856 ; bra $a485a */
    push_long(m, r, 0x0A4846u);
    Ea_000AD6(m, r);
    if ((r->d[0] & 0xFFu) == 0)
        goto call_a44aa;
    goto rts;

call_b00:
    /* 0x0A484C jsr $b00.l ; tst.b d0 ; bne $a485a */
    push_long(m, r, 0x0A4852u);
    Ea_000B00(m, r);
    if ((r->d[0] & 0xFFu) != 0)
        goto rts;
    /* fall through to 0x0A4856 */

call_a44aa:
    /* 0x0A4856 bsr.w $a44aa */
    push_long(m, r, 0x0A485Au);
    Ea_0A44AA(m, r);

rts:
    /* 0x0A485A rts */
    r->a[7] += 4u;
    return 0;
}
