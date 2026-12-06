/* ROM 0x0F47C8: play sound table entry <word arg> once when its sound is
 * armed (command 0x58b). Looks the entry up in the long table at
 * A5-0x7348; the entry's row byte +1 and slot +2 select a byte of the
 * 8-byte-per-row state table at A5-0x7219 ((row-1)*8 + slot); when that byte
 * is set and equals the entry's +5 byte, 0x58b + row + slot + caller byte
 * (SP+7) are queued at A5-0x72C0 via 0xF4238 and the DPRAM ring pointer at
 * 0xC00480 advances by the copied length.
 * Fix: the bsr at 0x0F4816 returns to 0x0F481A, not 0x0F4816. */
#include "bb_auto.h"

int Bb_0F47C8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a0, a1, a2;
    uint16_t d0, d1;

    push_long(m, r, r->a[2]);                  /* 0x0F47C8 movem.l d0-d1/a0-a2,-(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    d0 = rd16(m, sp + 4u);                     /* 0x0F47CC move.w $18(a7),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    a0 = rd32(m, r->a[5] - 0x7348u);           /* 0x0F47D0 movea.l -$7348(a5),a0 */
    a0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d0 * 4u); /* 0x0F47D4 movea.l (a0,d0.w*4),a0 */
    r->a[0] = a0;
    a0 += 1u;                                  /* 0x0F47D8 adda.w #$1,a0 */
    d0 = (uint16_t)((d0 & 0xFF00u) | rd8(m, a0)); /* 0x0F47DC moveq #0,d0 ; 0x0F47E0 move.b (a0),d0 */
    d0 = (uint16_t)(d0 - 1u);                  /* 0x0F47E4 subi.w #$1,d0 */
    d0 = (uint16_t)(d0 << 3);                  /* 0x0F47E6 asl.w #$3,d0 */
    d0 = (uint16_t)((d0 & 0xFF00u) | (uint8_t)((d0 & 0xFFu) + rd8(m, a0 + 2u))); /* 0x0F47E8 add.b $2(a0),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    d0 = (uint16_t)rd8(m, r->a[5] + (uint32_t)(int32_t)(int16_t)0x8DE7 + (uint32_t)(int32_t)(int16_t)d0); /* 0x0F47EA move.b $8de7(a5,d0.w),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (d0 & 0xFFu);
    if ((d0 & 0xFFu) == 0u)                    /* 0x0F47F0 beq 0x0F4820 */
        goto out;
    if ((uint8_t)d0 != rd8(m, a0 + 5u))        /* 0x0F47F2 cmp.b $5(a0),d0 ; 0x0F47F6 bne 0x0F4820 */
        goto out;
    a1 = 0xC00000u;                            /* 0x0F47F8 lea $c00000.l,a1 */
    r->a[1] = a1;
    d1 = rd16(m, a1 + 0x480u);                 /* 0x0F47FE move.w $480(a1),d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    d1 = (uint16_t)(d1 >> 1);                  /* 0x0F4802 lsr.w #$1,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    a2 = r->a[5] - 0x72C0u;                    /* 0x0F4804 lea -$72c0(a5),a2 */
    r->a[2] = a2;
    wr16(m, a2, 0x58bu);                 /* 0x0F4808 move.w #$58b,(a2)+ */
    a2 += 2u;
    wr8(m, a2, rd8(m, a0));                    /* 0x0F480C move.b (a0),(a2)+ */
    a2 += 1u;
    wr8(m, a2, rd8(m, a0 + 2u));               /* 0x0F480E move.b $2(a0),(a2)+ */
    a2 += 1u;
    wr8(m, a2, rd8(m, sp + 7u));               /* 0x0F4810 move.b $1b(a7),(a2)+ */
    a2 += 1u;
    push_long(m, r, 0x0F481Au);               /* 0x0F4816 bsr.w $f4238 */
    Bb_0F4238(m, r);
    d1 = (uint16_t)r->d[1];                    /* D1 advanced by the copy */
    d1 = (uint16_t)(d1 + d1);                  /* 0x0F4818 add.w d1,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    wr16(m, 0xC00000u + 0x480u, d1);           /* 0x0F481A move.w d1,$480(a1) */
out:
    r->d[0] = rd32(m, sp - 0x14u);             /* 0x0F4820 movem.l (a7)+,d0-d1/a0-a2 */
    r->d[1] = rd32(m, sp - 0x10u);
    r->a[0] = rd32(m, sp - 0x0Cu);
    r->a[1] = rd32(m, sp - 8u);
    r->a[2] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;                         /* 0x0F4824 rts */
    return 0;
}
